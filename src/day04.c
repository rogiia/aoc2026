#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int append_char(char* str, char c, size_t last_pos) {
	str[last_pos] = c;
	str[last_pos + 1] = '\0';
	return last_pos + 1;
}

bool pattern_matches_code(char* code, char* pattern, size_t code_len, size_t pattern_len) {
	for (size_t i = 0; i < code_len; i++) {
		if (code[i] != '?' && pattern[i % pattern_len] != '?' && code[i] != pattern[i % pattern_len]) {
			return false;
		}
	}
	for (size_t j = 0; j < pattern_len; j++) {
		if (pattern[j] == '?') {
			char color = '?';
			for (size_t i = j; i < code_len; i += pattern_len) {
				if (code[i] != '?') {
					if (color == '?') {
						color = code[i];
					} else if (code[i] != color) {
						return false;
					}
				}
			}
		}
	}
	return true;
}

int str_array_len(char** strarr, int str_count) {
	int len = 0;
	for (int i = 0; i < str_count; i++) {
		len += strlen(strarr[i]);
	}
	return len;
}

int run_part_1(char** lines, size_t line_count) {
	int total = 0;
	for (size_t i = 0; i < line_count; i++) {
		size_t length = strlen(lines[i]);
		char* pattern = malloc(length * sizeof(char) + 1);
		pattern[0] = '\0';
		for (size_t j = 0; j < length; j++) {
			append_char(pattern, lines[i][j], j);
			if (pattern_matches_code(lines[i], pattern, length, j + 1)) {
				total += j + 1;
				break;
			}
		}
		free(pattern);
	}
	return total;
}

int run_part_2(char** lines, size_t line_count) {
	char* barcode = malloc(str_array_len(lines, line_count) + 1);
	for (size_t i = 0; i < line_count; i++) {
		strcat(barcode, lines[i]);
	}

	size_t length = strlen(barcode);
	char* pattern = malloc(length * sizeof(char) + 1);
	pattern[0] = '\0';
	for (size_t j = 0; j < length; j++) {
		append_char(pattern, barcode[j], j);
		if (pattern_matches_code(barcode, pattern, length, j + 1)) {
			free(pattern);
			free(barcode);
			return j + 1;
		}
	}
	free(pattern);
	free(barcode);
	return -1;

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
