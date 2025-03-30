

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "job_1.h"
#include "job_2.h"
#include "list_1.h"
#include "list_2.h"
#include "rank.h"

list_t * read_graph(char * filename) {
    FILE * fd = fopen(filename, "rt");
    if (!fd) {
        perror("Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    list_t * G = new_list();
    assert(G);
    char job_name[100];  // ✅ Taille fixe pour éviter `BUFSIZ`

    while (fscanf(fd, "%99s", job_name) == 1) {  // ✅ Protection contre les dépassements
        if (strcmp(job_name, "NIL") == 0) continue;

        job_t * J = new_job(job_name);
        find(G, (void **)&J, &titleJobCmp_void, &free_job_void);
        if (G->head && G->head->data == J){
            printf("⚠ %s est déjà dans G (pas besoin de l'insérer)\n", J->title);
        } else {
            printf("✅ Ajout manuel de %s dans G\n", J->title);
            elmlist_t *newElem = malloc(sizeof(elmlist_t));
            newElem->data = J;
            newElem->suc = G->head;
            newElem->pred = NULL;
            if (G->head) G->head->pred = newElem;
            G->head = newElem;
            G->numelm++;
        }
        
        printf("Après find (avant insertion) : J->title=%s, G->head=%p, numelm=%d\n", J->title, G->head, G->numelm);

        if (G->head == NULL) {
            G->head = G->tail = malloc(sizeof(elmlist_t));
            G->head->data = J;
            G->head->suc = G->head->pred = NULL;
            G->numelm = 1;
            printf("⚠ Insertion manuelle de la première tâche : %s\n", J->title);
        }
        
        printf("Après find: J->title=%s, G->head=%p, numelm=%d\n", J->title, G->head, G->numelm);

        printf("Ajout de la tâche : %s\n", J->title);

        fscanf(fd, "%lf", &(J->life));

        job_t * predJ;
        fscanf(fd, "%99s", job_name);
        while (strcmp(job_name, "NIL") != 0) {
            predJ = new_job(job_name);
            find(G, (void **)&predJ, &titleJobCmp_void, &free_job_void);

            cons(predJ->posteriority, J);
            incr_job_oDegree(predJ);

            cons(J->precedence, predJ);
            incr_job_iDegree(J);

            fscanf(fd, "%99s", job_name);
        }

        J->dyn_input_degree = J->input_degree;
        J->rank = UNDEF;
        J->au_plus_tard = UNDEF;
        J->au_plus_tot = UNDEF;
        J->marge_totale = UNDEF;
        J->critique = false;
    }

    fclose(fd);  // ✅ Fermeture correcte du fichier
    view_list(G, &view_job_void);
    printf("Vérification après read_graph() : head=%p, tail=%p, numelm=%d\n", G->head, G->tail, G->numelm);

    return G;
}

