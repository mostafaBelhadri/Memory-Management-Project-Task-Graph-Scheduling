#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../includes/job_1.h"
#include "../includes/list_1.h"
#include "../includes/rank.h"

void ranking(list_t *G) {
    assert(G);

    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        J->dyn_input_degree = J->input_degree;
    }

    list_t *candidats = new_list();
    int rang = 0;

    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        if (J->dyn_input_degree == 0) {
            queue(candidats, J);
        }
    }

    while (!is_empty(candidats)) {
        int n = get_numelm(candidats);
        for (int i = 0; i < n; i++) {
            job_t *J = get_data(get_head(candidats));
            take_out(candidats, J);
            J->rank = rang;

            for (elmlist_t *succElm = get_head(J->posteriority); succElm; succElm = get_suc(succElm)) {
                job_t *succ = get_data(succElm);
                succ->dyn_input_degree--;
                if (succ->dyn_input_degree == 0) {
                    queue(candidats, succ);
                }
            }
        }
        rang++;
    }

    free(candidats);
}

void prune(list_t *G) {
    assert(G);
    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        elmlist_t *next;
        for (elmlist_t *P = get_head(J->posteriority); P; P = next) {
            next = get_suc(P);
            job_t *succ = get_data(P);
            if (J->rank + 1 != succ->rank) {
                take_out(J->posteriority, succ);
                take_out(succ->precedence, J);
                J->output_degree--;
                succ->input_degree--;
            }
        }
    }
}

void marges(list_t *G) {
    assert(G);

    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        J->au_plus_tot = (J->rank == 0) ? 0 : -1;
    }

    for (int r = 0;; r++) {
        bool updated = false;
        for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
            job_t *J = get_data(E);
            if (J->rank == r) {
                for (elmlist_t *S = get_head(J->posteriority); S; S = get_suc(S)) {
                    job_t *succ = get_data(S);
                    double tmp = J->au_plus_tot + J->life;
                    if (succ->au_plus_tot < tmp) {
                        succ->au_plus_tot = tmp;
                        updated = true;
                    }
                }
            }
        }
        if (!updated) break;
    }

    double duree = 0;
    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        double fin = J->au_plus_tot + J->life;
        if (fin > duree) duree = fin;
    }

    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        J->au_plus_tard = (get_numelm(J->posteriority) == 0) ? duree : -1;
    }

    for (int r = 1000; r >= 0; r--) {
        for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
            job_t *J = get_data(E);
            if (J->rank == r) {
                for (elmlist_t *S = get_head(J->posteriority); S; S = get_suc(S)) {
                    job_t *succ = get_data(S);
                    double tmp = succ->au_plus_tard - J->life;
                    if (J->au_plus_tard < 0 || tmp < J->au_plus_tard) {
                        J->au_plus_tard = tmp;
                    }
                }
            }
        }
    }

    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        J->marge_totale = J->au_plus_tard - J->au_plus_tot;
        J->critique = (J->marge_totale == 0);
    }
}

void ajouter_alpha_omega(list_t *G) {
    job_t *alpha = new_job("alpha");
    job_t *omega = new_job("omega");

    ordered_insert(G, alpha, titleJobCmp_void);
    ordered_insert(G, omega, titleJobCmp_void);

    for (elmlist_t *E = get_head(G); E; E = get_suc(E)) {
        job_t *J = get_data(E);
        if (J != alpha && J != omega) {
            if (get_numelm(J->precedence) == 0) {
                cons(J->precedence, alpha);
                cons(alpha->posteriority, J);
                incr_job_iDegree(J);
                incr_job_oDegree(alpha);
            }

            if (get_numelm(J->posteriority) == 0) {
                cons(J->posteriority, omega);
                cons(omega->precedence, J);
                incr_job_oDegree(J);
                incr_job_iDegree(omega);
            }
        }
    }
}
