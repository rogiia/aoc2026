#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifndef AOC_H
#define AOC_H

typedef struct {
	char* file_path;
	bool run_part_1;
	bool run_part_2;
} AOC_ARGUMENTS;

#define AOC_MAX_MAP_SIZE 10000
typedef struct {
	char** keys;
	int* values;
	uint32_t count;
} AOC_MAP_STRINGINT;

/* Initializes storage for up to AOC_MAX_MAP_SIZE entries.
 * Returns false on allocation failure, leaving the map empty. */
bool AOC_MAP_STRINGINT_INIT(AOC_MAP_STRINGINT* map);

/* Frees the first count keys and the map's storage. Keys must be
 * heap-allocated and owned by the map. The map is left empty. */
void AOC_MAP_STRINGINT_FREE(AOC_MAP_STRINGINT* map);

/* Looks up a key, writing its value to value when found. */
bool AOC_MAP_STRINGINT_GET(const AOC_MAP_STRINGINT* map, const char* key, int* value);

/* Inserts a copy of key or updates its existing value. Returns false if
 * the map is full, allocation fails, or an argument is invalid. */
bool AOC_MAP_STRINGINT_INSERT(AOC_MAP_STRINGINT* map, const char* key, int value);


/* Parses the arguments of the program into the strcuat AOC_ARGUMENTS.
 * Returns 0 if ok, 2 if error to parse arguments. */
int AOC_READ_ARGUMENTS(int argc, char** argv, AOC_ARGUMENTS* arguments);

/* Reads a whole file into a heap-allocated NUL-terminated string.
 * Returns NULL and prints an error on failure. Caller frees it. */
char* AOC_READ_FILE(char* path);

/* Splits input into a NULL-terminated array of heap-allocated lines.
 * LF and CRLF are recognized; a final line ending adds no extra line.
 * Empty input produces an empty array. On failure, returns NULL and sets
 * *count to zero. Free each line and then the array. */
char** AOC_SPLIT_LINES(const char* input, size_t* count);

#endif
