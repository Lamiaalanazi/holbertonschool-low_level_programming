#include "main.h"

/**
 * check_divisors - checks if a number has no divisor from i upwards
 * @n: the number, greater than 1
 * @i: the divisor to test, starting at 2
 *
 * Return: 1 if no divisor is found, 0 otherwise
 */
int check_divisors(int n, int i)
{
	if (i > n / i)
		return (1);
	if (n % i == 0)
		return (0);
	return (check_divisors(n, i + 1));
}

/**
 * is_prime_number - checks if a number is a prime number
 * @n: the number
 *
 * Return: 1 if n is a prime number, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (check_divisors(n, 2));
}
