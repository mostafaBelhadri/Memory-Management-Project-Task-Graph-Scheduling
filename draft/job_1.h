#ifndef JOB_1_H
#define JOB_1_H

#include <stdbool.h>
#include "list_1.h"  // Pour list_t

#define UNDEF -2

typedef struct {
    char *title;                // Nom de la tâche
    double life;                // Durée de la tâche
    int input_degree;           // Nombre de tâches précédentes
    int output_degree;          // Nombre de tâches suivantes
    int rank;                   // Rang de la tâche
    int dyn_input_degree;       // Degré dynamique (utile pour le tri)
    list_t *precedence;         // Liste des tâches précédentes
    list_t *posteriority;       // Liste des tâches suivantes
    double au_plus_tot;         // Date au plus tôt
    double au_plus_tard;        // Date au plus tard
    double marge_totale;        // Marge totale
    double marge_libre;         // Marge libre
    bool critique;              // Est-ce une tâche critique ?
} job_t;

#endif // JOB_1_H
