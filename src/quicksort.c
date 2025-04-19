#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../includes/job_1.h"
#include "../includes/list_1.h"
#include "../includes/rank.h"

void partition(list_t *L, elmlist_t *pivot, list_t *precedence, list_t *posteriority, int (*cmpFct)(void *, void *)) {
    elmlist_t *E = L->head;

    while (E) {
        elmlist_t *next = E->suc;

        if (E->pred) {
            E->pred->suc = E->suc;
        } else {
            L->head = E->suc;
        }

        if (E->suc) {
            E->suc->pred = E->pred;
        } else {
            L->tail = E->pred;
        }

        if (cmpFct(E->data, pivot->data) < 0) {
            E->suc = precedence->head;
            E->pred = NULL;
            if (precedence->head) {
                precedence->head->pred = E;
            } else {
                precedence->tail = E;
            }
            precedence->head = E;
            precedence->numelm++; 
        } else {
            E->suc = posteriority->head;
            E->pred = NULL;
            if (posteriority->head) {
                posteriority->head->pred = E;
            } else {
                posteriority->tail = E;
            }
            posteriority->head = E;
            posteriority->numelm++; 
        }

        E = next;
    }
}

void quick_sort(list_t *L, int (*cmpFct)(void *, void *)) {
    if (!L || L->numelm <= 1) return;

    elmlist_t *pivot = get_head(L);
    list_t *precedence = new_list();
    list_t *posteriority = new_list();

    L->head = pivot->suc;
    if (L->head) {
        L->head->pred = NULL;
    }
    pivot->suc = NULL;
    L->numelm--;

    partition(L, pivot, precedence, posteriority, cmpFct);

    if (!is_empty(precedence)) {
        quick_sort(precedence, cmpFct);
    }
    if (!is_empty(posteriority)) {
        quick_sort(posteriority, cmpFct);
    }

    if (!is_empty(precedence)) {
        L->head = precedence->head;
        precedence->tail->suc = pivot;
        pivot->pred = precedence->tail;
    } else {
        L->head = pivot;
        pivot->pred = NULL;
    }

    if (!is_empty(posteriority)) {
        pivot->suc = posteriority->head;
        posteriority->head->pred = pivot;
        L->tail = posteriority->tail;
    } else {
        pivot->suc = NULL;
        L->tail = pivot;
    }

    L->numelm = 1 + get_numelm(precedence) + get_numelm(posteriority);

    free(precedence);
    free(posteriority);
}
