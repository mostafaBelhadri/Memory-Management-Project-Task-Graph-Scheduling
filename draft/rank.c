#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "job_1.h"
#include "job_2.h"
#include "list_1.h"
#include "list_2.h"
#include "rank.h"

// Fonction pour calculer le rang des tâches
void ranking(list_t * G) {
    for (elmlist_t * E = get_head(G); E; E = get_suc(E)) {
        job_t * J = (job_t *)get_data(E);
        if (is_empty(J->precedence)) {
            J->rank = 0;
        } else {
            int max_rank = -1;
            for (elmlist_t * P = get_head(J->precedence); P; P = get_suc(P)) {
                job_t * predJ = (job_t *)get_data(P);
                if (predJ->rank > max_rank) {
                    max_rank = predJ->rank;
                }
            }
            J->rank = max_rank + 1;
        }
    }
}

// Fonction pour supprimer les arcs inutiles
void prune(list_t * G) {
    for (elmlist_t * E = get_head(G); E; E = get_suc(E)) {
        job_t * J = (job_t *)get_data(E);
        for (elmlist_t * P = get_head(J->precedence); P; P = get_suc(P)) {
            job_t * predJ = (job_t *)get_data(P);
            if (predJ->rank == J->rank - 1) {
                take_out(J->precedence, predJ);
            }
        }
    }
}

// Fonction pour calculer les marges
void marges(list_t * G) {
    for (elmlist_t * E = get_head(G); E; E = get_suc(E)) {
        job_t * J = (job_t *)get_data(E);
        if (is_empty(J->posteriority)) {
            J->au_plus_tard = J->au_plus_tot;
        } else {
            double min_late = 1e9;
            for (elmlist_t * P = get_head(J->posteriority); P; P = get_suc(P)) {
                job_t * postJ = (job_t *)get_data(P);
                if (postJ->au_plus_tard - postJ->life < min_late) {
                    min_late = postJ->au_plus_tard - postJ->life;
                }
            }
            J->au_plus_tard = min_late;
        }
        J->marge_totale = J->au_plus_tard - J->au_plus_tot;
    }
}
