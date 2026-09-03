#ifndef MEMOIRE_H
#define MEMOIRE_H

#include <stddef.h>
#include "types.h"

void init_pile(sexpr env);

int pile_nouveau_cadre(void);

void pile_fin_cadre(int i);

void pile_ajout(sexpr s);

void *valisp_malloc(size_t size);

void valisp_ramasse_miettes(sexpr env);

void valisp_ramasse_miettes_pile(void);



#endif
