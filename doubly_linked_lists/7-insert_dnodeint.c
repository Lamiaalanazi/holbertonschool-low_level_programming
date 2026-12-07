#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a node at the given index
 * @h: address of the head pointer
 * @idx: zero-based insertion index
 * @n: value to store in the new node
 *
 * Return: address of the new node, or NULL on failure
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *prev;
	dlistint_t *new_node;

	if (h == NULL)
		return (NULL);
	if (idx == 0)
		return (add_dnodeint(h, n));

	prev = *h;
	while (prev != NULL && idx > 1)
	{
		prev = prev->next;
		idx--;
	}

	if (prev == NULL)
		return (NULL);
	if (prev->next == NULL)
		return (add_dnodeint_end(h, n));

	new_node = malloc(sizeof(*new_node));
	if (new_node == NULL)
		return (NULL);

	new_node->n = n;
	new_node->prev = prev;
	new_node->next = prev->next;
	new_node->next->prev = new_node;
	prev->next = new_node;

	return (new_node);
}
