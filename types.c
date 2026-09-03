#include<stdio.h>
#include<stdint.h>
#include<string.h>
#include "types.h"
#include"erreurs.h"
#include"memoire.h"



struct cons {
    sexpr car;
    sexpr cdr;
};

struct prim {
    char *nom;
    primitive f;
};

union valisp_data{
    int32_t entier;
    char *chaine;
    struct cons couple;
    struct prim primitiv;
};

struct valisp_object{
    enum valisp_type type;
    union valisp_data data;
};


enum valisp_type get_type(sexpr e) {
    return e ? e->type : symbole ;
}


sexpr new_integer(int32_t i){
    sexpr obj = valisp_malloc(sizeof(struct valisp_object)) ;
    obj->type = entier ;
    obj->data.entier = i;
    return obj;
}

bool integer_p(sexpr val){
    if (val == NULL ) {
        return 0;}
    return val->type == entier;
}

int32_t get_integer(sexpr val){
    if( !integer_p(val)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON ENTIER");
    }
    return val->data.entier ;
}

char *chaine_vers_memoire(const char *c){
    int i ;
    int longueur = strlen(c);
    char *copie = valisp_malloc(sizeof(char)*longueur+1);
    for ( i=0; i<longueur ; i++){
        copie[i] = c[i] ;
    }
    copie[i] = '\0';
    return copie;
}

sexpr new_string(char *c){
    char *copie;
    sexpr obj = valisp_malloc(sizeof(struct valisp_object));
    copie = chaine_vers_memoire(c);
    obj->type = chaine;
    obj->data.chaine = copie ;
    return obj ;
}

bool string_p(sexpr val){
    if (val == NULL){
        return 0;
    }
    return val->type == chaine;
}

char *get_string(sexpr val){
    if(!string_p(val)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON CHAINE");
    }
    return val->data.chaine;
}



sexpr new_symbol(char *c){
    char * copie;
    sexpr obj = valisp_malloc(sizeof(struct valisp_object));
    copie = chaine_vers_memoire(c);
    if (strcmp(copie , "nil") == 0){
        return NULL;
    }
    obj->type = symbole;
    obj->data.chaine = copie;
    return obj ;
}


bool symbol_p(sexpr val){
    if (val == NULL){
        return 1;
    }
    return val->type == symbole;
}

char *get_symbol(sexpr val){
    if(!symbol_p(val)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON SYMBOLE");
    }
    if(val == NULL){
        return "nil";
    }
    return val->data.chaine;
}


bool symbol_match_p(sexpr val, const char *chaine){
    if(val == NULL){
        return strcmp(chaine , "nil")==0 ;
    }
    return strcmp(val->data.chaine, chaine) == 0;
}


sexpr cons(sexpr e1, sexpr e2){
    sexpr obj = valisp_malloc(sizeof(struct valisp_object));
    obj->type = couple;
    obj->data.couple.car = e1;
    obj->data.couple.cdr = e2;
    return obj;
}



bool cons_p(sexpr e){
    if(e == NULL){
        return 0;
    }
    return e->type == couple;
}

sexpr car(sexpr e){
    if (e ==NULL || e->type != couple){
       ERREUR_FATALE("LA FONCTION CAR EST APPELEE SUR UN OBJET NON LISTE");
    }
    return e->data.couple.car;
}

sexpr cdr(sexpr e){
    if (e ==NULL || e->type != couple){
       ERREUR_FATALE("LA FONCTION CDR EST APPELEE SUR UN OBJET NON LISTE");
    }
    return e->data.couple.cdr;
}

void set_car(sexpr e, sexpr nouvelle){
    if(!cons_p(e)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON LISTE");
    }
    e->data.couple.car = nouvelle ;
}

void set_cdr(sexpr e, sexpr nouvelle){
    if(!cons_p(e)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON LISTE");
    }
    e->data.couple.cdr = nouvelle ;
}

void afficher(sexpr val);

void afficher_liste(sexpr e){
    if (!cons_p(e)){
         ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON LISTE");
    }
    afficher(e->data.couple.car);
    if(e->data.couple.cdr ==NULL){
        ;
    } else {
        if(cons_p(e->data.couple.cdr)){
            printf(" ");
            afficher_liste(e->data.couple.cdr);
        }else {
            printf(" . ");
            afficher(e->data.couple.cdr);
        }
    }
}


sexpr new_primitive(char *nom, primitive p){
    sexpr obj = valisp_malloc(sizeof(struct valisp_object));
    char *copie = chaine_vers_memoire(nom);
    obj->type = prim;
    obj->data.primitiv.nom = copie ;
    obj->data.primitiv.f = p;
    return obj;
}

sexpr new_speciale(char *nom, primitive p){
    sexpr obj = valisp_malloc(sizeof(struct valisp_object));
    char *copie = chaine_vers_memoire(nom);
    obj->type = spec;
    obj->data.primitiv.nom = copie ;
    obj->data.primitiv.f = p;
    return obj;
}

bool prim_p(sexpr val){
    if (val == NULL){
        return 0;
    }
    return val->type == prim;
}

bool spec_p(sexpr val){
    if (val == NULL){
        return 0;
    }
    return val->type == spec;
}

char* get_name(sexpr p) {
    if (!prim_p(p) && !spec_p(p)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON PRIMITIVE OU NON SPECIALE");
    }
    return p->data.primitiv.nom;
}

primitive get_prim(sexpr p){
    if (!prim_p(p) && !spec_p(p)){
        ERREUR_FATALE("LA FONCTION EST APPELEE SUR UN OBJET NON PRIMITIVE OU NON SPECIALE");
    }
    return p->data.primitiv.f;
}


sexpr run_prim(sexpr p, sexpr liste, sexpr env) {
    primitive f = get_prim(p);
    return f(liste, env);
}




void afficher(sexpr val){
    if ( val == NULL){
        printf("nil");
        return;
    }
    switch (val->type)
        {
        case entier :
            printf("%d", val->data.entier);
            break;
        case chaine :
            printf("\"%s\"", val->data.chaine);
            break;
        case symbole :
            printf("%s", val->data.chaine);
            break;
        case couple :
            printf("(");
            afficher_liste(val);
            printf(")");
            break;
        case prim :
            printf("#p<%s>", val->data.primitiv.nom);
            break;
        case spec :
            printf("#s<%s>", val->data.primitiv.nom);
            break;
        default :
            printf("<\?\?\?\?>");
            /*erreur(NOM,"afficher","la variables n'est pas definie", val);*/
            break;
        }

}

bool sexpr_equal(sexpr e1, sexpr e2){
    if(e1 == NULL && e2 == NULL){
        return 1;
    }
    if(e1 == NULL || e2 == NULL){
        return 0;
    }
    if(e1->type != e2->type){
        return 0;
    }
    switch (e1->type)
        {
        case entier :
            return get_integer(e1) == get_integer(e2);
        case chaine :
            return strcmp(get_string(e1), get_string(e2)) == 0;
        case symbole :
             return strcmp(get_symbol(e1), get_symbol(e2)) == 0;
        case couple :
            return sexpr_equal(car(e1),car(e2)) && sexpr_equal(cdr(e1),cdr(e2)) ;
        case prim :
            return strcmp(get_name(e1), get_name(e2)) == 0;
        case spec :
             return strcmp(get_name(e1), get_name(e2)) == 0;
        default :
            break;
        }
    return 0;
}


