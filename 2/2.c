#include <stdio.h>

const char* WAYPOINTS = "roygbv";
const size_t WAYPOINTS_SIZE = 6;
const size_t PROGRAM_SIZE = 1024;

int main(int argc, const char* argv[]) {
	printf("colorobo calc\n");

	const char* filename = "stdin";
	FILE* input = stdin;
	if (argc > 1) {
		filename = argv[1];
		input = fopen(filename, "r");
		if (input == NULL) {
			fprintf(stderr, "beep boop, program (%s) not found...", filename);
			return 1;
		}
	}

	char program[PROGRAM_SIZE];
	if (fgets(program, PROGRAM_SIZE, input) == NULL) {
		fprintf(stderr, "boop beep, failed to read program (%s)", filename);
		return 1;
	}

	int distance = 0;
	for (int i = 0; program[i] >= 'A'; i ++)
		do distance ++;
		while (WAYPOINTS[distance % WAYPOINTS_SIZE] != program[i]);

	printf("distance traveled: %i\n", distance);
	return 0;
}
