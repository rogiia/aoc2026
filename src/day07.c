#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char* SHOVEL = "SHOVEL";
int MAX_LOCATION_LENGTH = 7; // SHOVEL length + 1

typedef enum {
	EXACT,
	RELATIVE,
	BETWEEN
} LocationType;

typedef struct {
	int x;
	int y;
} Coords;

typedef struct {
	char* location;
	LocationType type;
	Coords coords;
	char* rel_loc_a;
	char* rel_loc_b;
} Instruction;

Instruction* init_instruction(Instruction* i) {
	i->location = malloc(MAX_LOCATION_LENGTH);
	i->type = -1;
	i->coords.x = 0;
	i->coords.y = 0;
	i->rel_loc_a = malloc(MAX_LOCATION_LENGTH);
	i->rel_loc_b = malloc(MAX_LOCATION_LENGTH);
	return i;
}

Instruction* parse_instructions(char** lines, size_t line_count) {
	Instruction* instructions = malloc(line_count * sizeof(Instruction));
	for (size_t i = 0; i < line_count; i++) {
		Instruction* ins = &instructions[i];
		init_instruction(ins);
		if (sscanf(lines[i], "%s is at %d,%d", ins->location, &ins->coords.x, &ins->coords.y) == 3) {
			ins->type = EXACT;
		} else if (sscanf(lines[i], "%s is %d,%d from %s", ins->location, &ins->coords.x, &ins->coords.y, ins->rel_loc_a) == 4) {
			ins->type = RELATIVE;
		} else if (sscanf(lines[i], "%s is between %s and %s", ins->location, ins->rel_loc_a, ins->rel_loc_b) == 3) {
			ins->type = BETWEEN;
		} else {
			fprintf(stderr, "instruction doesn't match format\n");
		}
	}
	return instructions;
}

size_t location_index(const char** locations, size_t* count, const char* name) {
	for (size_t i = 0; i < *count; i++) {
		if (strcmp(locations[i], name) == 0) return i;
	}
	locations[*count] = name;
	return (*count)++;
}

static double magnitude(double value) {
	return value < 0 ? -value : value;
}

bool find_coords_from_instructions(const char* target, Instruction* instructions, size_t count, Coords* result) {
	const char** locations = malloc((3 * count + 1) * sizeof(*locations));
	if (locations == NULL) return false;
	size_t location_count = 0;
	for (size_t i = 0; i < count; i++) {
		Instruction* ins = &instructions[i];
		if (strcmp(ins->location, target) != 0) location_index(locations, &location_count, ins->location);
		if ((ins->type == RELATIVE || ins->type == BETWEEN) && strcmp(ins->rel_loc_a, target) != 0)
			location_index(locations, &location_count, ins->rel_loc_a);
		if (ins->type == BETWEEN && strcmp(ins->rel_loc_b, target) != 0)
			location_index(locations, &location_count, ins->rel_loc_b);
	}
	size_t target_index = location_index(locations, &location_count, target);
	size_t width = location_count + 2;
	double* matrix = calloc(count * width, sizeof(*matrix));
	if (matrix == NULL && count != 0) {
		free(locations);
		return false;
	}
	for (size_t i = 0; i < count; i++) {
		Instruction* ins = &instructions[i];
		double* row = matrix + i * width;
		size_t m = location_index(locations, &location_count, ins->location);
		if (ins->type == EXACT) {
			row[m] += 1;
			row[location_count] = ins->coords.x;
			row[location_count + 1] = ins->coords.y;
		} else if (ins->type == RELATIVE) {
			row[m] += 1;
			row[location_index(locations, &location_count, ins->rel_loc_a)] -= 1;
			row[location_count] = ins->coords.x;
			row[location_count + 1] = ins->coords.y;
		} else if (ins->type == BETWEEN) {
			row[m] += 2;
			row[location_index(locations, &location_count, ins->rel_loc_a)] -= 1;
			row[location_index(locations, &location_count, ins->rel_loc_b)] -= 1;
		} else {
			fprintf(stderr, "invalid instruction\n");
			free(matrix);
			free(locations);
			return false;
		}
	}

	// Gaussian elimination with partial pivoting, carrying x and y together.
	const double epsilon = 1e-9;
	size_t rank = 0;
	for (size_t col = 0; col < location_count && rank < count; col++) {
		size_t pivot = rank;
		for (size_t row = rank + 1; row < count; row++) {
			if (magnitude(matrix[row * width + col]) > magnitude(matrix[pivot * width + col]))
				pivot = row;
		}
		if (magnitude(matrix[pivot * width + col]) < epsilon) continue;
		if (pivot != rank) {
			for (size_t j = 0; j < width; j++) {
				double tmp = matrix[rank * width + j];
				matrix[rank * width + j] = matrix[pivot * width + j];
				matrix[pivot * width + j] = tmp;
			}
		}
		double* pivot_row = matrix + rank * width;
		for (size_t row = rank + 1; row < count; row++) {
			double* current = matrix + row * width;
			double factor = current[col] / pivot_row[col];
			if (magnitude(factor) < epsilon) continue;
			current[col] = 0;
			for (size_t j = col + 1; j < width; j++) current[j] -= factor * pivot_row[j];
		}
		rank++;
	}
	bool found = false;
	double x = 0, y = 0;
	for (size_t i = 0; i < count; i++) {
		double* row = matrix + i * width;
		bool other = false;
		for (size_t j = 0; j < target_index; j++) {
			if (magnitude(row[j]) >= epsilon) { other = true; break; }
		}
		if (!other && magnitude(row[target_index]) >= epsilon) {
			x = row[location_count] / row[target_index];
			y = row[location_count + 1] / row[target_index];
			found = true;
		} else if (!other && magnitude(row[target_index]) < epsilon &&
		           (magnitude(row[location_count]) >= 1e-6 || magnitude(row[location_count + 1]) >= 1e-6)) {
			fprintf(stderr, "inconsistent location instructions\n");
			free(matrix);
			free(locations);
			return false;
		}
	}
	free(matrix);
	free(locations);
	if (!found) {
		fprintf(stderr, "cannot uniquely determine coords for location %s\n", target);
		return false;
	}
	// Coordinates in the puzzle are integers; reject fractional or out-of-range results.
	if (x < -2147483647.0 || x > 2147483647.0 ||
	    y < -2147483647.0 || y > 2147483647.0) {
		fprintf(stderr, "coordinates out of range\n");
		return false;
	}
	int ix = (int)(x + (x < 0 ? -0.5 : 0.5));
	int iy = (int)(y + (y < 0 ? -0.5 : 0.5));
	if (magnitude(x - ix) > 1e-5 || magnitude(y - iy) > 1e-5) {
		fprintf(stderr, "coordinates are not integers\n");
		return false;
	}
	*result = (Coords){ix, iy};
	return true;
}

char* run_part_1(char** lines, size_t line_count) {
	Instruction* instructions = parse_instructions(lines, line_count);
	Coords coords;
	if (!find_coords_from_instructions(SHOVEL, instructions, line_count, &coords)) {
		return NULL;
	}
	char* result = malloc(64);
	snprintf(result, 64, "%d,%d", coords.x, coords.y);
	return result;
}

char* run_part_2(char** lines, size_t line_count) {
	Instruction* instructions = parse_instructions(lines, line_count);
	char* X = "X";
	Coords coords;
	if (!find_coords_from_instructions(X, instructions, line_count, &coords)) {
		return NULL;
	}
	char* result = malloc(64);
	snprintf(result, 64, "%d,%d", coords.x, coords.y);
	return result;
}

int main(int argc, char **argv) {
	AOC_ARGUMENTS arguments; 
	arguments.file_path = NULL;
	arguments.run_part_1 = false;
	arguments.run_part_2 = false;

	if(AOC_READ_ARGUMENTS(argc, argv, &arguments) > 0) {
		fprintf(stderr, "error reading arguments\n");
		return 2;
	}
	char* input = AOC_READ_FILE(arguments.file_path);

	if (input == NULL) {
		return 1;
	}
	size_t count = 0;
	char** lines = AOC_SPLIT_LINES(input, &count);

	if (arguments.run_part_1) {
		char* result_part_1 = run_part_1(lines, count);
		if (result_part_1 == NULL) return 1;
		printf("Part 1: %s\n", result_part_1);
	}
	if (arguments.run_part_2) {
		char* result_part_2 = run_part_2(lines, count);
		if (result_part_2 == NULL) return 1;
		printf("Part 2: %s\n", result_part_2);
	}

	free(input);
	return 0;
}
