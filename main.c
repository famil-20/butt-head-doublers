#include <stdio.h>
#include <stdbool.h>
#include <math.h>

unsigned long long int make_butt_head_doubler(unsigned long long int *number);

int main(int argc, char* argv[]) {
	unsigned long long int a = 76153219;
	unsigned long long int result = make_butt_head_doubler(&a);
	printf("Result is: %llu", result);
	return 0;
}

void budd_head_doubler(unsigned long long int amount) {
	unsigned long long int found_numbers[amount];
	bool found_all = 0;
	unsigned long long int start_number = 0;

	while (!found_all) {

	}
}

unsigned long long int make_butt_head_doubler(unsigned long long int *number) {
	unsigned long long int result, number_cut_last_digit;
	int first_digit, last_digit, count;
	printf("Number: %llu\n", *number);
	last_digit = *number % 10;
	printf("Last digit is: %d\n", last_digit);

	count = log10(*number);

	first_digit = *number / pow(10, count);
	printf("first digit is: %d\n", first_digit);

	number_cut_last_digit = (*number - last_digit) / 10;

	result = last_digit * pow(10, count) + number_cut_last_digit;

	return result;
}
