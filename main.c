#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#define ULLI unsigned long long int

ULLI make_butt_head_doubler(ULLI *number);
void butt_head_doubler(ULLI amount);

int main(int argc, char* argv[]) {
	// ULLI a = 76153219;
	// ULLI result = make_butt_head_doubler(&a);
	// printf("Result is: %llu", result);

	butt_head_doubler(1);

	return 0;
}

void butt_head_doubler(ULLI amount) {
	ULLI found_numbers[amount];
	int current_found_index = 0;
	bool found_all = 0;
	// ULLI current_number = 105263157894736842;
	ULLI current_number = 1;

	while (!found_all) {
		ULLI butt_head = make_butt_head_doubler(&current_number);
		
		// printf("butt_head is: %llu\n", butt_head);

		if (butt_head == current_number * 2) {
			found_numbers[current_found_index] = current_number;
			if (current_found_index == amount - 1) {
				found_all = 1;
			}
		}
		
		current_found_index++;
		current_number++;
	}

	printf("Found this one: %llu\n", found_numbers[0]);
}

ULLI make_butt_head_doubler(ULLI *number) {
	ULLI result, number_cut_last_digit;
	int first_digit, last_digit, count;
	// printf("Number: %llu\n", *number);
	last_digit = *number % 10;
	// printf("Last digit is: %d\n", last_digit);

	count = log10(*number);

	first_digit = *number / powl(10, count);
	// printf("first digit is: %d\n", first_digit);

	number_cut_last_digit = (*number - last_digit) / 10;
	// printf("Cut last digit: %llu\n", number_cut_last_digit);

	result = last_digit * powl(10, count) + number_cut_last_digit;

	return result;
}
