#include "aoc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool AOC_MAP_STRINGINT_INIT(AOC_MAP_STRINGINT* map) {
	if (map == NULL) {
		return false;
	}

	map->keys = calloc(AOC_MAX_MAP_SIZE, sizeof(*map->keys));
	map->values = calloc(AOC_MAX_MAP_SIZE, sizeof(*map->values));
	map->count = 0;
	if (map->keys == NULL || map->values == NULL) {
		free(map->keys);
		free(map->values);
		map->keys = NULL;
		map->values = NULL;
		return false;
	}
	return true;
}

void AOC_MAP_STRINGINT_FREE(AOC_MAP_STRINGINT* map) {
	if (map == NULL) {
		return;
	}
	for (uint32_t i = 0; i < map->count; i++) {
		free(map->keys[i]);
	}
	free(map->keys);
	free(map->values);
	map->keys = NULL;
	map->values = NULL;
	map->count = 0;
}

bool AOC_MAP_STRINGINT_GET(const AOC_MAP_STRINGINT* map, const char* key, int* value) {
	if (map == NULL || key == NULL || value == NULL || map->keys == NULL || map->values == NULL) {
		return false;
	}
	for (uint32_t i = 0; i < map->count; i++) {
		if (strcmp(map->keys[i], key) == 0) {
			*value = map->values[i];
			return true;
		}
	}
	return false;
}

bool AOC_MAP_STRINGINT_INSERT(AOC_MAP_STRINGINT* map, const char* key, int value) {
	if (map == NULL || key == NULL || map->keys == NULL || map->values == NULL) {
		return false;
	}
	for (uint32_t i = 0; i < map->count; i++) {
		if (strcmp(map->keys[i], key) == 0) {
			map->values[i] = value;
			return true;
		}
	}
	if (map->count >= AOC_MAX_MAP_SIZE) {
		return false;
	}
	size_t length = strlen(key) + 1;
	char* copy = malloc(length);
	if (copy == NULL) {
		return false;
	}
	memcpy(copy, key, length);
	map->keys[map->count] = copy;
	map->values[map->count] = value;
	map->count++;
	return true;
}

static void AOC_PRINT_USAGE(const char *program) {
	fprintf(stderr,
			"Usage: %s <input-file> [--part <1|2>]\n\n"
			"Options:\n"
			"  -p, --part <1|2>  run only the selected part (repeatable)\n"
			"  -h, --help        show this help\n",
			program);
}

static int AOC_ARGUMENT_ERROR(const char *program, const char *message) {
	fprintf(stderr, "error: %s\n", message);
	AOC_PRINT_USAGE(program);
	return 2;
}

int AOC_READ_ARGUMENTS(int argc, char** argv, AOC_ARGUMENTS* arguments) {
	arguments->file_path = NULL;
	arguments->run_part_1 = false;
	arguments->run_part_2 = false;
   	bool filtered = false;

	for (int i = 1; i < argc; i++) {
		char *arg = argv[i];

		if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
			AOC_PRINT_USAGE(argv[0]);
			return 1;
		}

		if (strcmp(arg, "-p") == 0 || strcmp(arg, "--part") == 0) {
			if (i + 1 >= argc) {
				return AOC_ARGUMENT_ERROR(argv[0], "missing value for --part");
			}
			if (strcmp(argv[++i], "1") == 0) {
				arguments->run_part_1 = true;
			} else if (strcmp(argv[i], "2") == 0) {
				arguments->run_part_2 = true;
			} else {
				return AOC_ARGUMENT_ERROR(argv[0], "--part must be 1 or 2");
			}
			filtered = true;
		} else if (strncmp(arg, "--part=", 7) == 0) {
			if (strcmp(arg + 7, "1") == 0) {
				arguments->run_part_1 = true;
			} else if (strcmp(arg + 7, "2") == 0) {
				arguments->run_part_2 = true;
			} else {
				return AOC_ARGUMENT_ERROR(argv[0], "--part must be 1 or 2");
			}
			filtered = true;
		} else if (arg[0] == '-' && arg[1] != '\0') {
			fprintf(stderr, "error: unknown option: %s\n", arg);
			AOC_PRINT_USAGE(argv[0]);
			return 2;
		} else if (arguments->file_path == NULL) {
			arguments->file_path = arg;
		} else {
			fprintf(stderr, "error: unexpected argument: %s\n", arg);
			AOC_PRINT_USAGE(argv[0]);
			return 2;
		}
	}

	if (!filtered) {
		arguments->run_part_1 = true;
		arguments->run_part_2 = true;
	}

	if (arguments->file_path == NULL) {
		AOC_PRINT_USAGE(argv[0]);
		return 2;
	}
	return 0;
}

char* AOC_READ_FILE(char* path) {
	FILE* file = fopen(path, "r");
	if (file == NULL) {
		fprintf(stderr, "error reading file %s\n", path);
		return NULL;
	}

	if (fseek(file, 0, SEEK_END) != 0) {
		fprintf(stderr, "error: could not seek in input file '%s'\n", path);
		fclose(file);
		return NULL;
	}

	long length = ftell(file);
	if (length < 0) {
		fprintf(stderr, "error: could not determine the size of '%s'\n", path);
		fclose(file);
		return NULL;
	}

	if (fseek(file, 0, SEEK_SET) != 0) {
		fprintf(stderr, "error: could not seek in input file '%s'\n", path);
		fclose(file);
		return NULL;
	}

	char *data = malloc((size_t)length + 1);
	if (data == NULL) {
		fprintf(stderr, "error: out of memory while reading '%s'\n", path);
		fclose(file);
		return NULL;
	}

	size_t read = fread(data, 1, (size_t)length, file);
	if (read != (size_t)length && ferror(file)) {
		fprintf(stderr, "error: could not read input file '%s'\n", path);
		free(data);
		fclose(file);
		return NULL;
	}

	data[read] = '\0';
	fclose(file);
	return data;
}

char** AOC_SPLIT_LINES(const char* input, size_t* count) {
	if (count == NULL) {
		return NULL;
	}
	*count = 0;
	if (input == NULL) {
		return NULL;
	}

	size_t line_count = 0;
	for (const char* p = input; *p != '\0'; p++) {
		if (*p == '\n') {
			line_count++;
		} else if (p[1] == '\0') {
			line_count++;
		}
	}

	char** lines = calloc(line_count + 1, sizeof(*lines));
	if (lines == NULL) {
		return NULL;
	}

	const char* start = input;
	for (size_t i = 0; i < line_count; i++) {
		const char* end = strchr(start, '\n');
		if (end == NULL) {
			end = start + strlen(start);
		}
		size_t length = (size_t)(end - start);
		if (*end == '\n' && length > 0 && start[length - 1] == '\r') {
			length--;
		}
		lines[i] = malloc(length + 1);
		if (lines[i] == NULL) {
			for (size_t j = 0; j < i; j++) {
				free(lines[j]);
			}
			free(lines);
			return NULL;
		}
		memcpy(lines[i], start, length);
		lines[i][length] = '\0';
		start = *end == '\n' ? end + 1 : end;
	}
	*count = line_count;
	return lines;
}
