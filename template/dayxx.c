#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int run_part_1(char** lines, size_t line_count) {
	for (size_t i = 0; i < line_count; i++) {
		printf("%s\n", lines[i]);
	}
	return 0;
}

int run_part_2(char** lines, size_t line_count) {
	for (size_t i = 0; i < line_count; i++) {
		printf("%s\n", lines[i]);
	}
	return 0;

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
		int result_part_1 = run_part_1(lines, count);
		printf("Part 1: %d\n", result_part_1);
	}
	if (arguments.run_part_2) {
		int result_part_2 = run_part_2(lines, count);
		printf("Part 2: %d\n", result_part_2);
	}

	free(input);
	return 0;
}
