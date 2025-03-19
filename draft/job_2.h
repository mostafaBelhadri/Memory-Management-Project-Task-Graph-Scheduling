#ifndef JOB_2_H
#define JOB_2_H

#include "job_1.h" // Pour job_t

// Création et suppression de tâches
job_t * new_empty_job();
job_t * new_job(char * title);
void free_job(job_t ** ptrJ);

// Affichage des tâches
void view_job(job_t * J);

// Getters et Setters
char * get_job_title(job_t * J);
void set_job_title(job_t * J, char * title);
double get_job_life(job_t * J);
void set_job_life(job_t * J, double life);
int get_job_iDegree(job_t * J);
void set_job_iDegree(job_t * J, int iDegree);
void incr_job_iDegree(job_t * J);
void decr_job_iDegree(job_t * J);
void incr_job_oDegree(job_t *J);
int titleJobCmp_void(void *a, void *b);
void free_job_void(void *J);
void view_job_void(void *J);



// Comparaison de tâches pour le tri
int iDegreeJobCmp(job_t * J1, job_t * J2);
int iDegreeJobCmp_void(void *a, void *b);




#endif // JOB_2_H
