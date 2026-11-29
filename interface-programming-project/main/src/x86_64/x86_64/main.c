// Acknowledgements: https://www.geeksforgeeks.org/cpp/clock-function-in-c-c/
// Used for the clock() function and how to use it to measure the execution time

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_SIZE 4

extern void asmfunc(long long int n, float* x1, float* x2, float* y1, float* y2, float* z);
void cfunc(long long int n, float* x1, float* x2, float* y1, float* y2, float* z);

int main() {
	clock_t time_req;

	int n_ex = 4;
	float z_ex_sasm[4];
	float z_ex_c[4];
	float x1_ex[] = {1.5, 4.0, 3.5, 2.0};
	float x2_ex[] = {3.0, 2.5, 2.5, 1.0};
	float y1_ex[] = { 4.0, 3.0, 3.5, 3.0};
	float y2_ex[] = {2.0, 2.5, 1.0, 1.5};
	bool bPass_ex = true;

	printf("========== EXAMPLE ==========\n");
	asmfunc(n_ex, x1_ex, x2_ex, y1_ex, y2_ex, z_ex_sasm);
	printf("x86-64 Version:\n");
	for (int i = 0; i < n_ex; i++) {
		printf("Z[%d] = %f\n", i, z_ex_sasm[i]);
	}

	printf("\nC Version:\n");
	cfunc(n_ex, x1_ex, x2_ex, y1_ex, y2_ex, z_ex_c);
	for (int i = 0; i < n_ex; i++) {
		printf("Z[%d] = %f\n", i, z_ex_c[i]);
	}
	printf("\nCorrectness Test: \n");
	for (int i = 0; i < n_ex; i++) {
		if (z_ex_sasm[i] != z_ex_c[i]) {
			bPass_ex = false;
			break;
		}
	}

	if (bPass_ex == true) {
		printf("The x86-64 kernel output is CORRECT.\n");
	}
	else {
		printf("The x86-64 kernel output is NOT CORRECT.\n");
	}
	printf("=============================\n");


	int n = (int)pow(2, 30);
	float* z_sasm = (float*)malloc(n * sizeof(float));
	float* z_c = (float*)malloc(n * sizeof(float));
	float* x1 = (float*)malloc(n * sizeof(float));
	float* x2 = (float*)malloc(n * sizeof(float));
	float* y1 = (float*)malloc(n * sizeof(float));
	float* y2 = (float*)malloc(n * sizeof(float));
	bool bPass = true;

	for (int i = 0; i < n; i++) {
		x1[i] = (float)(rand() * 1.0 / 4);
		x2[i] = (float)(rand() * 1.0 / 4);
		y1[i] = (float)(rand() * 1.0 / 4);
		y2[i] = (float)(rand() * 1.0 / 4);
	}

	printf("\n========== TEST ===========\n");
	printf("x86-64 Version:\n\n");
	n = (int)pow(2, 30);
	time_req = clock();
	for (int i = 0; i < 30; i++) {
		asmfunc(n, x1, x2, y1, y2, z_sasm);
	}
	time_req = clock() - time_req;
	printf("Average Time (2^30): %f seconds\n", (float)time_req / CLOCKS_PER_SEC /30);
	n = (int)pow(2, 24);
	time_req = clock();
	for (int i = 0; i < 30; i++) {
		asmfunc(n, x1, x2, y1, y2, z_sasm);
	}
	time_req = clock() - time_req;
	printf("Average Time (2^24): %f seconds\n", (float)time_req / CLOCKS_PER_SEC / 30);
	n = (int)pow(2, 20);
	time_req = clock();
	for (int i = 0; i < 30; i++) {
		asmfunc(n, x1, x2, y1, y2, z_sasm);
	}
	time_req = clock() - time_req;
	printf("Average Time (2^20): %f seconds\n\n", (float)time_req / CLOCKS_PER_SEC / 30);

	for (int i = 0; i < 10; i++) {
		printf("Z[%d] = %f\n", i, z_sasm[i]);
	}

	printf("\nC Version:\n\n");
	n = (int)pow(2, 30);
	time_req = clock();
	for (int i = 0; i < 30; i++) {
		cfunc(n, x1, x2, y1, y2, z_c);
	}
	time_req = clock() - time_req;
	printf("Average Time (2^30): %f seconds\n", (float)time_req / CLOCKS_PER_SEC / 30);
	n = (int)pow(2, 24);
	time_req = clock();
	for (int i = 0; i < 30; i++) {
		cfunc(n, x1, x2, y1, y2, z_c);
	}
	time_req = clock() - time_req;
	printf("Average Time (2^24): %f seconds\n", (float)time_req / CLOCKS_PER_SEC / 30);
	n = (int)pow(2, 20);
	time_req = clock();
	for (int i = 0; i < 30; i++) {
		cfunc(n, x1, x2, y1, y2, z_c);
	}
	time_req = clock() - time_req;
	printf("Average Time (2^20): %f seconds\n\n", (float)time_req / CLOCKS_PER_SEC / 30);

	for (int i = 0; i < 10; i++) {
		printf("Z[%d] = %f\n", i, z_c[i]);
	}

	printf("\nCorrectness Test: \n");
	n = (int)pow(2, 30);
	for (int i = 0; i < n; i++) {
		if (z_sasm[i] != z_c[i]) {
			bPass = false;
			break;
		}
	}
	if (bPass == true) {
		printf("The x86-64 kernel output is CORRECT.\n");
	}
	else {
		printf("The x86-64 kernel output is NOT CORRECT.\n");
	}
	printf("=============================\n");

	free(z_sasm);
	free(z_c);
	free(x1);
	free(x2);
	free(y1);
	free(y2);
	return 0;
}

void cfunc(long long int n, float* x1, float* x2, float* y1, float* y2, float* z) {
	for (int i = 0; i < n; i++) {
		 z[i] = sqrtf(((x2[i] - x1[i]) * (x2[i] - x1[i])) + ((y2[i] - y1[i]) * (y2[i] - y1[i])));
	}
}
