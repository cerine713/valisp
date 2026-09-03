#include<stdio.h>
#include<stdint.h>
#include<stddef.h>
#include"memoire.h"
#include"erreurs.h"
#include"allocateur.h"
#include "types.h"
#include "environnement.h"

#define MAX_ROOTS 10000

sexpr PILE[MAX_ROOTS];
int HAUT = 0;

void init_pile(sexpr env){
    HAUT = 0;
    PILE[HAUT++] = env ;
}

int pile_nouveau_cadre(void){
    return HAUT;
}

void pile_fin_cadre(int i){
    HAUT = i;
}

void pile_ajout(sexpr s){
    if(HAUT >= MAX_ROOTS){
        erreur(MEMOIRE,
               "pile_ajout",
               "PILE GC PLEINE",
               NULL);
    }

    PILE[HAUT++] = s;
}


typedef uint32_t bloc;

void *valisp_malloc(size_t size){
    void *b;
    b = allocateur_malloc(size);
    if( b == NULL){
        valisp_ramasse_miettes_pile();
        b = allocateur_malloc(size);
        if (b == NULL){
            erreur(MEMOIRE,"valisp_malloc_pile","ESPACE INSUFFISANT", NULL);
        }
    }
    pile_ajout((sexpr) b);
    return b;
}



void ramasse_miettes_parcourir_et_marquer(sexpr s){
    if(s == NULL){
        return ;
    }
    if(ramasse_miettes_lire_marque(s)){
        return ;
    }
    ramasse_miettes_poser_marque(s);




    if(string_p(s)){
        ramasse_miettes_poser_marque(get_string(s));
    }


    if(symbol_p(s)){
        ramasse_miettes_poser_marque(get_symbol(s));
    }

    if(prim_p(s) || spec_p(s)){
        ramasse_miettes_poser_marque(get_name(s));
    }


    if(cons_p(s)){
        ramasse_miettes_parcourir_et_marquer(car(s));
        ramasse_miettes_parcourir_et_marquer(cdr(s));
    }
}

void ramasse_miettes_parcourir_et_marquer_pile(void){
    int i;

    for(i = 0; i < HAUT; i++){
        ramasse_miettes_parcourir_et_marquer(PILE[i]);
    }
}

void valisp_ramasse_miettes(sexpr env){

    ramasse_miettes_parcourir_et_marquer(env);
    ramasse_miettes_liberer();
}

void valisp_ramasse_miettes_pile(void){
    fprintf(stderr,"ramasse miettes declenche\n");
    valisp_stat_memoire();
    fprintf(stderr,"\n");
    ramasse_miettes_parcourir_et_marquer_pile();
    ramasse_miettes_liberer();

    fprintf(stderr," - memoire liberee\n");
    valisp_stat_memoire();
    fprintf(stderr,"\n");

}


