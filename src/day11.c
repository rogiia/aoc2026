#include "aoc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { ADD, SUBTRACT } Operation;

typedef enum { NO_COND, LESS, GREATER } ConditionType;

typedef struct {
	ConditionType type;
	long long y;
} Condition;

typedef struct {
	Operation op;
	long long x;
	Condition cond;
} Instruction;

Condition parse_condition(char* str) {
	Condition c;
	if (strncmp(str, "if ", 3) != 0) {
		perror("cannot parse condition: invalid format\n");
		return c;
	}

	int cond_pos = 7;
	if (str[cond_pos] == '<') {
		c.type = LESS;
	} else if (str[cond_pos] == '>') {
		c.type = GREATER;
	} else {
		perror("cannot parse condition: invalid format\n");
		return c;
	}

	char* endptr;
	long long val = strtoll(&str[cond_pos + 2], &endptr, 10);
	if (endptr[0] != '\0') {
		perror("cannot parse condition: invalid number\n");
		return c;
	}
	c.y = val;

	return c;
}

long long run_instruction(Instruction ins, long long acc) {
	if (ins.cond.type == LESS && acc >= ins.cond.y) {
		return acc;
	} else if (ins.cond.type == GREATER && acc <= ins.cond.y) {
		return acc;
	}

	if (ins.op == ADD) {
		return acc + ins.x;
	} else if (ins.op == SUBTRACT) {
		return ins.x - acc;
	}

	perror("cannot run instruction: invalid operation\n");
	return 0;
}

Instruction* parse_instructions(char** input, int num_lines) {
	Instruction* instructions = malloc(num_lines * sizeof(Instruction));
	for (int i = 0; i < num_lines; i++) {
		Instruction ins;
		if (strncmp(input[i], "acc = ", 6) != 0) {
			perror("invalid instruction\n");
			return NULL;
		}
		char* cond_p = strstr(input[i], " if ");
		if (cond_p == NULL) {
			ins.cond = (Condition) { NO_COND, 0 };
		} else {
			ins.cond = parse_condition(&cond_p[1]);
		}

		long long val = 0;
		if (sscanf(input[i], "acc = acc + %lli", &val) == 1) {
			ins.op = ADD;
			ins.x = val;
		} else if (sscanf(input[i], "acc = %lli - acc", &val) == 1) {
			ins.op = SUBTRACT;
			ins.x = val;
		} else {
			perror("invalid instruction\n");
			return NULL;
		}
		instructions[i] = ins;
	}
	return instructions;
}

long long run_part_1(char** lines, size_t line_count) {
	Instruction* instructions = parse_instructions(lines, line_count);
	long long acc = 2026;
	for (size_t i = 0; i < line_count; i++) {
		printf("[%lu/%lu] acc = %lli\n", i, line_count, acc);
		acc = run_instruction(instructions[i], acc);
	}
	return acc;
}

long long run_part_2(char** lines, size_t line_count) {
	for (size_t i = 0; i < line_count; i++) {
		printf("%s\n", lines[i]);
	}
	return 0;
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
		long long result_part_1 = run_part_1(lines, count);
		printf("Part 1: %lli\n", result_part_1);
	}
	if (arguments.run_part_2) {
		long long result_part_2 = run_part_2(lines, count);
		printf("Part 2: %lli\n", result_part_2);
	}

	free(input);
	return 0;
}
