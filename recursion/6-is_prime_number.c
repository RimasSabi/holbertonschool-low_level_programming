#include "main.h"

/**
 * check_prime - Checks if a number is prime.
 * @n: The given number.
 * @i: The current divisor.
 *
 * Return: 1 if prime, otherwise 0.
 */
static int check_prime(int n, int i)
{
	if (i > n / i)
		return (1);

	if (n % i == 0)
		return (0);

	return (check_prime(n, i + 1));
}

/**
 * is_prime_number - Checks if a number is prime.
 * @n: The given number.
 *
 * Return: 1 if prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (check_prime(n, 2));
}
