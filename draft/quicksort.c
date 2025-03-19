#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "list_1.h"
#include "list_2.h"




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
      }

      E = next;  // Passe à l'élément suivant
  }
}




void quick_sort(list_t * L, int (*cmpFct)()){

  assert(L && cmpFct);
  if(L->numelm > 1){
    elmlist_t * pivot = get_head(L);
printf("Pivot obtenu : %p\n", pivot);
if (pivot != NULL) {
    printf("Pivot choisi : %s\n", (char *)pivot->data);
} else {
    printf("⚠ Erreur : `get_head(L)` a retourné NULL !\n");
}


    L->head = get_suc(pivot);
    pivot->pred = NULL;
    pivot->suc = NULL;
    list_t * precedence = new_list();
    list_t * posteriority = new_list();
    printf("Pivot choisi : %s\n", (char *)pivot->data);

    if (pivot->data == NULL) {
      printf("⚠ Erreur : `pivot->data` est NULL avant partition() !\n");
  } else {
      printf("✅ `pivot->data` avant partition : %s\n", (char *)pivot->data);
  }
  
    partition(L,pivot,precedence,posteriority,cmpFct);
    /** @alert
	Dans la précédente version il faut mettre en commentaire les lignes suivantes
     */
    // elmlist_t * S;
    // for(elmlist_t * E = L->head; E; E = S){
    //   S = E->suc;
    //   free(E);
    // }
    
    if(is_empty(precedence)){
      L->head = pivot;
      L->tail = pivot;
      L->numelm = 1;
    }else{
      printf("Avant quick_sort : head=%p, numelm=%d\n", L->head, L->numelm);

      quick_sort(precedence,cmpFct);
      printf("Après quick_sort (precedence) : head=%p, numelm=%d\n", precedence->head, precedence->numelm);

      L->head = precedence->head;
      L->tail = precedence->tail;
      L->numelm = precedence->numelm;
      pivot->pred= L->tail;
      L->tail->suc = pivot;
      L->tail = pivot;
      L->numelm += 1;
    }
    if(!is_empty(posteriority)){
      quick_sort(posteriority,cmpFct);
      printf("Après quick_sort (posteriority) : head=%p, numelm=%d\n", posteriority->head, posteriority->numelm);

      posteriority->head->pred = pivot;
      set_suc(pivot, posteriority->head);
      L->tail = posteriority->tail;
      L->numelm += posteriority->numelm;
    }
    del_list(&precedence, NULL);
    del_list(&posteriority, NULL);
    printf("Après quick_sort : head=%p, tail=%p, numelm=%d\n", L->head, L->tail, L->numelm);

    printf("Après tri precedence : head=%p, numelm=%d\n", precedence->head, precedence->numelm);
printf("Après tri posteriority : head=%p, numelm=%d\n", posteriority->head, posteriority->numelm);

  }
}
