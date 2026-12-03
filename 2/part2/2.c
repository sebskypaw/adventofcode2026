#include <stdio.h>
#include <stdlib.h>

const char* WAYPOINTS = "rvbgyo"; // ordered by distance
const size_t WAYPOINTS_SIZE = 6;
const size_t PROGRAM_SIZE = 1024;

int main(int argc, char* argv[]) {
	printf("colorobo combobulator\n");

	if (argc < 3) {
		fprintf(stderr, "usage: %s [input] [output]", argv[0]);
		return 1;
	}

	FILE* input = fopen(argv[1], "r");
	if (input == NULL) {
		fprintf(stderr, "bzzt! unable to open input program (%s)", argv[1]);
		return 1;
	}

	FILE* output = fopen(argv[2], "w");
	if (output == NULL) {
		fprintf(stderr, "clunk! unable to open output program (%s)", argv[2]);
		return 1;
	}

	char program[PROGRAM_SIZE];
	if (fgets(program, PROGRAM_SIZE, input) == NULL) {
		fprintf(stderr, "errr! unable to read input program (%s)", argv[1]);
		return 1;
	}

	// get count of each waypoint in program
	int* counts = calloc(sizeof(int), WAYPOINTS_SIZE);
	for (int i = 0; program[i] >= 'A'; i ++)
		for (int j = 0; j < WAYPOINTS_SIZE; j ++)
			if (program[i] == WAYPOINTS[j]) {
				counts[j] ++;
				break;
			}

	// rearrange program based on farthest distance
	int waypoint = 0;
	for (int i = 0; waypoint < WAYPOINTS_SIZE; i ++)
		if (counts[waypoint] > 0) {
			fputc(WAYPOINTS[waypoint], output);
			counts[waypoint] --;
		} else
			waypoint ++;

	free(counts);
	printf("ding!\n");
}
