#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - create a self-contained session
 * @id: session id (copied)
 * @uid: user id
 * @data: initial data (copied), may be NULL if data_len is 0
 * @data_len: length of data
 *
 * Return: new session, or NULL on failure (nothing leaked)
 */
session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t id_len;

	if (id == NULL || (data == NULL && data_len > 0))
		return (NULL);

	s = malloc(sizeof(*s));
	if (s == NULL)
		return (NULL);

	s->id = NULL;
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	id_len = strlen(id) + 1;
	s->id = malloc(id_len);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	memcpy(s->id, id, id_len);

	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return (s);
}

/**
 * session_set_data - replace the session data safely
 * @s: session
 * @data: new data (copied), may be NULL if data_len is 0
 * @data_len: new length; 0 clears and frees the data
 *
 * Return: 1 on success, 0 on failure (session left unchanged)
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (s == NULL)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	if (data == NULL)
		return (0);

	tmp = malloc(data_len);
	if (tmp == NULL)
		return (0);

	memcpy(tmp, data, data_len);
	free(s->data);
	s->data = tmp;
	s->data_len = data_len;
	return (1);
}

/**
 * session_destroy - free a session and everything it owns
 * @s: session (may be NULL)
 */
void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	free(s->id);
	s->id = NULL;
	free(s->data);
	s->data = NULL;
	s->data_len = 0;
	free(s);
}
