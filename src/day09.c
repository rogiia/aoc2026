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

bool connect_all_circuit_traces(Circuit* circuit) { return true; }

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
	int changes = 1;
	while (changes > 0) {
		changes = deduce_traces(&circuit);
	}
	printf("traces deduced\n");

	connect_all_circuit_traces(&circuit);

	unsigned long print_time = calc_print_time(&circuit);
	for (size_t y = 0; y < circuit.height; y++) {
		free(circuit.traces[y]);
	}
	free(circuit.traces);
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
