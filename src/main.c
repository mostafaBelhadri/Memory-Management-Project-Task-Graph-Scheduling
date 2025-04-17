#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "job_1.h"
#include "list_1.h"
#include "rank.h"

int main(int argc, char ** argv){
    if(argc < 2) exit(-1);

    list_t * G = read_graph(argv[1]);
    ajouter_alpha_omega(G);
    printf("Liste des tâches lue\n");
    view_list(G, &view_job_void);

    printf("Liste des tâches triée par degré d'entrée croissant\n");
    quick_sort(G, &iDegreeJobCmp_void);
    view_list(G, &view_job_void);  

    printf("Liste des tâches triée par rang croissant\n");
    ranking(G);
    view_list(G, &view_job_void);

    printf("Prune edges\n");
    prune(G);
    view_list(G, &view_job_void);

    printf("\nMarges totales des tâches\n");
    marges(G);
    view_list(G, &view_job_void);

    return 0;
}
