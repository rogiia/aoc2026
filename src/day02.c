#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int remove_char(char* str, char* c) {
	int length = strlen(str);
	int idx = c - str;
	memmove(&str[idx], &str[idx + 1], length - idx);
	int new_len = strlen(str);
	if (new_len != length - 1) {
		fprintf(stderr, "new length %d is not length %d - 1\n", new_len, length);
	}
	return new_len - 1;
}

int run_part_1(char* input) {
	char* waypoints = "roygbv";
	int distance = 0;
	int pointer = 0;
	int length = strlen(input) - 1;
	for (int i = 0; i < length; i++) {
		char* next_c = strchr(waypoints, input[i]);
		if (next_c == NULL) {
			fprintf(stderr, "Could not find char %c in %s\n", input[i], waypoints);
			return -1;
		}
		int next_pos = next_c - waypoints; 
		if (next_pos <= pointer) {
			distance += (next_pos + 6 - pointer);
		} else {
			distance += (next_pos - pointer);
		}
		pointer = next_pos;
	}
	return distance;
}

int run_part_2(char* input) {
	char* waypoints = "roygbv";
	int distance = 0;
	int pointer = 0;
	int length = strlen(input) - 1;
	int max_distance = strlen(waypoints);

	while (length > 0) {
		int p_distance = 0;
		char* farthest_waypoint = input;
		int t_pointer = pointer;
		for (int i = 0; i < length; i++) {
			char* next_c = strchr(waypoints, input[i]);
			if (next_c == NULL) {
				fprintf(stderr, "Could not find char %c in %s\n", input[i], waypoints);
				return -1;
			}
			int next_pos = next_c - waypoints; 
			int t_distance;
			if (next_pos <= pointer) {
				t_distance = (next_pos + 6 - pointer);
			} else {
				t_distance = (next_pos - pointer);
			}
			if (t_distance > p_distance) {
				p_distance = t_distance;
				farthest_waypoint = &input[i];
				t_pointer = next_pos;
			}
			if (p_distance == max_distance) {
				break;
			}
		}

		if (p_distance > 0) {
			distance += p_distance;
			pointer = t_pointer;
		} else {
			fprintf(stderr, "distance should not be 0 or negative\n");
		}

		length = remove_char(input, farthest_waypoint);
	}
	return distance;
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
	if (arguments.run_part_1) {
		int result_part_1 = run_part_1(input);
		printf("Part 1: %d\n", result_part_1);
	}
	if (arguments.run_part_2) {
		int result_part_2 = run_part_2(input);
		printf("Part 2: %d\n", result_part_2);
	}

	free(input);
	return 0;
}
