#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include"types.h"
#include"primitives.h"
#include"memoire.h"
#include"erreurs.h"
#include"environnement.h"
#include "interpreteur.h"


void test_nb_parametres(sexpr liste, char *fonction, int taille){
    sexpr param;
    int t = 0;
    for( param = liste ; param != NULL ; param = cdr(param)){
        t++;
    }
    if( t != taille ){
        erreur(ARITE, fonction, "NOMBRE DE PARAMETRES", liste);
    }
}

sexpr add_valisp(sexpr liste, sexpr env){

    int32_t x ;
    int32_t y ;
    int32_t somme ;
    sexpr a ;
    sexpr b ;
    test_nb_parametres( liste, "+" , 2);

    a = car(liste);
    b = car(cdr(liste));

    if(!integer_p(a)){
        erreur(TYPAGE,"+", "NECESSITE UN ENTIER", a);
    }
    if(!integer_p(b)){
        erreur(TYPAGE,"+", "NECESSITE UN ENTIER", b);
    }
    x = get_integer(a);
    y = get_integer(b);
    somme = x+y;
    return new_integer(somme);
}

sexpr mul_valisp(sexpr liste, sexpr env){

    int32_t x ;
    int32_t y ;
    int32_t mul ;
    sexpr a ;
    sexpr b ;
    test_nb_parametres( liste, "*" , 2);

    a = car(liste);
    b = car(cdr(liste));

    if(!integer_p(a)){
        erreur(TYPAGE,"*", "NECESSITE UN ENTIER", a);
    }
    if(!integer_p(b)){
        erreur(TYPAGE,"*", "NECESSITE UN ENTIER", b);
    }
    x = get_integer(a);
    y = get_integer(b);
    mul = x*y;
    return new_integer(mul);
}

sexpr sub_valisp(sexpr liste, sexpr env) {
    sexpr a;
    sexpr b;
    int32_t x;
    int32_t y;
    int32_t sub;

    if(liste == NULL){
        erreur(TYPAGE,"-", "NOMBRE DE PARAMETRES", liste);
    }
    a = car(liste);
    if(!integer_p(a)){
         erreur(TYPAGE,"-", "NECESSITE UN ENTIER", a);
    }
    if(cdr(liste) == NULL){
        x = get_integer(a);
        sub = -x;
        return new_integer(sub);
    }
    test_nb_parametres( liste, "-" , 2);

    b = car(cdr(liste));

    if(!integer_p(b)){
        erreur(TYPAGE,"-", "NECESSITE UN ENTIER", b);
    }

    x = get_integer(a);
    y = get_integer(b);

    sub = x-y;
    return new_integer(sub);
}


sexpr div_valisp(sexpr liste, sexpr env){
    int32_t x ;
    int32_t y ;
    int32_t div ;
    sexpr a ;
    sexpr b ;
    test_nb_parametres( liste, "/" , 2);

    a = car(liste);
    b = car(cdr(liste));

    if(!integer_p(a)){
        erreur(TYPAGE,"/", "NECESSITE UN ENTIER", a);
    }
    if(!integer_p(b)){
        erreur(TYPAGE,"/", "NECESSITE UN ENTIER", b);
    }
    x = get_integer(a);
    y = get_integer(b);
    if(y == 0){
        erreur(DIVISION_PAR_ZERO,"/", "MODULO PAR ZERO", liste);
    }

    div = x/y;
    return new_integer(div);
}

sexpr mod_valisp(sexpr liste, sexpr env){
    int32_t x ;
    int32_t y ;
    int32_t mod ;
    sexpr a ;
    sexpr b ;
    test_nb_parametres( liste, "%" , 2);

    a = car(liste);
    b = car(cdr(liste));

    if(!integer_p(a)){
        erreur(TYPAGE,"%", "NECESSITE UN ENTIER", a);
    }
    if(!integer_p(b)){
        erreur(TYPAGE,"%", "NECESSITE UN ENTIER", b);
    }
    x = get_integer(a);
    y = get_integer(b);
    if(y == 0){
        erreur(DIVISION_PAR_ZERO,"%", "MODULO PAR ZERO", liste);
    }

    mod = x%y;
    return new_integer(mod);
}

sexpr less_valisp(sexpr liste, sexpr env){

    int32_t x;
    int32_t y ;
    sexpr a;
    sexpr b;

    test_nb_parametres(liste, "<", 2);

    a = car(liste);
    b = car(cdr(liste));

    if(!integer_p(a)){
        erreur(TYPAGE,"<", "NECESSITE UN ENTIER", a);
    }
    if(!integer_p(b)){
        erreur(TYPAGE,"<", "NECESSITE UN ENTIER", b);
    }

    x = get_integer(a);
    y = get_integer(b);

    if(x < y){
        return new_symbol("t");
    }else{
        return NULL;
    }
}

sexpr car_valisp(sexpr liste, sexpr env){
    sexpr l ;
    test_nb_parametres(liste, "car", 1);
    l = car(liste);
    if(l == NULL){
        return NULL;
    }

    return car(l);
}


sexpr cdr_valisp(sexpr liste, sexpr env){
    sexpr l ;
    test_nb_parametres(liste, "cdr", 1);
    l = car(liste);
    if(l == NULL){
        return NULL;
    }
    return cdr(l);
}

sexpr cons_valisp(sexpr liste, sexpr env){
    sexpr a;
    sexpr b;
    test_nb_parametres(liste, "cons", 2);

    a = car(liste);
    b = car(cdr(liste));

    return cons(a,b);
}



sexpr equal_valisp(sexpr liste, sexpr env){
    sexpr a;
    sexpr b;

    test_nb_parametres(liste, "=", 2);

    a = car(liste);
    b = car(cdr(liste));

    if(sexpr_equal(a , b)){
        return new_symbol("t");
    }
    else{
        return NULL;
    }

}

sexpr print_valisp(sexpr liste, sexpr env){
    sexpr dernier = NULL;
    if(liste == NULL){
        erreur(ARITE, "print", "LA LISTE EST VIDE", liste);
    }
    while(liste != NULL){
        dernier = car(liste);
        if(string_p(dernier)){
            printf("%s", get_string(dernier));
        }else {
            afficher(dernier);
        }
        liste = cdr(liste);
    }
    return dernier;
}

sexpr type_of_valisp(sexpr liste, sexpr env){
    sexpr val;
    test_nb_parametres(liste, "typeof", 1);
    val = car(liste);
    switch (get_type(val))
        {
        case entier :
            return new_symbol("int");
        case chaine :
            return new_symbol("string");
        case symbole :
            return new_symbol("symbol");
        case couple :
            return new_symbol("cons");
        case prim :
            return new_symbol("prim");
        case spec :
            return new_symbol("spec");
        }
    ERREUR_FATALE("type-of-valisp impossible");
    return NULL;
}

sexpr defvar_valisp(sexpr liste, sexpr env) {
    sexpr nom, exp, res;
    test_nb_parametres(liste,"defvar",2);
    nom = car(liste); /* (defvar nom exp) */
    exp = car(cdr(liste));
    if (!symbol_p(nom)) {
        erreur(TYPAGE,"defvar",
               "Le 1er paramètre doit être un symbole",
               nom);
    }
    res = eval(exp, env); /* Il faut évaluer à la main le */
    /* second paramètre exp */
    definir_variable_globale(nom,res);
    return res;
}

sexpr setq_valisp(sexpr liste, sexpr env){
    sexpr nom, exp, res;
    sexpr res_var;
    sexpr *resultat = &res_var;
    test_nb_parametres(liste,"setq",2);
    nom = car(liste); /* (defvar nom exp) */
    exp = car(cdr(liste));
    if (!symbol_p(nom)) {
        erreur(TYPAGE,"setq",
               "Le 1er paramètre doit être un symbole",
               nom);
    }

    res = eval(exp, env);
    if(trouver_variable(env, nom, resultat)!=0){
        erreur(NOM,  "setq", "Variable inconnue", nom);
    }

    modifier_variable(env, nom, res);

    return res;
}


sexpr quote_valisp(sexpr liste, sexpr env){
    test_nb_parametres(liste,"quote",1);
    return car(liste);
}

sexpr lambda_valisp(sexpr liste, sexpr env){
    return cons(new_symbol("lambda"), liste);
}

sexpr macro_valisp(sexpr liste, sexpr env){
    return cons(new_symbol("macro"), liste);
}

sexpr if_valisp(sexpr liste, sexpr env){
    sexpr condition, alors, sinon ;
    test_nb_parametres(liste,"if",3);
    condition = car(liste);
    alors = car(cdr(liste));
    sinon = car(cdr(cdr(liste)));
    if(eval(condition,env)){
        return eval(alors, env);
    }
    else {
        return eval(sinon, env) ;
    }
}

sexpr eval_valisp(sexpr liste, sexpr env){
    test_nb_parametres(liste,"eval",1);
    return eval(car(liste), env);
}

sexpr apply_valisp(sexpr liste, sexpr env){
    test_nb_parametres(liste,"apply",2);
    return apply(car(liste),car(cdr(liste)), env);
}

