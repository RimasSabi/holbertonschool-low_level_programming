#include "main.h"

/**
 * find_sqrt - Finds the natural square root of a number.
 * @n: The given number.
 * @i: The current possible square root.
 *
 * Return: Natural square root or -1.
 */
int find_sqrt(int n, int i)
{
	if ((long)i * i == n)
		return (i);

	if ((long)i * i > n)
		return (-1);

	return (find_sqrt(n, i + 1));
}

/**
 * _sqrt_recursion - Returns the natural square root.
 * @n: The given number.
 *
 * Return: Natural square root or -1.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	return (find_sqrt(n, 0));
}
