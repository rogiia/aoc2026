#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define INT_MAX 2147483647

bool find_n_highest(const AOC_MAP_STRINGINT* map, uint32_t n, int* keys) {
	if (map == NULL || keys == NULL || n == 0 || map->keys == NULL || map->values == NULL) {
		return false;
	}
	int* highest_values = calloc(n, sizeof(int));
	if (highest_values == NULL) {
		return false;
	}
	memset(keys, 0, n * sizeof(int));

	for (uint32_t i = 0; i < map->count; i++) {
		for (uint32_t j = 0; j < n; j++) {
			if (map->values[i] > highest_values[j]) {
				for (uint32_t k = n - 1; k > j; k--) {
					highest_values[k] = highest_values[k - 1];
					keys[k] = keys[k - 1];
				}
				highest_values[j] = map->values[i];
				keys[j] = atoi(map->keys[i]);
				break;
			}
		}
	}

	free(highest_values);
	return true;
	
}

bool find_n_lowest(const AOC_MAP_STRINGINT* map, uint32_t n, int* keys) {
	if (map == NULL || keys == NULL || n == 0 || map->keys == NULL || map->values == NULL) {
		return false;
	}
	int* lowest_values = malloc(n * sizeof(int));
	if (lowest_values == NULL) {
		return false;
	}
	for (uint32_t i = 0; i < n; i++) {
		lowest_values[i] = INT_MAX;
	}
	memset(keys, 0, n * sizeof(int));

	for (uint32_t i = 0; i < map->count; i++) {
		for (uint32_t j = 0; j < n; j++) {
			if (map->values[i] < lowest_values[j]) {
				for (uint32_t k = n - 1; k > j; k--) {
					lowest_values[k] = lowest_values[k - 1];
					keys[k] = keys[k - 1];
				}
				lowest_values[j] = map->values[i];
				keys[j] = atoi(map->keys[i]);
				break;
			}
		}
	}

	free(lowest_values);
	return true;
	
}

int run_part_1(char** lines, size_t line_count) {
	AOC_MAP_STRINGINT map;
	if(!AOC_MAP_STRINGINT_INIT(&map)) {
		fprintf(stderr, "error initializing map\n");
		return -1;
	}

	for (size_t i = 0; i < line_count; i++) {
		int value;
		if (AOC_MAP_STRINGINT_GET(&map, lines[i], &value)) {
			if (!AOC_MAP_STRINGINT_INSERT(&map, lines[i], value + 1)) {
				fprintf(stderr, "error inserting item into map\n");
			}
		} else {
			if (!AOC_MAP_STRINGINT_INSERT(&map, lines[i], 1)) {
				fprintf(stderr, "error inserting item into map\n");
			}
		}
	}

	uint32_t n = 3;
	int* keys = malloc(n * sizeof(int));
	if (!find_n_highest(&map, n, keys)) {
		fprintf(stderr, "error finding n highest\n");
	}
	int total = 1;
	for (size_t i = 0; i < n; i++) {
		total = total * keys[i];
	}

	free(keys);
	AOC_MAP_STRINGINT_FREE(&map);
	return total;
}

int run_part_2(char** lines, size_t line_count) {
	AOC_MAP_STRINGINT map;
	if(!AOC_MAP_STRINGINT_INIT(&map)) {
		fprintf(stderr, "error initializing map\n");
		return -1;
	}

	for (size_t i = 0; i < line_count; i++) {
		int value;
		if (AOC_MAP_STRINGINT_GET(&map, lines[i], &value)) {
			if (!AOC_MAP_STRINGINT_INSERT(&map, lines[i], value + 1)) {
				fprintf(stderr, "error inserting item into map\n");
			}
		} else {
			if (!AOC_MAP_STRINGINT_INSERT(&map, lines[i], 1)) {
				fprintf(stderr, "error inserting item into map\n");
			}
		}
	}

	uint32_t n = 3;
	int* keys = malloc(n * sizeof(int));
	if (!find_n_lowest(&map, n, keys)) {
		fprintf(stderr, "error finding n highest\n");
	}
	int total = 1;
	for (size_t i = 0; i < n; i++) {
		total = total * keys[i];
	}

	free(keys);
	AOC_MAP_STRINGINT_FREE(&map);
	return total;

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
	free(input);

	if (arguments.run_part_1) {
		int result_part_1 = run_part_1(lines, count);
		printf("Part 1: %d\n", result_part_1);
	}
	if (arguments.run_part_2) {
		int result_part_2 = run_part_2(lines, count);
		printf("Part 2: %d\n", result_part_2);
	}

	return 0;
}
