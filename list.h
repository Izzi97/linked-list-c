#include <stdbool.h>

typedef struct list_elem_s list_elem_t;

typedef struct list_elem_s {
	list_elem_t *prev;
	list_elem_t *next;
	void *data;
} list_elem_t;

typedef struct {
	list_elem_t *front;
	list_elem_t *back;
	size_t size;
} list_t;

list_t* list_new();
bool list_add_front(list_t *l, void *d);
bool list_add_back(list_t *l, void *d);
void list_del_front(list_t *l);
void list_del_back(list_t *l);
bool list_del(list_t *l, list_elem_t *e);
void list_free(list_t *l);

