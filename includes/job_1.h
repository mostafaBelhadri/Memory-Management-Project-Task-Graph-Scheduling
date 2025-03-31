#ifndef JOB_1_H
#define JOB_1_H

#include <stdbool.h>
#include "list_1.h"

#define UNDEF -2

typedef struct {
    char *title;                
    double life;                
    int input_degree;           
    int output_degree;          
    int rank;                   
    int dyn_input_degree;       
    list_t *precedence;         
    list_t *posteriority;       
    double au_plus_tot;         
    double au_plus_tard;        
    double marge_totale;        
    double marge_libre;         
    bool critique;              
} job_t;

job_t * new_empty_job();
job_t * new_job(char * title);
void free_job(job_t ** ptrJ);

void view_job(job_t * J);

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

int iDegreeJobCmp(job_t * J1, job_t * J2);
int iDegreeJobCmp_void(void *a, void *b);

int get_job_oDegree(job_t * J);
void set_job_oDegree(job_t * J, int oDegree);
void incr_job_oDegree(job_t * J);
void decr_job_oDegree(job_t * J);

int get_job_rank(job_t * J);
void set_rank(job_t * J, int rank);

int titleJobCmp(job_t * J1, job_t * J2);
int iDegreeJobCmp(job_t * J1, job_t * J2);
int oDegreeJobCmp(job_t * J1, job_t * J2);
int rangJobCmp(job_t *J1, job_t * J2);

#endif
