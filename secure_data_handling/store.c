#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));

	if (!n)
		return (NULL);
	n->sess = s;
	n->next = NULL;
	return (n);
}

/* Takes ownership of s: it is stored, or destroyed on failure */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return (0);
	if (!st || !s->id)
	{
		session_destroy(s);
		return (0);
	}

	for (cur = st->head; cur; cur = cur->next)
	{
		if (cur->sess == s)
			return (0); /* already owned by the store */
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
	}

	n = node_create(s);
	if (!n)
	{
		session_destroy(s);
		return (0);
	}
	n->next = st->head;
	st->head = n;
	return (1);
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);

	for (cur = st->head; cur; cur = cur->next)
	{
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
	}
	return (NULL);
}

int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev = NULL;

	if (out)
		*out = NULL;
	if (!st || !id)
		return (0);

	for (cur = st->head; cur; prev = cur, cur = cur->next)
	{
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess; /* caller now owns it */
			else
				session_destroy(cur->sess);
			free(cur);
			return (1);
		}
	}
	return (0);
}

void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	for (cur = st->head; cur; cur = next)
	{
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
	}
	st->head = NULL;
}
