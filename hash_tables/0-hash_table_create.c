#include <stdlib.h>
#include "hash_tables.h"

/**
 * hash_table_create - creates an empty hash table
 * @size: number of buckets to allocate
 *
 * Return: pointer to the new hash table, or NULL on failure
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *ht;

	if (size == 0)
		return (NULL);

	ht = malloc(sizeof(*ht));
	if (ht == NULL)
		return (NULL);

	ht->array = calloc(size, sizeof(*ht->array));
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}

	ht->size = size;
	return (ht);
}
