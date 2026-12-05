# Singly Linked Lists

This project covers singly linked lists in C.

## Data structure

```c
typedef struct list_s
{
	char *str;
	unsigned int len;
	struct list_s *next;
} list_t;
```

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the `list_t` struct and function prototypes |
| `0-print_list.c` | Function that prints all elements of a `list_t` list |

## Compilation
cat > singly_linked_lists/README.md << 'EOF'
# Singly Linked Lists

This project covers singly linked lists in C.

## Data structure

```c
typedef struct list_s
{
	char *str;
	unsigned int len;
	struct list_s *next;
} list_t;
```

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the `list_t` struct and function prototypes |
| `0-print_list.c` | Function that prints all elements of a `list_t` list |

## Compilation
quit

## Author

Leen Alsaif

| `1-list_len.c` | Function that returns the number of elements in a `list_t` list |
| `2-add_node.c` | Function that adds a new node at the beginning of a `list_t` list |
| `3-add_node_end.c` | Function that adds a new node at the end of a `list_t` list |
| `4-free_list.c` | Function that frees a `list_t` list |
