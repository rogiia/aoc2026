#define _DEFAULT_SOURCE
#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct Light {
	char* id;
	struct Light* connections[255];
	uint8_t num_connections;
};

struct Coords {
	int x;
	int y;
};

struct Light* find_light_by_id(struct Light* lights, int num_lights, char* id) {
	for (int i = 0; i < num_lights; i++) {
		if (strcmp(lights[i].id, id) == 0) {
			return &lights[i];
		}
	}
	return NULL;
}

struct Light* add_connection(struct Light* from, struct Light* to) {
	if (from->num_connections >= 255) {
		fprintf(stderr, "light %s has too many connections!\n", from->id);
		return from;
	}
	from->connections[from->num_connections++] = to;
	return from;
}

int parse_lights(char** input, struct Light* lights, int line_count) {
	int num_lights = 0;
	const char* sep = "-";
	const char* conn_sep = ",";

	for (int i = 0; i < line_count; i++) {
		char* id = strsep(&input[i], sep);
		lights[num_lights].id = id;
		lights[num_lights++].num_connections = 0;
	}

	for (int i = 0; i < line_count; i++) {
		struct Light* l = &lights[i];
		char** p = &input[i];

		char* tok;
		while ((tok = strsep(p, conn_sep)) != NULL) {
			struct Light* conn_l = find_light_by_id(lights, num_lights, tok);
			if (conn_l == NULL) {
				lights[num_lights].id = tok;
				lights[num_lights].num_connections = 0;
				add_connection(&lights[num_lights], l);
				add_connection(l, &lights[num_lights]);
				num_lights++;
			} else {
				add_connection(l, conn_l);
				add_connection(conn_l, l);
			}
		}
	
	}

	return num_lights;
}

int shortest_distance(struct Light* lights, int num_lights,
		struct Light* start, struct Light* end) {
	int* distances = malloc((size_t)num_lights * sizeof(*distances));
	int* queue = malloc((size_t)num_lights * sizeof(*queue));
	if (distances == NULL || queue == NULL) {
		fprintf(stderr, "out of memory finding shortest distance\n");
		free(distances);
		free(queue);
		return -1;
	}

	for (int i = 0; i < num_lights; i++) {
		distances[i] = -1;
	}
	int start_index = (int)(start - lights);
	int end_index = (int)(end - lights);
	int head = 0, tail = 0;
	queue[tail++] = start_index;
	distances[start_index] = 0;
	while (head < tail && distances[end_index] == -1) {
		int current = queue[head++];
		for (int i = 0; i < lights[current].num_connections; i++) {
			int next = (int)(lights[current].connections[i] - lights);
			if (distances[next] == -1) {
				distances[next] = distances[current] + 1;
				queue[tail++] = next;
			}
		}
	}
	int result = distances[end_index];
	free(distances);
	free(queue);
	return result;
}

struct Light* find_middle_light(struct Light* lights, int num_lights) {
	int corners[4];
	int num_corners = 0;
	for (int i = 0; i < num_lights; i++) {
		if (lights[i].num_connections == 2) {
			if (num_corners == 4) {
				fprintf(stderr, "grid has more than four corners\n");
				return NULL;
			}
			corners[num_corners++] = i;
		}
	}
	if (num_corners != 4) {
		fprintf(stderr, "grid does not have four corners\n");
		return NULL;
	}

	int diameter = 0;
	for (int c = 0; c < 4; c++) {
		for (int i = c + 1; i < 4; i++) {
			int distance = shortest_distance(lights, num_lights,
					&lights[corners[c]], &lights[corners[i]]);
			if (distance < 0) {
				fprintf(stderr, "could not find a path between corners\n");
				return NULL;
			}
			if (distance > diameter) {
				diameter = distance;
			}
		}
	}

	struct Light* middle = NULL;
	if (diameter > 0 && diameter % 2 == 0) {
		for (int i = 0; i < num_lights; i++) {
			int c = 0;
			while (c < 4 && shortest_distance(lights, num_lights,
					&lights[corners[c]], &lights[i]) == diameter / 2) {
				c++;
			}
			if (c == 4) {
				if (middle != NULL) {
					fprintf(stderr, "grid has more than one middle light\n");
					middle = NULL;
					break;
				}
				middle = &lights[i];
			}
		}
	}
	if (middle == NULL) {
		fprintf(stderr, "could not find a unique middle light\n");
	}
	return middle;
}

bool find_light_coords(struct Light* lights, int num_lights,
		struct Light* targets[4], struct Coords known[3],
		struct Coords* result) {
	struct Light* corners[4];
	int count = 0;
	for (int i = 0; i < num_lights; i++) {
		if (lights[i].num_connections == 2) {
			if (count == 4) return false;
			corners[count++] = &lights[i];
		}
	}
	if (count != 4) return false;

	int corner_dist[4][4];
	int dist[4][4];
	int side = 0;
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			corner_dist[i][j] = shortest_distance(lights, num_lights, corners[i], corners[j]);
			dist[i][j] = shortest_distance(lights, num_lights, corners[i], targets[j]);
			if (corner_dist[i][j] < 0 || dist[i][j] < 0) return false;
			if (corner_dist[i][j] > side) side = corner_dist[i][j];
		}
	}
	if (side == 0 || side % 2 != 0) return false;
	side /= 2;

	bool found = false;

	for (int origin = 0; origin < 4; origin++) {
		for (int xcorner = 0; xcorner < 4; xcorner++) {
			for (int ycorner = 0; ycorner < 4; ycorner++) {
				if (xcorner == ycorner ||
						corner_dist[origin][xcorner] != side ||
						corner_dist[origin][ycorner] != side) continue;
				struct Coords relative[4];
				bool valid = true;
				for (int i = 0; i < 4; i++) {
					int x = dist[origin][i] - dist[xcorner][i] + side;
					int y = dist[origin][i] - dist[ycorner][i] + side;
					if (x % 2 != 0 || y % 2 != 0) valid = false;
					relative[i] = (struct Coords){ x / 2, y / 2 };
				}
				int offset_x = known[0].x - relative[0].x;
				int offset_y = known[0].y - relative[0].y;
				for (int i = 1; i < 3; i++) {
					if (relative[i].x + offset_x != known[i].x ||
							relative[i].y + offset_y != known[i].y) valid = false;
				}
				if (!valid) continue;
				struct Coords candidate = {
					relative[3].x + offset_x, relative[3].y + offset_y
				};
				if (found && (result->x != candidate.x || result->y != candidate.y)) {
					fprintf(stderr, "reference lights do not determine a unique coordinate\n");
					return false;
				}
				*result = candidate;
				found = true;
			}
		}
	}
	return found;
}

char* run_part_1(char** lines, size_t line_count) {
	struct Light* lights = malloc(line_count * 4 * sizeof(struct Light));
	if (lights == NULL) {
		fprintf(stderr, "out of memory parsing lights\n");
		return NULL;
	}
	int num_lights = parse_lights(lines, lights, line_count);
	struct Light* middle = find_middle_light(lights, num_lights);
	char* id = middle == NULL ? NULL : middle->id;
	free(lights);
	return id;
}

char* run_part_2(char** lines, size_t line_count) {
	struct Light* lights = malloc(line_count * 4 * sizeof(struct Light));
	if (lights == NULL) {
		fprintf(stderr, "out of memory parsing lights\n");
		return NULL;
	}
	int num_lights = parse_lights(lines, lights, line_count);
	struct Coords known[3] = { {47, 30}, {29, 59}, {56, 35} };
	char* ids[4] = { "1", "2", "3", "2026" };
	struct Light* targets[4];
	for (int i = 0; i < 4; i++) {
		targets[i] = find_light_by_id(lights, num_lights, ids[i]);
		if (targets[i] == NULL) {
			fprintf(stderr, "light %s not found\n", ids[i]);
			free(lights);
			return NULL;
		}
	}
	struct Coords coords_2026;
	if (!find_light_coords(lights, num_lights, targets, known, &coords_2026)) {
		fprintf(stderr, "could not determine light 2026 coordinates\n");
		free(lights);
		return NULL;
	}
	free(lights);
	int length = snprintf(NULL, 0, "%d,%d", coords_2026.x, coords_2026.y);
	char* coords = malloc((size_t)length + 1);
	if (coords == NULL) return NULL;
	snprintf(coords, (size_t)length + 1, "%d,%d", coords_2026.x, coords_2026.y);
	return coords;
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
		if (result_part_1 == NULL) {
			free(input);
			return 1;
		}
		printf("Part 1: %s\n", result_part_1);
	}
	if (arguments.run_part_2) {
		if (arguments.run_part_1) {
			lines = AOC_SPLIT_LINES(input, &count);
		}
		char* result_part_2 = run_part_2(lines, count);
		if (result_part_2 == NULL) {
			free(input);
			return 1;
		}
		printf("Part 2: %s\n", result_part_2);
		free(result_part_2);
	}

	free(input);
	return 0;
}
