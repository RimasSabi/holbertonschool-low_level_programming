#include "hash_tables.h"

/**
 * key_index - returns the index of a key
 * @key: key to calculate the index for
 * @size: size of the hash table array
 *
 * Return: index of the key
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	if (key == NULL || size == 0)
		return (0);

	return (hash_djb2(key) % size);
}
