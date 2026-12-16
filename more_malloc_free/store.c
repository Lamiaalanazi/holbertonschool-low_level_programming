#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initialize an empty store
 * @st: store
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * node_create - allocate a list node holding a session
 * @s: session
 *
 * Return: new node, or NULL on failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n;

	n = malloc(sizeof(*n));
	if (n == NULL)
		return (NULL);
	n->sess = s;
	n->next = NULL;
	return (n);
}

/**
 * store_add - insert a session into the store
 * @st: store
 * @s: session to insert
 *
 * Ownership rule: the store takes ownership of @s.
 * On success the store keeps it; on any failure (invalid input,
 * duplicate id, allocation failure) @s is destroyed here so that
 * nothing is leaked. A session already in the store is never freed.
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (s == NULL)
		return (0);

	if (st == NULL || s->id == NULL)
	{
		session_destroy(s);
		return (0);
	}

	for (cur = st->head; cur != NULL; cur = cur->next)
	{
		if (cur->sess == s)
			return (0);
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
	}

	n = node_create(s);
	if (n == NULL)
	{
		session_destroy(s);
		return (0);
	}

	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - find a session by id
 * @st: store
 * @id: id to look for
 *
 * Return: session (still owned by the store), or NULL
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (st == NULL || id == NULL)
		return (NULL);

	for (cur = st->head; cur != NULL; cur = cur->next)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
	}
	return (NULL);
}

/**
 * store_delete - remove a session by id
 * @st: store
 * @id: id to remove
 * @out: if not NULL, receives the removed session and the caller
 *       becomes its owner (it is NOT destroyed); if NULL, the
 *       session is destroyed here
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;
	session_t *s;

	if (out)
		*out = NULL;

	if (st == NULL || id == NULL)
		return (0);

	prev = NULL;
	cur = st->head;
	while (cur != NULL)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			s = cur->sess;
			cur->sess = NULL;
			cur->next = NULL;
			free(cur);

			if (out)
				*out = s;
			else
				session_destroy(s);
			return (1);
		}
		prev = cur;
		cur = cur->next;
	}
	return (0);
}

/**
 * store_destroy - free every node and session in the store
 * @st: store; left empty and reusable, safe to call repeatedly
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;
	session_t *s;

	if (st == NULL)
		return;

	cur = st->head;
	st->head = NULL;
	while (cur != NULL)
	{
		next = cur->next;
		s = cur->sess;
		cur->sess = NULL;
		cur->next = NULL;
		session_destroy(s);
		free(cur);
		cur = next;
	}
}
