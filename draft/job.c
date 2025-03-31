#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "job_1.h"
#include "list_1.h"

job_t * new_empty_job() {
    job_t * J = calloc(1, sizeof(job_t));
    assert(J);

    J->precedence = new_list();
    J->posteriority = new_list();
    if (!J->precedence || !J->posteriority) {
        perror("Erreur d'allocation mémoire pour les listes");
        exit(EXIT_FAILURE);
    }

    J->rank = UNDEF;
    J->au_plus_tard = UNDEF;
    J->au_plus_tot = UNDEF;
    J->marge_totale = UNDEF;
    J->critique = false;
    return J;
}

job_t * new_job(char * title) {
    job_t * J = new_empty_job();
    J->title = strdup(title);
    J->title = strdup(title);
printf("Titre stocké dans new_job : %s\n", J->title);

    return J;
}

int titleJobCmp(job_t *J1, job_t *J2) {
    return strcmp(J1->title, J2->title);
    
}

void free_job(job_t ** ptrJ) {
    assert(ptrJ && *ptrJ);

    del_list(&(*ptrJ)->precedence, NULL);
    del_list(&(*ptrJ)->posteriority, NULL);

    if ((*ptrJ)->title) free((*ptrJ)->title);
    free(*ptrJ);
    *ptrJ = NULL;
}

void view_job(job_t * J) {
    printf("JOB %s\n\tpreceeded by [", J->title ? J->title : "UNKNOWN");
    for (elmlist_t * E = get_head(J->precedence); E; E = get_suc(E)) {
        printf(" %s", get_job_title(get_data(E)));
    }
    printf(" ]\n");

    printf("\tfollowed by [");
    for (elmlist_t * E = get_head(J->posteriority); E; E = get_suc(E)) {
        printf(" %s", get_job_title(get_data(E)));
    }
    printf(" ]\n");

    printf("\tiDeg=%d\toDeg=%d\tlife=%2.2lf", J->input_degree, J->output_degree, J->life);
    printf("\trank=");
    if (J->rank == UNDEF) printf("U"); else printf("%d", J->rank);
    printf("\tearly=");
    if (J->au_plus_tot == UNDEF) printf("U"); else printf("%2.2lf", J->au_plus_tot);
    printf("\tlate=");
    if (J->au_plus_tard == UNDEF) printf("U"); else printf("%2.2lf", J->au_plus_tard);
    printf("\ttotale= ");
    if (J->marge_totale == UNDEF) printf("U"); else printf("%2.2lf", J->marge_totale);
    printf("\tcritical= ");
    if (J->critique) printf("Y\n"); else printf("N\n");
}

int iDegreeJobCmp(job_t * J1, job_t * J2) {
    return J1->input_degree - J2->input_degree;
}

int iDegreeJobCmp_void(void *a, void *b) {
    
    return iDegreeJobCmp((job_t *)a, (job_t *)b);
}

int titleJobCmp_void(void *a, void *b) {
    printf("Comparaison dans find : %s vs %s\n", ((job_t *)a)->title, ((job_t *)b)->title);

    return titleJobCmp((job_t *)a, (job_t *)b);
}

void free_job_void(void *J) {
    if (J == NULL) return;

    job_t *job = (job_t *)J;

    if (job->title) {
        printf("Libération de la tâche dans free_job_void : %s\n", job->title);
    } else {
        printf("Tentative de libération d'une tâche sans titre !\n");
    }

    if (job->precedence == NULL && job->posteriority == NULL) {
        free(job->title);
        free(job);
    } else {
        printf("Tâche encore référencée, non libérée !\n");
    }
    printf("Tentative de libération de %s - Référencée dans G ? %s\n",
        ((job_t *)J)->title,
        (((job_t *)J)->precedence || ((job_t *)J)->posteriority) ? "OUI" : "NON");
 
}

void view_job_void(void *J) {
    view_job((job_t *)J);
}

char * get_job_title(job_t * J) {
    return J->title;
}

void incr_job_oDegree(job_t * J) {
    J->output_degree++;
}

void incr_job_iDegree(job_t * J) {
    J->input_degree++;
}