#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "list_1.h"
#include "job_1.h"

list_t * new_list() {
    list_t * L = (list_t *)malloc(sizeof(list_t));
    if (!L) {
        perror("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }
    L->head = L->tail = NULL;
    L->numelm = 0;
    return L;
}

void del_list(list_t ** ptrL, void (*ptrf)(void *)) {
    if (!ptrL || !*ptrL) return;
    clean(*ptrL);
    free(*ptrL);
    *ptrL = NULL;
}

void clean(list_t * L) {
    while (L->head) {
        elmlist_t * temp = L->head;
        L->head = L->head->suc;
        free(temp);
    }
    L->tail = NULL;
    L->numelm = 0;
}

bool is_empty(list_t * L) {
    return (L->numelm == 0);
}

elmlist_t * get_head(list_t * L) {
    return L->head;
}

elmlist_t * get_tail(list_t * L) {
    return L->tail;
}

int get_numelm(list_t * L) {

    return L->numelm;
}

void cons(list_t * L, void * data) {

    elmlist_t * new_elem = (elmlist_t *)malloc(sizeof(elmlist_t));
    if (!new_elem) {
        perror("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }
    new_elem->data = data;
    new_elem->suc = L->head;
    new_elem->pred = NULL;
    if (L->head) {
        L->head->pred = new_elem;
    } else {
        L->tail = new_elem;
    }
    L->head = new_elem;
    L->numelm++;
}

void queue(list_t * L, void * data) {

    elmlist_t * new_elem = (elmlist_t *)malloc(sizeof(elmlist_t));
    if (!new_elem) {
        perror("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }
    new_elem->data = data;
    new_elem->suc = NULL;
    new_elem->pred = L->tail;
    if (L->tail) {
        L->tail->suc = new_elem;
    } else {
        L->head = new_elem;
    }
    L->tail = new_elem;
    L->numelm++;
}

void find(list_t * L, void ** ptrKey, int (*cmpFct)(void *, void *), void (*delFct)(void *)) {
    for (elmlist_t * E = L->head; E; E = E->suc) {
        if (cmpFct(*ptrKey, E->data) == 0) {
            printf("Élément trouvé : %s\n", ((job_t *)E->data)->title);
            
            if (delFct && *ptrKey != E->data) {
                delFct(*ptrKey);
            }

            *ptrKey = E->data;
            return;
        }
    }
}


void ordered_insert(list_t * L, void * data, int (*cmp_ptrf)(void *, void *)) {

    elmlist_t * new_elem = (elmlist_t *)malloc(sizeof(elmlist_t));
    if (!new_elem) {
        perror("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }
    new_elem->data = data;
    new_elem->suc = NULL;
    new_elem->pred = NULL;

    if (!L->head) {
        L->head = L->tail = new_elem;
    } else {
        elmlist_t * current = L->head;
        while (current && cmp_ptrf(current->data, data) < 0) {
            current = current->suc;
        }
        if (!current) {
            new_elem->pred = L->tail;
            L->tail->suc = new_elem;
            L->tail = new_elem;
        } else if (!current->pred) {
            new_elem->suc = L->head;
            L->head->pred = new_elem;
            L->head = new_elem;
        } else {
            new_elem->suc = current;
            new_elem->pred = current->pred;
            current->pred->suc = new_elem;
            current->pred = new_elem;
        }
    }
    L->numelm++;
}

void view_list(list_t * L, void (*ptrf)(void *)) {
    printf("Liste : ");
    for (elmlist_t * E = L->head; E; E = E->suc) {
        ptrf(E->data);
    }
    printf("\n");
}

void * get_data(elmlist_t * E) {
    return E->data;
}

elmlist_t * get_suc(elmlist_t * E) {
    return E->suc;
}

void set_suc(elmlist_t * E, elmlist_t * next) {
    E->suc = next;
}

void take_out(list_t * L, void * data) {
    elmlist_t *E = L->head;
    while (E) {
        if (E->data == data) {
            if (E->pred) E->pred->suc = E->suc;
            if (E->suc) E->suc->pred = E->pred;
            if (L->head == E) L->head = E->suc;
            if (L->tail == E) L->tail = E->pred;
            free(E);
            L->numelm--;
            return;
        }
        E = E->suc;
    }
}
