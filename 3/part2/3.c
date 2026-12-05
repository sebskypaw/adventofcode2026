#include <stdio.h>
#include <math.h>

const char TREE = '#';
const char GROUND = '.';
const size_t INPUT_SIZE = 256 * 256;

int main(int argc, char** argv) {
	printf("foggy forest finder v2\n");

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
			// search lower right quadrant for second corner
			int x1 = origin % width;
			int y1 = (int)(origin / width);
			int y2 = y1;
			int i;
			do {
				int x2 = x1;
				do {
					x2 ++;
					i = x2 + y2 * width;
					if (input[i] == TREE) {
						// get x/y component distances
						int dx = x2 - x1;
						int dy = y2 - y1;
						// prevent rolling back around to previous line
						if (x1 < dy)
							continue;
						// check other corner
						int other = origin - dy + dx * width;
						if (other < INPUT_SIZE && input[other] != TREE)
							continue;
						// check last corner
						int last = i - dy + dx * width;
						if (last < INPUT_SIZE && input[last] != TREE)
							continue;
						// all sides equidistant!
						count ++;
					}
				} while (x2 < width - 1); // last column already matched
				y2 ++;
			} while (y2 < width - 1); // last line already matched to previous
		}
	}

	printf("squares of trees: %i\n", count);
	return 0;
}
