#include <stdlib.h>
#include <stdio.h>

#include "list.h"

int main() {
	list_t *l = list_new();
	int *foo = malloc(sizeof(int));
	*foo = 42;
	int *bar = malloc(sizeof(int));
	*bar = 69;
	int *baz = malloc(sizeof(int));
	*baz = 1337;
	list_add_front(l, foo);
	list_add_front(l, bar);
	list_add_back(l, baz);

	printf("size: %ld\n", l->size);
	for (list_elem_t *e = l->front; e != NULL; e = e->next)
		printf("data: %d\n", *(int*)e->data);

	printf("deleting...\n");
	list_del(l, l->front->next);

	printf("size: %ld\n", l->size);
	for (list_elem_t *e = l->front; e != NULL; e = e->next)
		printf("data: %d\n", *(int*)e->data);

	list_free(l);
	return 0;
}

