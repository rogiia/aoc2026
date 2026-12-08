#define _DEFAULT_SOURCE
#include "aoc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool parse_input(char** input, int num_lines, char** seed, unsigned long* password_start,
	unsigned long* password_length) {
	const char* sep = ":";
	for (int i = 0; i < num_lines; i++) {
		char** p = &input[i];
		char* tok = strsep(p, sep);
		if (strcmp(tok, "Seed") == 0) {
			if (*seed != NULL) {
				fprintf(stderr, "seed was already set\n");
				return false;
			}
			*seed = malloc(strlen(*p));
			strcpy(*seed, *p + 1);
		} else if (strcmp(tok, "Password start") == 0) {
			if (*password_start != 0) {
				fprintf(stderr, "password start was already set\n");
				return false;
			}
			*password_start = atoi(*p);
		} else if (strcmp(tok, "Password length") == 0) {
			if (*password_length != 0) {
				fprintf(stderr, "password length was already set\n");
				return false;
			}
			*password_length = atoi(*p);
		} else {
			fprintf(stderr, "error parsing input: invalid field %s\n", tok);
			return false;
		}
	}
	return true;
}

char* expand_seed(char* seed, unsigned long length) {
	char* result = malloc(length + 1);
	unsigned long end_p = strlen(seed);
	memcpy(result, seed, end_p + 1);
	unsigned long i = 1;
	while ((unsigned long)strlen(result) < length && i < length) {
		char* s = malloc(i + 1);
		memcpy(s, &result[i - 1], i);
		s[i] = '\0';
		for (unsigned long j = 0; j < i; j++) {
			if (end_p + j < length) {
				result[end_p + j] = s[i - (j + 1)];
			}
		}
		end_p += i;
		if (end_p > length) {
			end_p = length;
		}
		result[end_p] = '\0';
		i++;
		free(s);
	}
	return result;
}

unsigned long calc_needed_expanded_seed_size(
	char* seed, unsigned long password_start, unsigned long password_length) {
	unsigned long i = 0;
	unsigned long p = strlen(seed);
	while (p < password_start + password_length) {
		i++;
		p += i;
	}
	return i * 2;
}

unsigned long find_last_block_start(
	char* seed, unsigned long password_start, unsigned long password_length) {
	unsigned long i = 0;
	unsigned long p = strlen(seed);
	while (p < password_start + password_length) {
		i++;
		p += i;
	}
	return p - i;
}

char* expand_seed_efficient(
	char* seed, unsigned long password_start, unsigned long password_length) {
	unsigned long max_p = password_start + password_length;
	unsigned long expanded_seed_size
		= calc_needed_expanded_seed_size(seed, password_start, password_length);
	char* expanded_seed = malloc(expanded_seed_size + 1);
	unsigned long end_p = strlen(seed);
	memcpy(expanded_seed, seed, end_p + 1);
	unsigned long i = 1;
	while (end_p < expanded_seed_size) {
		for (unsigned long j = 0; j < i; j++) {
			if (end_p + j < expanded_seed_size) {
				expanded_seed[end_p + j] = expanded_seed[2 * i - 2 - j];
			}
		}
		end_p += i;
		if (end_p > expanded_seed_size) {
			end_p = max_p;
		}
		i++;
	}

	char* result = malloc(password_length + 1);
	end_p = find_last_block_start(seed, password_start, password_length);
	i = expanded_seed_size / 2;
	while (end_p < password_start + password_length) {
		for (unsigned long j = 0; j < i; j++) {
			if (end_p + j >= password_start - 1
				&& end_p + j < password_start + password_length - 1) {
				result[end_p + j - (password_start - 1)] = expanded_seed[2 * i - 2 - j];
			}
		}
		end_p += i;
		i++;
	}
	result[password_length] = '\0';
	free(expanded_seed);

	return result;
}

char* run_part_1(char** lines, size_t line_count) {
	char* seed = NULL;
	unsigned long password_start = 0;
	unsigned long password_length = 0;
	if (!parse_input(lines, line_count, &seed, &password_start, &password_length)) {
		return 0;
	}
	printf("Seed: %s\n", seed);
	printf("Password start: %lu\n", password_start);
	printf("Password length: %lu\n", password_length);
	char* expanded_seed = expand_seed(seed, password_start + password_length);
	char* password = malloc(password_length + 1);
	memcpy(password, &expanded_seed[password_start - 1], password_length);
	password[password_length] = '\0';
	free(seed);
	free(expanded_seed);
	return password;
}

char* run_part_2(char** lines, size_t line_count) {
	char* seed = NULL;
	unsigned long password_start = 0;
	unsigned long password_length = 0;
	long add_to_start = 100000000000000;
	if (!parse_input(lines, line_count, &seed, &password_start, &password_length)) {
		return 0;
	}
	password_start += add_to_start;
	printf("Seed: %s\n", seed);
	printf("Password start: %lu\n", password_start);
	printf("Password length: %lu\n", password_length);
	char* password = expand_seed_efficient(seed, password_start, password_length);
	free(seed);
	return password;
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
		char* result_part_1 = run_part_1(lines, count);
		printf("Part 1: %s\n", result_part_1);
		free(result_part_1);
	}
	if (arguments.run_part_2) {
		char* result_part_2 = run_part_2(lines, count);
		printf("Part 2: %s\n", result_part_2);
		free(result_part_2);
	}

	free(input);
	return 0;
}
