#ifndef LIST_2_H
#define LIST_2_H

#include "list_1.h"

// Renvoie le nombre d'éléments de la liste
int get_numelm(list_t *L);

// Supprime un élément contenant `data` de la liste `L`
void take_out(list_t *L, void *data);

// Ajoute un élément contenant `data` en tête de liste
void cons(list_t *L, void *data);

// Ajoute un élément contenant `data` en queue de liste
void queue(list_t *L, void *data);

// Insère un élément dans la liste en respectant un ordre
void ordered_insert(list_t *L, void *data, int (*cmp_ptrf)(void *, void *));

// Trie la liste avec quicksort
void quick_sort(list_t *L, int (*cmpFct)(void *, void *));

// Affiche les éléments de la liste
void view_list(list_t *L, void (*ptrf)(void *));

// Recherche un élément dans la liste et le retourne
void find(list_t *L, void **ptrKey, int (*cmpFct)(void *, void *), void (*delFct)(void *));

// Renvoie l'élément suivant dans une liste chaînée
elmlist_t * get_suc(elmlist_t *E);

// Renvoie la donnée stockée dans un élément de liste
void * get_data(elmlist_t *E);

list_t * read_graph(char *filename);  // Ajoute cette ligne

void set_suc(elmlist_t * E, elmlist_t * next);



#endif // LIST_2_H
