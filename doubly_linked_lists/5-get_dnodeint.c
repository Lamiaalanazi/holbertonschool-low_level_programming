#include "lists.h"

/**
 * get_dnodeint_at_index - gets a node by its index in a doubly linked list
 * @head: pointer to the first node
 * @index: zero-based index of the node
 *
 * Return: pointer to the node, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	while (head != NULL && index > 0)
	{
		head = head->next;
		index--;
	}

	return (head);
}
