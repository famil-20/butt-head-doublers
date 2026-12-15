#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#define ULLI unsigned long long int

ULLI make_butt_head_doubler(ULLI *number);
ULLI butt_head_doubler_brute_force();
void butt_head_doubler_division();
ULLI power_of_10(int n);
int number_of_digits(ULLI number);

int main(int argc, char* argv[]) {
	// ULLI a = 76153219;
	// ULLI result = make_butt_head_doubler(&a);
	// printf("Result is: %llu", result);

	// ULLI bhd = butt_head_doubler_division();

	butt_head_doubler_division();

	// printf("Found number: %llu\n", bhd);

	return 0;
}


// Better method
// 2*(a*10^x + b*10 + c) = c*10^x + a*10^(x-1) + b
// 19a*10^(x-1) + 19b = c(10^x - 2) -> First step is to find right part that is divisible by 19
// Let's say, x=17 (one of solutions)
// a*10^16 + b = c*5263157894736842
// Left side is basically the original number but last digit (c) removed
// c * <this_number> should have x number of digits

void butt_head_doubler_division() {
	int x = 2;

	while (true) {
		ULLI c_factor = power_of_10(x) - 2;
		// printf("power of 10 for %d\n", x);
		// printf("%llu\n", c_factor);

		if (c_factor % 19 == 0) {
			// printf("We are here: %llu\n", c_factor/19);
			// printf("We are here (c_factor): %llu\n", c_factor);
			ULLI c_factor_divided = c_factor / 19;
			for (int c = 1;c <= 9;c++) {
				// printf("x is: %d\n", x);
				// printf("c is: %d\n", c);
				if (number_of_digits(c * c_factor_divided) == x) {
					printf("Found this one: %llu\n", c * c_factor_divided * 10 + c);
				}
			}
		}
		x++;
	}
}


ULLI power_of_10(int n) {
	ULLI result = 1;
	for (int i = 1;i <= n;i++) {
		result *= 10;
	}
	return result;
}

int number_of_digits(ULLI number) {
	int count = 0;
	 
	// printf("checking number of digits for: %llu\n", number);
	// iterate at least once, then until n becomes 0
	// remove last digit from n in each iteration
	// increase count by 1 in each iteration
	do {
	number /= 10;
	++count;
	} while (number != 0);

	// printf("finished checking number of digits, it is: %d\n", count);
	// printf("Number of digits: %d\n", count);
	return count;
}

// Brute force method

ULLI butt_head_doubler_brute_force() {
	ULLI found_number;
	int current_found_index = 0;
	// ULLI current_number = 105263157894736842;
	ULLI current_number = 1;

	while (true) {
		ULLI butt_head = make_butt_head_doubler(&current_number);
		
		if (butt_head == current_number * 2) {
			found_number = current_number;
			break;
		}
		
		current_found_index++;
		current_number++;
	}

	return found_number;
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
