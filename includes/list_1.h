#ifndef LIST_1_H
#define LIST_1_H
#include <stdbool.h> 


typedef struct elmlist_t {
    void *data;
    struct elmlist_t *suc;
    struct elmlist_t *pred;
} elmlist_t;

typedef struct{
  elmlist_t * head;
  elmlist_t * tail;
  int numelm;
} list_t ;

list_t * new_list();

void del_list(list_t ** ptrL, void (*ptrf) ());

void clean(list_t * L);
bool is_empty(list_t * L);
elmlist_t * get_head(list_t * L);
elmlist_t * get_tail(list_t * L);

int get_numelm(list_t *L);

void take_out(list_t *L, void *data);

void cons(list_t *L, void *data);

void queue(list_t *L, void *data);

void ordered_insert(list_t *L, void *data, int (*cmp_ptrf)(void *, void *));

void quick_sort(list_t *L, int (*cmpFct)(void *, void *));

void view_list(list_t *L, void (*ptrf)(void *));

void find(list_t *L, void **ptrKey, int (*cmpFct)(void *, void *), void (*delFct)(void *));

elmlist_t * get_suc(elmlist_t *E);

void * get_data(elmlist_t *E);

list_t * read_graph(const char *filename);

void set_suc(elmlist_t * E, elmlist_t * next);

#endif