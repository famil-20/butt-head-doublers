#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <gmp.h>
#define ULLI unsigned long long int

ULLI make_butt_head_doubler(ULLI *number);
ULLI butt_head_doubler_brute_force();

void butt_head_doubler_division();
void power_of_10(mpz_t result, int n);
void number_of_digits(int* result, mpz_t number);
void print_message_with_mpz(char* message, mpz_t number);

int main(int argc, char* argv[]) {
	// ULLI a = 76153219;
	// ULLI result = make_butt_head_doubler(&a);
	// printf("Result is: %llu", result);

	// ULLI bhd = butt_head_doubler_division();

	butt_head_doubler_division();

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
		mpz_t c_factor;
		power_of_10(c_factor, x);
		mpz_sub_ui(c_factor, c_factor, 2);
		
		mpz_t modulus;
		mpz_mod_ui(modulus, c_factor, 19);

		if (mpz_cmp_ui(modulus, 0) == 0) {
			mpz_t c_factor_divided;
			mpz_cdiv_q_ui(c_factor_divided, c_factor, 19);

			for (int c = 1;c <= 9;c++) {
				mpz_t c_times_c_factor_divided;
				mpz_mul_ui(c_times_c_factor_divided, c_factor_divided, c);

				int number_of_digits_result;
				number_of_digits(&number_of_digits_result, c_times_c_factor_divided);

				if (number_of_digits_result == x) {
					mpz_t found_number;
					mpz_mul_ui(found_number, c_factor_divided, c);
					mpz_mul_ui(found_number, found_number, 10);
					mpz_add_ui(found_number, found_number, c);

					char* found_number_str;
					found_number_str = mpz_get_str(found_number_str, 10, found_number);

					printf("Found this one: %s\n", found_number_str);
				}
			}
		}
		x++;
	}
}


void power_of_10(mpz_t result, int n) {
	mpz_set_ui(result, 1);
	for (int i = 1;i <= n;i++) {
		mpz_mul_ui(result, result, 10);
	}
}

void number_of_digits(int* result, mpz_t number) {
	*result = 0;
	mpz_t number_temp;
	mpz_init_set(number_temp, number);
	 
	// iterate at least once, then until n becomes 0
	// remove last digit from n in each iteration
	// increase count by 1 in each iteration
	do {
		mpz_div_ui(number_temp, number_temp, 10);
		++*result;
	} while (mpz_cmp_ui(number_temp, 0) != 0);
}

void print_message_with_mpz(char* message, mpz_t number) {
	char* full_str;
	full_str = mpz_get_str(NULL, 10, number);
	printf("%s | ", message);
	mpz_out_str(stdout, 10, number);
	printf("\n");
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
