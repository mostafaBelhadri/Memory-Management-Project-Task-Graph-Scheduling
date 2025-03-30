#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "list_1.h"
#include "list_2.h"
#include "job_1.h"  // Pour job_t
#include "job_2.h"  // Pour get_job_title()




/** @update
    Correctif à apporter à la procédure QuickSort
    
    La procédure Partition effectue la répartition des éléments
    de la liste L dans les listes Precedence et Posteriority
*/
void partition(list_t *L, elmlist_t *pivot, list_t *precedence, list_t *posteriority, int (*cmpFct)(void *, void *)) {
  elmlist_t *E = L->head;

  while (E) {
      elmlist_t *next = E->suc;  // Sauvegarde de l'élément suivant
      
      // Suppression de l'élément de la liste originale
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

      printf("Partition : %s -> ", (char *)E->data);

      // Ajout dans la bonne sous-liste
      if (cmpFct(E->data, pivot->data) < 0) {
          // Ajout en tête de `precedence`
          printf("precedence\n");

          E->suc = precedence->head;
          E->pred = NULL;
          if (precedence->head) {
              precedence->head->pred = E;
          } else {

              precedence->tail = E;
              printf("posteriority\n");

          }
          precedence->head = E;
          precedence->numelm++; 
      } else {
          // Ajout en tête de `posteriority`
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

      E = next;  // Passe à l'élément suivant
  }
}




void quick_sort(list_t *L, int (*cmpFct)(void *, void *)) {
    if (!L || L->numelm <= 1) return;

    elmlist_t *pivot = get_head(L);
    list_t *precedence = new_list();
    list_t *posteriority = new_list();

    // Retirer le pivot de la liste
    L->head = pivot->suc;
    if (L->head)
        L->head->pred = NULL;
    pivot->suc = NULL;
    L->numelm--;

    printf("Pivot choisi : %s\n", get_job_title((job_t *)pivot->data));
    partition(L, pivot, precedence, posteriority, cmpFct);

    // Nettoyer l'ancienne liste (ne rien faire, on va la reconstruire)
    if (!is_empty(precedence)) {
        quick_sort(precedence, cmpFct);
    }
    if (!is_empty(posteriority)) {
        quick_sort(posteriority, cmpFct);
    }

    // Reconstituer L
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

    // Libération mémoire des listes temporaires
    free(precedence);
    free(posteriority);
}

