#include "aoc.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

enum MicrowaveOperation {
	APPEND,
	MULTIPLY,
	DIVIDE,
	REPLACE,
	OCTAL,
	REMOVE
};

struct MicrowaveButton {
	enum MicrowaveOperation operation;
	int a;
	int b;
};

int count_buttons(char* str) {
	int count = 0;
	int length = strlen(str);
	for (int i = 0; i < length; i++) {
		if (str[i] == '[') {
			count++;
		}
	}
	return count;
}

 bool parse_microwave_buttons(char* str, struct MicrowaveButton* buttons, int num_buttons) {
	int length = strlen(str);
	int counter = 0;
	bool in_button = false;
	int num_a = -1;
	int num_b = -1;
	enum MicrowaveOperation op = -1;
	for (int i = 0; i < length; i++) {
		if (!in_button) {
			if (str[i] == '[') {
				in_button = true;
				op = -1;
				num_a = -1;
				num_b = -1;
				continue;
			}
		} else {
			if (str[i] == ']') {
				in_button = false;
				if ((int)op == -1) {
					op = APPEND;
				}
				struct MicrowaveButton btn = {
					op,
					num_a,
					num_b
				};
				buttons[counter] = btn;
				counter++;
				continue;
			} else if (str[i] == '*') {
				op = MULTIPLY;
			} else if (str[i] == '/') {
				op = DIVIDE;
			} else if (str[i] == '-' && str[i+1] == '>') {
				op = REPLACE;
				i++;
			} else if (str[i] == 'o' && str[i+1] == 'c' && str[i+2] == 't') {
				op = OCTAL;
				i += 2;
			} else if (str[i] == 'b' && str[i+1] == 'k' &&  str[i+2] == 's' &&
				str[i+3] == 'p') {
				op = REMOVE;
				i += 3;
			} else if (str[i] >= '0' && str[i] <= '9') {
				if (num_a == -1) {
					num_a = str[i] - '0';
				} else {
					num_b = str[i] - '0';
				}
			} else {
				fprintf(stderr, "Found unexpected character %c\n", str[i]);
				return false;
			}
		}
	}
	if (counter != num_buttons) {
		fprintf(stderr, "Found unexpected number of buttons %d (expected %d)\n", counter, num_buttons);
	}
	return true;
}

char* press_button(char* display, struct MicrowaveButton* button) {
	if (button->operation == APPEND) {
		if (strcmp(display, "0") == 0) {
			char* new_display = malloc(2);
			snprintf(new_display, 2, "%d", button->a);
			return new_display;
		}
		int length = strlen(display) + 2;
		if (length > 5) {
			return display;
		}
		char* new_display = malloc(length);
		snprintf(new_display, length, "%s%d", display, button->a);
		return new_display;
	} else if (button->operation == MULTIPLY) {
		int result = atoi(display) * button->a;
		int length = snprintf(NULL, 0, "%d", result);
		if (length > 4) {
			return display;
		}
		char* new_display = malloc(length + 1);
		snprintf(new_display, length + 1, "%d", result);
		return new_display;
	} else if (button->operation == DIVIDE) {
		int result = atoi(display) / button->a;
		int length = snprintf(NULL, 0, "%d", result);
		char* new_display = malloc(length + 1);
		snprintf(new_display, length + 1, "%d", result);
		return new_display;
	} else if (button->operation == REPLACE) {
		char from = '0' + button->a;
		char to = '0' + button->b;
		int length = strlen(display);
		char* new_display = malloc(length + 1);
		for (int i = 0; i < length; i++) {
			if (display[i] == from) {
				new_display[i] = to;
			} else {
				new_display[i] = display[i];
			}
		}
		new_display[length] = '\0';
		return new_display;
	} else if (button->operation == OCTAL) {
		int val = atoi(display);
		int length = snprintf(NULL, 0, "%o", val);
		if (length > 4) {
			return display;
		}
		char* new_display = malloc(length + 1);
		snprintf(new_display, length + 1, "%o", val);
		return new_display;
	} else if (button->operation == REMOVE) {
		int length = strlen(display) - 1;
		if (length == 0) {
			return "0";
		}
		char* new_display = malloc(length + 1);
		snprintf(new_display, length + 1, "%s", display);
		new_display[length] = '\0';
		return new_display;
	} else {
		fprintf(stderr, "invalid operation %d (%d)\n", button->operation, APPEND);
		return display;
	}
}

bool is_number_reachable(int number, char* display, struct MicrowaveButton* buttons, int num_buttons, int num_presses) {
	if (atoi(display) == number) {
		return true;
	}
	if (num_presses == 0) {
		return false;
	}
	for (int i = 0; i < num_buttons; i++) {
		char* new_display = press_button(display, &buttons[i]);
		if (is_number_reachable(number, new_display, buttons, num_buttons, num_presses -1)) {
			return true;
		}
	}
	return false;
}

bool is_display_seen(char* display, char** seen, int num_seen) {
	for (int i = 0; i < num_seen; i++) {
		if (strcmp(display, seen[i]) == 0) {
			return true;
		}
	}
	return false;
}

int find_all_possible_displays(char* display, struct MicrowaveButton* buttons, int num_buttons, int max_length, char** seen, int num_seen) {
	if (is_display_seen(display, seen, num_seen)) {
		return num_seen;
	} else {
		char* display_cpy = malloc(strlen(display) + 1);
		strcpy(display_cpy, display);
		seen[num_seen] = display_cpy;
		num_seen++;
	}

	for (int i = 0; i < num_buttons; i++) {
		char* new_display = press_button(display, &buttons[i]);
		num_seen = find_all_possible_displays(new_display, buttons, num_buttons, max_length, seen, num_seen);
	}

	return num_seen;
}

int run_part_1(char* input) {
	int num_buttons = count_buttons(input);
	struct MicrowaveButton* buttons = malloc(num_buttons * sizeof(struct MicrowaveButton));
	parse_microwave_buttons(input, buttons, num_buttons);
	int total = 0;
	char* display = "0";
	int max_number = 999;
	for (int i = 0; i <= max_number; i++) {
		if (is_number_reachable(i, display, buttons, num_buttons, 3)) {
			total += i;
		}
	}

	return total;
}

int run_part_2(char* input) {
	int num_buttons = count_buttons(input);
	struct MicrowaveButton* buttons = malloc(num_buttons * sizeof(struct MicrowaveButton));
	parse_microwave_buttons(input, buttons, num_buttons);
	int total = 0;
	char* display = "0";
	int max_length = 4;
	char** seen = malloc(10000 * sizeof(*seen));
	int num_seen = find_all_possible_displays(display, buttons, num_buttons, max_length, seen, 0);
	for (int i = 0; i < num_seen; i++) {
		total += atoi(seen[i]);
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
		int result_part_1 = run_part_1(lines[0]);
		printf("Part 1: %d\n", result_part_1);
	}
	if (arguments.run_part_2) {
		int result_part_2 = run_part_2(lines[0]);
		printf("Part 2: %d\n", result_part_2);
	}

	free(input);
	return 0;
}
