#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "../includes/job_1.h"
#include "../includes/list_1.h"
#include "../includes/rank.h"

int main(int argc, char ** argv){
    if(argc < 2) exit(-1);

    // Lire le graphe depuis le fichier
    list_t * G = read_graph(argv[1]);

    // Ajouter alpha et omega
    ajouter_alpha_omega(G);

    printf("Liste des tâches lue (triée par titre croissant)\n");
    view_list(G, &view_job_void);

    // Calcul des rangs
    printf("\nAppel de ranking()\n");
    ranking(G);

    printf("\nListe des tâches triée par rang croissant\n");
    quick_sort(G, &titleJobCmp_void);
    view_list(G, &view_job_void);

    // Suppression des arcs non nécessaires
    printf("\nPrune edges\n");
    prune(G);
    view_list(G, &view_job_void);

    // Calcul des marges
    printf("\nMarges totales des tâches\n");
    marges(G);
    view_list(G, &view_job_void);

    return 0;
}
