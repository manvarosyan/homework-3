#include <stdio.h>
#include <stdlib.h>

void cleanup1(void) {
	printf("Cleanup function 1");
}

void cleanup2(void) {
	printf("Cleanup function 2");
}

int main(void) {
	if (atexit(cleanup1) != 0) {
		perror("Failed to register cleanup1");
		return 1;
	}
	if (atexit(cleanup2) != 0) {
		perror("Failed to register cleanup2");
		return 1;
	}

	printf("Main function: ");

	exit(0);

	printf("This line will never be printed");

	return 0;
}
