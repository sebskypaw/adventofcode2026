#include <stdio.h>
#include <stdlib.h>

typedef struct id_counter {
	int id;
	int count;
	struct id_counter* next;
} id_counter;

int main() {
	printf("santas super sorter septillion\n");
	printf("should the binary elves look for most [c]ommon or most [u]ncommon ids?\n");
	char mode;
	while (scanf("%c", mode) == EOF && (mode != 'c' || mode != 'u')) {
		printf("santa wants a single character, c u");
	}

	FILE* input = fopen("input.txt", "r");
	if (input == NULL) {
		printf("hohoho... you need input.txt for christmas!");
		return 1;
	}

	// get ids from input and create linked list with id count
	printf("binary elves hard at work...\n");
	int i;
	char* line;
	size_t len = 4;
	id_counter counter;
	while (getline(&line, &len, input) != EOF) {
		if (sscanf(line, "%i", &i) == EOF) {
			printf("naughty list! your input is malformed!");
			return 1;
		}
		id_counter* head = &counter;
		id_counter* next = head;
		bool found = false;
		while (true) {
			if (i == head->id) {
				found = true;
				head->count ++;
				break;
			}
			next = head->next;
			if (next != NULL)
				head = head->next;
			else
				break;
		}
		if (!found) {
			head->next = (id_counter*)malloc(sizeof(id_counter));
			head->next->id = i;
			head->next->count = 1;
		}
	}

	// find the top 3 most common (or uncommon) ids
	id_counter* top[3]; 
	id_counter* head = &counter;
	while (head != NULL) {
		for (int i = 0; i < 3; i ++) {
			if (top[i] == NULL || top[i]->id == 0) {
				top[i] = head;
				break;
			}
			if ((mode == 'c' && top[i]->count < head->count) ||
			    top[i]->count > head->count) {
				for (int j = 2; j > i; j --) {
					top[j] = top[j - 1];
				}
				top[i] = head;
				break;
			}
		}
		head = head->next;
	}
	if (mode == 'c')
		printf("tippity top ids:\n");
	else
		printf("bippity bottom ids:\n");
	for (int i = 0; i < 3; i ++)
		printf("%i: %i (x%i)\n", i, top[i]->id, top[i]->count);

	// multiply top 3 ids
	int result = top[0]->id * top[1]->id * top[2]->id;
	printf("multiplied: %i\n", result);
	
	// clean up linked list chain
	head = counter.next;
	while (head != NULL) {
		id_counter* next = head->next;
		free(head);
		head = next;
	}

	fclose(input);
	return 0;
}
