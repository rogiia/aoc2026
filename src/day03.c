#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>


bool is_tree(char c) {
	return c == '#';
}

int find_squares(char** map, int from_y, int from_x, int height, int width) {
	int squares = 0;
	int max_width = height - from_y;
	if (from_x + max_width < width) {
		width = from_x + max_width;
	}
	for (int j = from_x + 1; j < width; j++) {
		if (is_tree(map[from_y][j])) {
			int diff = j - from_x;
			int i = from_y + diff;
			if (is_tree(map[i][from_x]) &&
				is_tree(map[i][j])) {

				squares++;
			}
		}
	}
	return squares;
}

int find_squares_rotated(char** map, int from_y, int from_x, int height, int width) {
	int squares = 0;
	
	for (int i = from_y; i < height; i++) {
		for (int j = from_x + 1; j < width; j++) {
			if (is_tree(map[i][j])) {
				int diff_x = j - from_x;
				int diff_y = i - from_y;
				if (diff_y > j || diff_y > from_x ||
					i + diff_x >= height || from_y + diff_x >= height) {
					continue;
				}
				if (is_tree(map[from_y + diff_x][from_x - diff_y]) &&
					is_tree(map[i + diff_x][j - diff_y])) {
					
					squares++;
				}
			}
		}
	}
	return squares;
}

int run_part_1(char** lines, size_t line_count) {
	int height = line_count;
	int width = strlen(lines[0]);
	int total = 0;
	for (int i = 0; i < height - 1; i++) {
		for (int j = 0; j < width - 1; j++) {
			if (is_tree(lines[i][j])) {
				total += find_squares(lines, i, j, height, width);
			}
		}
	}
	return total;
}

int run_part_2(char** lines, size_t line_count) {
	int height = line_count;
	int width = strlen(lines[0]);
	int total = 0;
	for (int i = 0; i < height - 1; i++) {
		for (int j = 0; j < width - 1; j++) {
			if (is_tree(lines[i][j])) {
				total += find_squares_rotated(lines, i, j, height, width);
			}
		}
	}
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
