#include <stdlib.h>
#include <string.h>
#include "session.h"

static void *copy_bytes(const void *src, size_t len)
{
	void *dst;

	dst = malloc(len);
	if (dst)
		memcpy(dst, src, len);
	return (dst);
}

session_t *session_create(const char *id, unsigned int uid,
		const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (!id)
		return (NULL);
	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return (NULL);

	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;
	s->id = (char *)copy_bytes(id, strlen(id) + 1);

	if (!s->id || !session_set_data(s, data, data_len))
	{
		session_destroy(s);
		return (NULL);
	}
	return (s);
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *copy = NULL;

	if (!s || (data_len > 0 && !data))
		return (0);

	if (data_len > 0)
	{
		copy = (unsigned char *)copy_bytes(data, data_len);
		if (!copy)
			return (0);
	}

	free(s->data);
	s->data = copy;
	s->data_len = data_len;
	return (1);
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
