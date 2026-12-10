#include "aoc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
	OBSTRUCTION,
	DAMAGED,
	VERTICAL,
	HORIZONTAL,
	DOWNTORIGHT,
	DOWNTOLEFT,
	UPTORIGHT,
	UPTOLEFT
} TraceType;

typedef struct {
	TraceType** traces;
	unsigned int width;
	unsigned int height;
} Circuit;

Circuit parse_circuit(char** input, size_t num_lines) {
	unsigned int length = strlen(input[0]);
	TraceType** traces = malloc(num_lines * sizeof(*traces));
	if (traces == NULL) {
		fprintf(stderr, "error allocation memory for circuit\n");
		exit(1);
	}
	Circuit result = { traces, length, num_lines };

	for (unsigned int y = 0; y < num_lines; y++) {
		traces[y] = malloc(length * sizeof(*traces[y]));
		if (traces[y] == NULL) {
			fprintf(stderr, "error allocation memory for circuit\n");
			exit(1);
		}
		for (unsigned int x = 0; x < length; x++) {
			switch (input[y][x]) {
			case '#':
				traces[y][x] = OBSTRUCTION;
				break;
			case '.':
				traces[y][x] = DAMAGED;
				break;
			case '|':
				traces[y][x] = VERTICAL;
				break;
			case '-':
				traces[y][x] = HORIZONTAL;
				break;
			case 'F':
				traces[y][x] = DOWNTORIGHT;
				break;
			case '7':
				traces[y][x] = DOWNTOLEFT;
				break;
			case 'L':
				traces[y][x] = UPTORIGHT;
				break;
			case 'J':
				traces[y][x] = UPTOLEFT;
				break;
			default:
				fprintf(stderr, "invalid trace %c\n", input[y][x]);
				return result;
			}
		}
	}

	Circuit circuit = { traces, length, num_lines };
	return circuit;
}

void print_circuit(Circuit* circuit) {
	for (unsigned int y = 0; y < circuit->height; y++) {
		char* l = malloc(circuit->width + 1);
		for (unsigned int x = 0; x < circuit->width; x++) {
			TraceType t = circuit->traces[y][x];
			switch (t) {
			case OBSTRUCTION:
				l[x] = '#';
				break;
			case DAMAGED:
				l[x] = '.';
				break;
			case VERTICAL:
				l[x] = '|';
				break;
			case HORIZONTAL:
				l[x] = '-';
				break;
			case DOWNTORIGHT:
				l[x] = 'F';
				break;
			case DOWNTOLEFT:
				l[x] = '7';
				break;
			case UPTORIGHT:
				l[x] = 'L';
				break;
			case UPTOLEFT:
				l[x] = 'J';
				break;
			default:
				fprintf(stderr, "invalid trace type\n");
				return;
			}
		}
		l[circuit->width] = '\0';
		printf("%s\n", l);
		free(l);
	}
}

bool top_blocked(Circuit* circuit, unsigned int y, unsigned int x) {
	if (y == 0) {
		return true;
	}
	if (circuit->traces[y - 1][x] == OBSTRUCTION || circuit->traces[y - 1][x] == UPTOLEFT
		|| circuit->traces[y - 1][x] == UPTORIGHT || circuit->traces[y - 1][x] == HORIZONTAL) {
		return true;
	}
	return false;
}

bool bottom_blocked(Circuit* circuit, unsigned int y, unsigned int x) {
	if (y == circuit->height - 1) {
		return true;
	}
	if (circuit->traces[y + 1][x] == OBSTRUCTION || circuit->traces[y + 1][x] == DOWNTOLEFT
		|| circuit->traces[y + 1][x] == DOWNTORIGHT || circuit->traces[y + 1][x] == HORIZONTAL) {
		return true;
	}
	return false;
}

bool left_blocked(Circuit* circuit, unsigned int y, unsigned int x) {
	if (x == 0) {
		return true;
	}
	if (circuit->traces[y][x - 1] == OBSTRUCTION || circuit->traces[y][x - 1] == DOWNTOLEFT
		|| circuit->traces[y][x - 1] == UPTOLEFT || circuit->traces[y][x - 1] == VERTICAL) {
		return true;
	}
	return false;
}

bool right_blocked(Circuit* circuit, unsigned int y, unsigned int x) {
	if (x == circuit->width - 1) {
		return true;
	}
	if (circuit->traces[y][x + 1] == OBSTRUCTION || circuit->traces[y][x + 1] == DOWNTORIGHT
		|| circuit->traces[y][x + 1] == UPTORIGHT || circuit->traces[y][x + 1] == VERTICAL) {
		return true;
	}
	return false;
}

bool top_connection(Circuit* circuit, unsigned int y, unsigned int x) {
	if (y == 0) {
		return false;
	}
	if (circuit->traces[y - 1][x] == DOWNTORIGHT || circuit->traces[y - 1][x] == DOWNTOLEFT
		|| circuit->traces[y - 1][x] == VERTICAL) {
		return true;
	}
	return false;
}

bool bottom_connection(Circuit* circuit, unsigned int y, unsigned int x) {
	if (y == circuit->height - 1) {
		return false;
	}
	if (circuit->traces[y + 1][x] == UPTOLEFT || circuit->traces[y + 1][x] == UPTORIGHT
		|| circuit->traces[y + 1][x] == VERTICAL) {
		return true;
	}
	return false;
}

bool left_connection(Circuit* circuit, unsigned int y, unsigned int x) {
	if (x == 0) {
		return false;
	}
	if (circuit->traces[y][x - 1] == DOWNTORIGHT || circuit->traces[y][x - 1] == UPTORIGHT
		|| circuit->traces[y][x - 1] == HORIZONTAL) {
		return true;
	}
	return false;
}

bool right_connection(Circuit* circuit, unsigned int y, unsigned int x) {
	if (x == circuit->width - 1) {
		return false;
	}
	if (circuit->traces[y][x + 1] == UPTOLEFT || circuit->traces[y][x + 1] == DOWNTOLEFT
		|| circuit->traces[y][x + 1] == HORIZONTAL) {
		return true;
	}
	return false;
}

int deduce_corner_traces(Circuit* circuit) {
	int changes = 0;
	for (unsigned int y = 0; y < circuit->height; y++) {
		for (unsigned int x = 0; x < circuit->width; x++) {
			if (circuit->traces[y][x] == DAMAGED) {
				bool tb = top_blocked(circuit, y, x);
				bool bb = bottom_blocked(circuit, y, x);
				bool lb = left_blocked(circuit, y, x);
				bool rb = right_blocked(circuit, y, x);
				if (tb) {
					if (lb) {
						circuit->traces[y][x] = DOWNTORIGHT;
						changes++;
					} else if (rb) {
						circuit->traces[y][x] = DOWNTOLEFT;
						changes++;
					} else if (bb) {
						circuit->traces[y][x] = HORIZONTAL;
						changes++;
					}
				} else if (bb) {
					if (lb) {
						circuit->traces[y][x] = UPTORIGHT;
						changes++;
					} else if (rb) {
						circuit->traces[y][x] = UPTOLEFT;
						changes++;
					}
				} else if (lb && rb) {
					circuit->traces[y][x] = VERTICAL;
					changes++;
				}
			}
		}
	}
	return changes;
}

int deduce_connection_traces(Circuit* circuit) {
	int changes = 0;
	for (unsigned int y = 0; y < circuit->height; y++) {
		for (unsigned int x = 0; x < circuit->width; x++) {
			if (circuit->traces[y][x] == DAMAGED) {
				bool lc = left_connection(circuit, y, x);
				bool rc = right_connection(circuit, y, x);
				bool tc = top_connection(circuit, y, x);
				bool bc = bottom_connection(circuit, y, x);
				if (lc && rc) {
					circuit->traces[y][x] = HORIZONTAL;
					changes++;
				} else if (tc && bc) {
					circuit->traces[y][x] = VERTICAL;
					changes++;
				} else if (lc && bc) {
					circuit->traces[y][x] = DOWNTOLEFT;
					changes++;
				} else if (lc && tc) {
					circuit->traces[y][x] = UPTOLEFT;
					changes++;
				} else if (rc && bc) {
					circuit->traces[y][x] = DOWNTORIGHT;
					changes++;
				} else if (rc && tc) {
					circuit->traces[y][x] = UPTORIGHT;
					changes++;
				}
			}
		}
	}
	return changes;
}

int deduce_traces(Circuit* circuit) {
	int changes = deduce_corner_traces(circuit);
	changes += deduce_connection_traces(circuit);
	return changes;
}

unsigned long get_trace_base_print_time(TraceType t) {
	if (t == VERTICAL) {
		return 2;
	} else if (t == HORIZONTAL) {
		return 3;
	} else if (t == DOWNTORIGHT) {
		return 5;
	} else if (t == DOWNTOLEFT) {
		return 7;
	} else if (t == UPTORIGHT) {
		return 11;
	} else if (t == UPTOLEFT) {
		return 13;
	}
	return 0;
}

unsigned long calc_print_time(Circuit* circuit) {
	unsigned long total_time = 0;
	for (unsigned int y = 0; y < circuit->height; y++) {
		for (unsigned int x = 0; x < circuit->width; x++) {
			unsigned long base = get_trace_base_print_time(circuit->traces[y][x]);
			if (base > 0) {
				unsigned long factor = 1 + y + 1000 * x;
				total_time += factor * base;
			}
		}
	}
	return total_time;
}

/* Candidate sets use one bit per TraceType; masks describe their connections. */
enum { NORTH = 1, EAST = 2, SOUTH = 4, WEST = 8 };
static const unsigned int trace_directions[] = {
	0, 0, NORTH | SOUTH, EAST | WEST, SOUTH | EAST,
	SOUTH | WEST, NORTH | EAST, NORTH | WEST
};
static const unsigned int direction[] = { NORTH, EAST, SOUTH, WEST };
static const unsigned int opposite[] = { SOUTH, WEST, NORTH, EAST };

static void* solver_alloc(size_t size) {
	void* result = malloc(size);
	if (result == NULL) {
		fprintf(stderr, "error allocating circuit solver memory\n");
		exit(1);
	}
	return result;
}

static bool neighbor_index(const Circuit* circuit, size_t i, int d, size_t* neighbor) {
	size_t x = i % circuit->width;
	size_t y = i / circuit->width;
	if ((d == 0 && y == 0) || (d == 1 && x + 1 == circuit->width)
		|| (d == 2 && y + 1 == circuit->height) || (d == 3 && x == 0)) {
		return false;
	}
	*neighbor = d == 0 ? i - circuit->width : d == 1 ? i + 1
		: d == 2 ? i + circuit->width : i - 1;
	return true;
}

static bool propagate_candidates(const Circuit* circuit, unsigned char* candidates) {
	size_t count = (size_t)circuit->width * circuit->height;
	size_t* queue = solver_alloc(count * sizeof(*queue));
	bool* queued = calloc(count, sizeof(*queued));
	if (queued == NULL) {
		fprintf(stderr, "error allocating circuit solver memory\n");
		exit(1);
	}
	/* A circular queue contains at most one copy of each cell. */
	size_t head = 0, tail = 0, pending = count;
	for (size_t i = 0; i < count; i++) {
		queue[i] = i;
		queued[i] = true;
	}
	bool valid = true;
	while (pending > 0 && valid) {
		size_t i = queue[head];
		head = (head + 1) % count;
		pending--;
		queued[i] = false;
		if (candidates[i] == 0) {
			continue; /* obstruction */
		}
		unsigned char allowed = candidates[i];
		for (int d = 0; d < 4; d++) {
			size_t n;
			bool has_neighbor = neighbor_index(circuit, i, d, &n);
			unsigned char other = has_neighbor ? candidates[n] : 0;
			for (int t = VERTICAL; t <= UPTOLEFT; t++) {
				unsigned char bit = (unsigned char)(1u << t);
				if (!(allowed & bit)) {
					continue;
				}
				bool connected = (trace_directions[t] & direction[d]) != 0;
				bool supported = !connected && other == 0;
				for (int u = VERTICAL; u <= UPTOLEFT && !supported; u++) {
					if ((other & (1u << u))
						&& connected == ((trace_directions[u] & opposite[d]) != 0)) {
						supported = true;
					}
				}
				if (!supported) {
					allowed &= (unsigned char)~bit;
				}
			}
		}
		if (allowed == 0) {
			valid = false;
		} else if (allowed != candidates[i]) {
			candidates[i] = allowed;
			for (int d = 0; d < 4; d++) {
				size_t n;
				if (neighbor_index(circuit, i, d, &n) && !queued[n]) {
					queue[tail] = n;
					tail = (tail + 1) % count;
					pending++;
					queued[n] = true;
				}
			}
		}
	}
	free(queued);
	free(queue);
	return valid;
}

static bool single_trace_loop(const Circuit* circuit, const unsigned char* candidates) {
	size_t count = (size_t)circuit->width * circuit->height;
	size_t start = count, total = 0;
	for (size_t i = 0; i < count; i++) {
		if (candidates[i]) {
			start = i;
			total++;
		}
	}
	if (start == count) {
		return false;
	}
	size_t current = start, previous = count, visited = 0;
	do {
		int t;
		for (t = VERTICAL; t <= UPTOLEFT; t++) {
			if (candidates[current] == (1u << t)) {
				break;
			}
		}
		if (t > UPTOLEFT || ++visited > total) {
			return false;
		}
		size_t next = count;
		for (int d = 0; d < 4; d++) {
			size_t n;
			if ((trace_directions[t] & direction[d])
				&& neighbor_index(circuit, current, d, &n) && n != previous) {
				next = n;
				break;
			}
		}
		if (next == count) {
			return false;
		}
		previous = current;
		current = next;
	} while (current != start);
	return visited == total;
}

/* A closed loop of fixed traces can never be joined to the remaining cells. */
static bool has_premature_loop(const Circuit* circuit, const unsigned char* candidates) {
	size_t count = (size_t)circuit->width * circuit->height;
	bool* visited = calloc(count, sizeof(*visited));
	size_t* stack = solver_alloc(count * sizeof(*stack));
	if (visited == NULL) {
		fprintf(stderr, "error allocating circuit solver memory\n");
		exit(1);
	}
	size_t total = 0;
	for (size_t i = 0; i < count; i++) {
		total += candidates[i] != 0;
	}
	bool premature = false;
	for (size_t i = 0; i < count && !premature; i++) {
		unsigned char c = candidates[i];
		if (!c || (c & (c - 1)) || visited[i]) {
			continue;
		}
		size_t length = 0, pending = 0;
		bool closed = true;
		stack[pending++] = i;
		visited[i] = true;
		while (pending) {
			size_t current = stack[--pending];
			length++;
			int t;
			for (t = VERTICAL; t <= UPTOLEFT; t++) {
				if (candidates[current] == (1u << t)) {
					break;
				}
			}
			for (int d = 0; d < 4; d++) {
				if (!(trace_directions[t] & direction[d])) {
					continue;
				}
				size_t n;
				if (!neighbor_index(circuit, current, d, &n) || !candidates[n]
					|| (candidates[n] & (candidates[n] - 1))) {
					closed = false;
				} else if (!visited[n]) {
					visited[n] = true;
					stack[pending++] = n;
				}
			}
		}
		if (closed && length < total) {
			premature = true;
		}
	}
	free(stack);
	free(visited);
	return premature;
}

static bool solve_candidates(const Circuit* circuit, unsigned char* candidates) {
	if (!propagate_candidates(circuit, candidates) || has_premature_loop(circuit, candidates)) {
		return false;
	}
	size_t count = (size_t)circuit->width * circuit->height;
	size_t choice = count;
	int fewest = 7;
	for (size_t i = 0; i < count; i++) {
		int options = 0;
		for (int t = VERTICAL; t <= UPTOLEFT; t++) {
			options += (candidates[i] & (1u << t)) != 0;
		}
		if (options > 1 && options < fewest) {
			fewest = options;
			choice = i;
		}
	}
	if (choice == count) {
		return single_trace_loop(circuit, candidates);
	}
	unsigned char* branch = solver_alloc(count);
	for (int t = VERTICAL; t <= UPTOLEFT; t++) {
		unsigned char bit = (unsigned char)(1u << t);
		if (candidates[choice] & bit) {
			memcpy(branch, candidates, count);
			branch[choice] = bit;
			if (solve_candidates(circuit, branch)) {
				memcpy(candidates, branch, count);
				free(branch);
				return true;
			}
		}
	}
	free(branch);
	return false;
}

bool connect_all_circuit_traces(Circuit* circuit) {
	size_t count = (size_t)circuit->width * circuit->height;
	if (count == 0) {
		return false;
	}
	unsigned char* candidates = solver_alloc(count);
	for (size_t i = 0; i < count; i++) {
		TraceType t = circuit->traces[i / circuit->width][i % circuit->width];
		candidates[i] = t == OBSTRUCTION ? 0 : t == DAMAGED ? 0xfc : (unsigned char)(1u << t);
	}
	bool solved = solve_candidates(circuit, candidates);
	if (solved) {
		for (size_t i = 0; i < count; i++) {
			for (int t = VERTICAL; t <= UPTOLEFT; t++) {
				if (candidates[i] == (1u << t)) {
					circuit->traces[i / circuit->width][i % circuit->width] = (TraceType)t;
					break;
				}
			}
		}
	}
	free(candidates);
	return solved;
}

unsigned long run_part_1(char** lines, size_t line_count) {
	Circuit circuit = parse_circuit(lines, line_count);
	printf("Circuit parsed (%d,%d)\n", circuit.height, circuit.width);
	// print_circuit(&circuit);
	int changes = 1;
	while (changes > 0) {
		changes = deduce_traces(&circuit);
	}
	printf("traces deduced\n");
	// print_circuit(&circuit);

	unsigned long print_time = calc_print_time(&circuit);
	for (size_t y = 0; y < circuit.height; y++) {
		free(circuit.traces[y]);
	}
	free(circuit.traces);
	return print_time;
}

unsigned long run_part_2(char** lines, size_t line_count) {
	Circuit circuit = parse_circuit(lines, line_count);
	printf("Circuit parsed (%d,%d)\n", circuit.height, circuit.width);
	bool solved = connect_all_circuit_traces(&circuit);
	unsigned long print_time = solved ? calc_print_time(&circuit) : 0;
	for (size_t y = 0; y < circuit.height; y++) {
		free(circuit.traces[y]);
	}
	free(circuit.traces);
	if (!solved) {
		fprintf(stderr, "circuit has no valid single-loop solution\n");
		exit(1);
	}
	return print_time;
}

int main(int argc, char** argv) {
	AOC_ARGUMENTS arguments;
	arguments.file_path = NULL;
	arguments.run_part_1 = false;
	arguments.run_part_2 = false;

	if (AOC_READ_ARGUMENTS(argc, argv, &arguments) > 0) {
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
		unsigned long result_part_1 = run_part_1(lines, count);
		printf("Part 1: %lu\n", result_part_1);
	}
	if (arguments.run_part_2) {
		unsigned long result_part_2 = run_part_2(lines, count);
		printf("Part 2: %lu\n", result_part_2);
	}

	free(input);
	return 0;
}
