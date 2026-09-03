#include<stdio.h>
#include<stdint.h>
#include<stddef.h>
#include "allocateur.h"
#include "types.h"
#include "erreurs.h"

#define TAILLE_MEMOIRE_DYNAMIQUE (1<<15)

typedef uint32_t bloc;

bloc MEMOIRE_DYNAMIQUE[TAILLE_MEMOIRE_DYNAMIQUE];


void initialiser_memoire_dynamique(){
    MEMOIRE_DYNAMIQUE[0] = (0<<31) | (0<<16) | (0<<15) | ((1<<15)-1) ;
    MEMOIRE_DYNAMIQUE[ TAILLE_MEMOIRE_DYNAMIQUE -1] = (0<<31) | (0<<16) | (1<<15) | ((1<<15)-1);
}

bloc cons_bloc(int rm, int precedant, int libre, int suivant){
    return (rm<<31) | (precedant<<16) | (libre<<15) | suivant;
}

int bloc_suivant(int indice){
    int masque = (1<<15) -1;
    return MEMOIRE_DYNAMIQUE[indice] & masque;
}

int bloc_precedant(int indice){
    int masque = (1<<15)-1;
    return (MEMOIRE_DYNAMIQUE[indice]>>16)&masque;
}

int usage_bloc(int indice){
    return (MEMOIRE_DYNAMIQUE[indice]>>15)&1;
}

int rm_bloc(int indice){
    return(MEMOIRE_DYNAMIQUE[indice]>>31)&1;
}


int taille_bloc(int indice){
    if (indice == TAILLE_MEMOIRE_DYNAMIQUE -1){
        return 0;
    }
    return bloc_suivant(indice) - indice -1;
}


/*il y'a 4 cases libres :
    indice 17 , taille 16 ;
    indice 36 , taille 60 ;
    indice 112, taille 7;
    indice 128, taille 32638;*/


int rechercher_bloc_libre(int nombre_blocs){
    int indice = 0;
    int suivant = bloc_suivant(indice);

    while(1){
        if(usage_bloc(indice) == 0 && taille_bloc(indice)>= nombre_blocs){
            return indice;
        }
        suivant = bloc_suivant(indice);

        if(suivant <= indice){
            break;
        }
        indice = suivant;
    }
    return -1;
}

int allocateur_balloc(int nombre_blocs){
    int i = rechercher_bloc_libre(nombre_blocs);
    int h = bloc_precedant(i);
    int j = bloc_suivant(i);
    int nouv = i + nombre_blocs +1;
    int t = taille_bloc(i);

    if(i == -1){
        return -1 ;
    }

    if(t == nombre_blocs){
        MEMOIRE_DYNAMIQUE[i]    = cons_bloc(0, h, 1, j);
    }else {

        MEMOIRE_DYNAMIQUE[i]    = cons_bloc(0, h, 1, nouv);
        MEMOIRE_DYNAMIQUE[nouv] = cons_bloc(0, i, 0, j);
        if(j!=-1){
            MEMOIRE_DYNAMIQUE[j]    = cons_bloc(0, nouv, usage_bloc(j), bloc_suivant(j));
        }
    }

    return i;
}

int octets_vers_blocs(size_t size){
    if(size*8 % 32 != 0){
        return size*8/32 +1;
    }
    return size*8/32;
}


void *allocateur_malloc(size_t size){
    bloc *b;
    int nombre_blocs;
    int indice;
    nombre_blocs = octets_vers_blocs(size);
    indice = allocateur_balloc(nombre_blocs);
    if(indice == -1){
        return NULL;
    }
    else {
        b =&MEMOIRE_DYNAMIQUE[indice+1];
        return  b;
    }
}

int pointeur_vers_indice(void *ptr){
    sexpr e = (sexpr) ptr;
    if(e < (sexpr) ( MEMOIRE_DYNAMIQUE ) || e >= (sexpr) (MEMOIRE_DYNAMIQUE + TAILLE_MEMOIRE_DYNAMIQUE)){
        ERREUR_FATALE("Pointeur hors memoire dynamique");
    }
    return (uint32_t*) e - MEMOIRE_DYNAMIQUE - 1;
}

int ramasse_miettes_lire_marque(void *ptr){
    int indice =  pointeur_vers_indice(ptr);
    return rm_bloc(indice);
}

int ramasse_miettes_poser_marque(void *ptr){
     int indice =  pointeur_vers_indice(ptr);
     if(ramasse_miettes_lire_marque(ptr)){
         ERREUR_FATALE("Le bloc est deja marque");
     }
     MEMOIRE_DYNAMIQUE[indice] = cons_bloc(1, bloc_precedant(indice), usage_bloc(indice), bloc_suivant(indice));
     return 0;
}

int bloc_libre(int i){
    if(i == TAILLE_MEMOIRE_DYNAMIQUE -1 ){
        return 0;
    }
    if(rm_bloc(i) == 1){
        return 0;
    }
    return 1;
}

void ramasse_miettes_liberer(void) {
    int i;
    int j;
    int h;
    int k;

    for(i  = 0; i != bloc_suivant(i); i = bloc_suivant(i)) {

        if (bloc_libre(i)) {

            for (j=bloc_suivant(i); bloc_libre(j)  ;j=bloc_suivant(j));
            h = bloc_precedant(i);
            k = bloc_suivant(j);
            MEMOIRE_DYNAMIQUE[i] = cons_bloc(0,h,0,j);
            MEMOIRE_DYNAMIQUE[j] = cons_bloc(0,i,1,k);


            /* h-> i -> ... -> j -> k*/
            /* h-> i -> j-> k*/

            i = j;
        } else {
             h = bloc_precedant(i);
             j = bloc_suivant(i);
             if(usage_bloc(i) != 1){
                 ERREUR_FATALE("probleme Ramasse Miette");
             }
             MEMOIRE_DYNAMIQUE[i] = cons_bloc(0,h,1,j);
            /* h -> i -> j*/

        }
    }
}
