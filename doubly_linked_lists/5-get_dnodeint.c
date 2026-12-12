#include "lists.h"

/**
 * get_dnodeint_at_index - gets the node at a given index
 * @head: head of the list
 * @index: index of the node, starting at 0
 *
 * Return: address of the node, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i;

	for (i = 0; head != NULL && i < index; i++)
		head = head->next;
	return (head);
}
