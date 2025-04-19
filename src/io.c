#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../includes/job_1.h"
#include "../includes/list_1.h"

list_t *read_graph(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Erreur à l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    list_t *G = new_list();
    char title[256];
    double life;

    while (fscanf(fp, "%s %lf", title, &life) == 2) {
        job_t *job = new_job(title);
        job->life = life;
        ordered_insert(G, job, titleJobCmp_void);

        char predecessor_title[256];
        while (fscanf(fp, "%s", predecessor_title) == 1) {
            if (strcmp(predecessor_title, "NIL") == 0) break;

            job_t *pred = new_job(predecessor_title);
            find(G, (void **) &pred, titleJobCmp_void, free_job_void);

            cons(job->precedence, pred);
            cons(pred->posteriority, job);
            incr_job_iDegree(job);
            incr_job_oDegree(pred);
        }
    }

    fclose(fp);
    return G;
}
