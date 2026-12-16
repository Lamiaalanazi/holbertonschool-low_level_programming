#include "hash_tables.h"

/**
 * hash_djb2 - computes the djb2 hash of a string
 * @str: null-terminated string to hash
 *
 * Return: hash value of the string
 */
unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash;
	int c;

	hash = 5381;
	while ((c = *str++) != '\0')
		hash = hash * 33 + c;

	return (hash);
}
