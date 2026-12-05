#include <stdio.h>

const char TREE = '#';
const char GROUND = '.';
const size_t INPUT_SIZE = 256 * 256;

int main(int argc, char** argv) {
	printf("foggy forest finder\n");

	char input[INPUT_SIZE];
	for (int i = 0; i < INPUT_SIZE; i ++) {
		char c = getc(stdin);
		if (c == EOF)
			break;
		input[i] = c;
	}

	int width = 0;
	while (width != INPUT_SIZE && input[width] != '\n')
		width ++;
	if (width == INPUT_SIZE) {
		fprintf(stderr, "got lost in the forest...");
		return 1;
	}
	width ++; // +1 to account for newlines

	// find and count squares of trees
	int count = 0;
	for (int origin = 0; input[origin] != 0; origin ++) {
		if (input[origin] == TREE) {
			// iterate through possible top edges
			int size = 0;
			int x = origin;
			do {
				size ++;
				x ++;
				if (input[x] == TREE) {
					// check bottom left corner
					int left = origin + size * width;
					if (left < INPUT_SIZE && input[left] != TREE)
						continue;
					// check bottom right corner
					int right = origin + size * width + size;
					if (right < INPUT_SIZE && input[right] != TREE)
						continue;
					// all sides equidistant!
					count ++;
				}
			} while (input[x] != '\n' && input[x] != 0);
		}
	}

	printf("squares of trees: %i\n", count);
	return 0;
}
