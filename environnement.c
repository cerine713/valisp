#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include"types.h"
#include"primitives.h"
#include"allocateur.h"
#include"environnement.h"
#include"lib_memoire.h"
#include"couleurs.h"


#define CHARGER_UNE_PRIMITIVE(NOM, FONCTION) charger_une_primitive(NOM, #FONCTION, FONCTION);
#define CHARGER_UNE_SPECIALE(NOM, FONCTION) charger_une_speciale(NOM, #FONCTION, FONCTION);

sexpr ENV = NULL;

sexpr environnement_global(void){
    return ENV;
}

void initialiser_memoire(void){
    sexpr bool;
    initialiser_memoire_dynamique();
    bool = new_symbol("t");
    ENV = cons(cons(bool, bool), NULL);

}

int longueur_env(sexpr env){
    sexpr param;
    int len = 0;
    for(param = env; param!=NULL; param =cdr(param)){
        len++;
    }
    return len;
}

void valisp_stat_memoire(void){
    afficher_stat_memoire();
    printf("-> %d variables",longueur_env(ENV));
}

void afficher_env(sexpr env){
    sexpr param;
    for(param = env; param !=NULL; param = cdr(param)){
        printf("%s", couleur_bleu);
        afficher(car(car(param)));
        printf("%s", couleur_defaut);
        printf(" ");
        afficher(cdr(car(param)));
        printf("\n");
    }
}

int trouver_variable(sexpr env, sexpr variable, sexpr *resultat){
    sexpr param, nom, val, liaisons;
    char * var = get_symbol(variable);

    for(param = env; param !=NULL; param = cdr(param)){
        liaisons = car(param);
        nom = car(liaisons);
        val = cdr(liaisons);
        if(symbol_match_p(nom, var)){
            *resultat = val;
            return 0;
        }
    }
    return -1;
}

int modifier_variable(sexpr env, sexpr variable, sexpr valeur){
    sexpr param, nom,liaisons;
    char *var=get_symbol(variable);

    for(param = env; param !=NULL; param = cdr(param)){
        liaisons = car(param);
        nom = car(liaisons);
        if(symbol_match_p(nom, var)){
            set_cdr(liaisons, valeur);
            return 0;
        }
    }

    return -1;
}

void definir_variable_globale(sexpr variable, sexpr valeur){
    sexpr param, nom,liaisons, nouv_liaisons, prec;
    char *var=get_symbol(variable);

    for(param = ENV; param !=NULL; param = cdr(param)){
       liaisons = car(param);
       nom = car(liaisons);
       if(symbol_match_p(nom, var)){
           set_cdr(liaisons, valeur);
           return;
       }
       prec=param;

    }
    nouv_liaisons = cons(cons(variable,valeur), NULL);
    set_cdr(prec, nouv_liaisons);
}

void charger_une_primitive(char *nom_valisp, char *nom_c, primitive p){
    sexpr sym = new_symbol(nom_valisp);
    sexpr prim= new_primitive(nom_c, p);

    definir_variable_globale(sym, prim);
}

void charger_une_speciale(char *nom_valisp, char *nom_c, primitive p){
    sexpr sym = new_symbol(nom_valisp);
    sexpr spec= new_speciale(nom_c, p);

    definir_variable_globale(sym, spec);
}



void charger_primitives(){
    CHARGER_UNE_PRIMITIVE("+", add_valisp);
    CHARGER_UNE_PRIMITIVE("-", sub_valisp);
    CHARGER_UNE_PRIMITIVE("*", mul_valisp);
    CHARGER_UNE_PRIMITIVE("/", div_valisp);
    CHARGER_UNE_PRIMITIVE("%", mod_valisp);
    CHARGER_UNE_PRIMITIVE("<", less_valisp);
    CHARGER_UNE_PRIMITIVE("car", car_valisp);
    CHARGER_UNE_PRIMITIVE("cdr", cdr_valisp);
    CHARGER_UNE_PRIMITIVE("cons", cons_valisp);
    CHARGER_UNE_PRIMITIVE("=", equal_valisp);
    CHARGER_UNE_PRIMITIVE("typeof", type_of_valisp);
    CHARGER_UNE_PRIMITIVE("eval", eval_valisp);
    CHARGER_UNE_PRIMITIVE("apply", apply_valisp);
    CHARGER_UNE_PRIMITIVE("print", print_valisp);
    CHARGER_UNE_SPECIALE("if", if_valisp);
    CHARGER_UNE_SPECIALE("quote", quote_valisp);
    CHARGER_UNE_SPECIALE("defvar", defvar_valisp);
    CHARGER_UNE_SPECIALE("setq", setq_valisp);
    CHARGER_UNE_SPECIALE("lambda", lambda_valisp);
    CHARGER_UNE_SPECIALE("macro", macro_valisp);

}

