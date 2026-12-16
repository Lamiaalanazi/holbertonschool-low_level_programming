#include "hash_tables.h"

/**
 * key_index - finds the array index for a given key
 * @key: null-terminated key to hash
 * @size: size of the hash table array
 *
 * Return: the index of the key
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	return (hash_djb2(key) % size);
}
