#include <stdbool.h>
#include <stdlib.h>

#include "list.h"

list_t* list_new() {
	return calloc(1, sizeof(list_t));
}

bool list_add_front(list_t *l, void* d) {
	if (!l || !d) return false;

	list_elem_t *e = calloc(1, sizeof(list_elem_t));
	if (!e) return false;

	e->data = d;
	if (l->size == 0) {
		l->front = e;
		l->back = e;
	} else {
		l->front->prev = e;
		e->next = l->front;
		l->front = e;
	}
	l->size++;
	return true;
}

bool list_add_back(list_t *l, void *d) {
	if (!l || !d) return false;

	list_elem_t *e = calloc(1, sizeof(list_elem_t));
	if (!e) return false;

	e->data = d;
	if (l->size == 0) {
		l->front = e;
		l->back = e;
	} else {
		l->back->next = e;
		e->prev = l->back;
		l->back = e;
	}
	l->size++;
	return true;
}

void list_del_front(list_t *l) {
	if (!l) return;
	if (l->size == 0) return;

	list_elem_t *e = l->front;
	if (l->size == 1) {
		l->front = NULL;
		l->back = NULL;
	} else {
		l->front = e->next;
		l->front->prev = NULL;
	}

	l->size--;
	free(e);
}

void list_del_back(list_t *l) {
	if (!l) return;
	if (l->size == 0) return;

	list_elem_t *e = l->back;
	if (l->size == 1) {
		l->front = NULL;
		l->back = NULL;
	} else {
		l->back = e->prev;
		l->back->next = NULL;
	}

	l->size--;
	free(e);
}

bool list_del(list_t *l, list_elem_t *e) {
	if (!l || !e) return false;
	if (l->size == 0) return false;

	if (e == l->front) {
		list_del_front(l);
		return true;
	}
	if (e == l->back) {
		list_del_back(l);
		return true;
	}

	for (list_elem_t *c = l->front; c != NULL; c = c->next) {
		if (c == e) {
			c->prev->next = c->next;
			c->next->prev = c->prev;
			l->size--;
			free(c);
			return true;
		}
	}

	return false;
}

void list_free(list_t *l) {
	if (!l) return;

	for (list_elem_t *e = l->front; e != NULL; e = e->next) {
		free(e->data);
		free(e->prev);
	}
	free(l->back);
	free(l);
}

