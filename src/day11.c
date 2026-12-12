#include "aoc.h"

#include <limits.h>
#include <stdint.h>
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

typedef struct {
	long long lo, hi;
} AccRange;

typedef struct {
	AccRange* ranges;
	size_t n;
} PossibleAccs;

__extension__ typedef __int128 WideInt;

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

bool meets_condition(Condition c, long long n) {
	if (c.type == NO_COND) {
		return true;
	} else if (c.type == LESS) {
		return n < c.y;
	} else if (c.type == GREATER) {
		return n > c.y;
	}
	return false;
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

static int compare_ranges(const void* a, const void* b) {
	const AccRange* x = a;
	const AccRange* y = b;
	return (x->lo > y->lo) - (x->lo < y->lo);
}

static void append_range(PossibleAccs* result, WideInt lo, WideInt hi) {
	if (lo < LLONG_MIN)
		lo = LLONG_MIN;
	if (hi > LLONG_MAX)
		hi = LLONG_MAX;
	if (lo <= hi && lo <= LLONG_MAX && hi >= LLONG_MIN) {
		result->ranges[result->n++] = (AccRange) { (long long)lo, (long long)hi };
	}
}

PossibleAccs run_instruction_reverse(Instruction ins, PossibleAccs paccs) {
	if ((ins.op != ADD && ins.op != SUBTRACT)
		|| (ins.cond.type != NO_COND && ins.cond.type != LESS && ins.cond.type != GREATER)) {
		fprintf(stderr, "error running instruction in reverse: invalid instruction\n");
		exit(EXIT_FAILURE);
	}
	if (paccs.n > SIZE_MAX / 2 / sizeof(AccRange)) {
		fprintf(stderr, "too many accumulator ranges\n");
		exit(EXIT_FAILURE);
	}
	PossibleAccs result = { NULL, 0 };
	if (paccs.n == 0)
		return result;
	result.ranges = malloc(paccs.n * 2 * sizeof(AccRange));
	if (result.ranges == NULL) {
		perror("cannot allocate accumulator ranges");
		exit(EXIT_FAILURE);
	}

	for (size_t i = 0; i < paccs.n; i++) {
		AccRange r = paccs.ranges[i];
		WideInt lo, hi;
		if (ins.op == ADD) {
			lo = (WideInt)r.lo - ins.x;
			hi = (WideInt)r.hi - ins.x;
		} else {
			lo = (WideInt)ins.x - r.hi;
			hi = (WideInt)ins.x - r.lo;
		}

		if (ins.cond.type == LESS && hi >= ins.cond.y)
			hi = (WideInt)ins.cond.y - 1;
		if (ins.cond.type == GREATER && lo <= ins.cond.y)
			lo = (WideInt)ins.cond.y + 1;
		append_range(&result, lo, hi);

		// Skipped branch: the original value equals the output.
		lo = r.lo;
		hi = r.hi;
		if (ins.cond.type == LESS) {
			if (lo < ins.cond.y)
				lo = ins.cond.y;
			append_range(&result, lo, hi);
		} else if (ins.cond.type == GREATER) {
			if (hi > ins.cond.y)
				hi = ins.cond.y;
			append_range(&result, lo, hi);
		}
	}

	qsort(result.ranges, result.n, sizeof(AccRange), compare_ranges);
	size_t merged = 0;
	for (size_t i = 0; i < result.n; i++) {
		AccRange r = result.ranges[i];
		if (merged > 0 && (WideInt)r.lo <= (WideInt)result.ranges[merged - 1].hi + 1) {
			if (r.hi > result.ranges[merged - 1].hi)
				result.ranges[merged - 1].hi = r.hi;
		} else {
			result.ranges[merged++] = r;
		}
	}
	result.n = merged;
	return result;
}

Instruction* parse_instructions(char** input, int num_lines) {
	Instruction* instructions = malloc(num_lines * sizeof(Instruction));
	if (instructions == NULL && num_lines != 0) {
		perror("cannot allocate instructions");
		return NULL;
	}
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

unsigned long run_part_2(char** lines, size_t line_count) {
	Instruction* instructions = parse_instructions(lines, line_count);
	if (instructions == NULL && line_count != 0) {
		fprintf(stderr, "cannot parse instructions\n");
		exit(EXIT_FAILURE);
	}
	PossibleAccs paccs = { malloc(sizeof(AccRange)), 1 };
	if (paccs.ranges == NULL) {
		perror("cannot allocate accumulator ranges");
		free(instructions);
		exit(EXIT_FAILURE);
	}
	paccs.ranges[0] = (AccRange) { 2026, 2026 };
	for (size_t i = line_count; i > 0; i--) {
		PossibleAccs next = run_instruction_reverse(instructions[i - 1], paccs);
		free(paccs.ranges);
		paccs = next;
	}
	WideInt count = 0;
	for (size_t i = 0; i < paccs.n; i++) {
		count += (WideInt)paccs.ranges[i].hi - paccs.ranges[i].lo + 1;
	}
	free(paccs.ranges);
	free(instructions);
	if (count > ULONG_MAX) {
		fprintf(stderr, "number of possible accumulators exceeds ULONG_MAX\n");
		exit(EXIT_FAILURE);
	}
	return (unsigned long)count;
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
		unsigned long result_part_2 = run_part_2(lines, count);
		printf("Part 2: %lu\n", result_part_2);
	}

	free(input);
	return 0;
}
