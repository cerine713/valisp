#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include"allocateur.h"
#include"types.h"
#include"primitives.h"

#ifndef ENVIRONNEMENT_H
#define ENVIRONNEMENT_H

sexpr environnement_global(void);


void initialiser_memoire(void);

int trouver_variable(sexpr env, sexpr variable, sexpr *resultat) ;

int modifier_variable(sexpr env, sexpr variable, sexpr valeur);

void definir_variable_globale(sexpr variable, sexpr valeur);

void charger_primitives();

sexpr defvar_valisp(sexpr liste, sexpr env);

void valisp_stat_memoire(void);

#endif
