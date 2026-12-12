#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be empty
 * @value: the value to duplicate
 *
 * Return: 1 on success, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	char *copy;
	unsigned long int index;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);
	copy = strdup(value);
	if (copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[index]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
	}

	node = malloc(sizeof(hash_node_t));
	if (node != NULL)
		node->key = strdup(key);
	if (node == NULL || node->key == NULL)
	{
		free(node);
		free(copy);
		return (0);
	}
	node->value = copy;
	node->next = ht->array[index];
	ht->array[index] =


cat > 3-hash_table_set.c << 'EOF'
#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be empty
 * @value: the value to duplicate
 *
 * Return: 1 on success, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	char *copy;
	unsigned long int index;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);
	copy = strdup(value);
	if (copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[index]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
	}

	node = malloc(sizeof(hash_node_t));
	if (node != NULL)
		node->key = strdup(key);
	if (node == NULL || node->key == NULL)
	{
		free(node);
		free(copy);
		return (0);
	}
	node->value = copy;
	node->next = ht->array[index];
	ht->array[index] = node;
	return (1);
}
