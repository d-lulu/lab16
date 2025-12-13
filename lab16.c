#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>


double* full_el(double* p_arr, int n);
void print_array(double* p_arr, int n);
double* calc_elements(double* p_arr, int n);
int delete_k(double* p_arr, int n);
double* insert(double* p_arr, int* n, int num);

main() {

	system("chcp 1251");

	double* arr;
	int size;
	printf("Введите количество элементов: ");
	scanf("%d", &size);
	arr = (double*)(malloc(size * sizeof(double)));

	full_el(arr, size);
	printf("\nНачальный массив:\n");
	print_array(arr, size);

	double* arr1 = calc_elements(arr, size);
	printf("\n\nИзменненый массив:\n");
	print_array(arr1, size);

	
	/*printf("\n\nМассив с удаленными элементами:\n");
	print_array(arr, delete_k(arr, size));*/

	int number;
	int* p_size = &size;
	printf("\n\nВведите число, которое нужно вставить перед первым отрицательным элементом: ");
	scanf("%d", &number);
	printf("\nМассив с добавленным элементом:\n");
	print_array(insert(arr, p_size, number), size);

	free(arr1);


}

double* full_el(double* p_arr, int n) {

	double x = 2.83476;

	for (int i = 0; i < n; i++) {
		p_arr[i] = (x * x * x - 2 * x * x + x - 5) / 100;
		if (p_arr[i] > 0) x -= 0.3324;
		else x += 0.83498;
	}

	return p_arr;

}

void print_array(double* p_arr, int n) {

	for (int i = 0; i < n; i++) {
		printf("a[%d] = %.3lf, ", i, p_arr[i]);
	}

}

double* calc_elements(double* p_arr, int n) {

	double* arr1;
	arr1 = (double*)(malloc(n * sizeof(double)));

	for (int i = 0; i < n; i++) {

		arr1[i] = p_arr[i];
		if (i % 2 == 0) arr1[i] = 1;

	}

	return arr1;
}

int delete_k(double* p_arr, int n) {

	double sum = 0, sr;
	int count = 0;

	for (int i = 0; i < n; i++) sum += p_arr[i];
	sr = sum / n;

	for (int i = 0; i < n; i++) 
		if (p_arr[i] < sr) count++;

	for (int i = 0; i < (n - count); i++) 
		if (p_arr[i] < sr) {
			for (int j = i; j < (n - 1); j++) p_arr[j] = p_arr[j + 1];
			i--;
		}
	return n - count;

}

double* insert(double* p_arr, int* n, int num) {

	int size_n = (*n) + 1;
	int index = 0;

	if (p_arr == NULL) return NULL;

	for (int i = 0; i < size_n; i++)
		if (p_arr[i] < 0) {
			index = i;
			break;
		}

	double* p_arr_n = (double*)realloc(p_arr, size_n * sizeof(double));
	if (p_arr_n == NULL) return p_arr;
	p_arr = p_arr_n;

	for (int i = size_n - 1; i > index; i--)
		p_arr[i] = p_arr[i - 1];

	p_arr[index] = num;

	*n = size_n;

	return p_arr;

}
