#include <stdio.h>
#include <stdint.h>
#include "types.h"
#include "primitives.h"
#include "environnement.h"
#include "interpreteur.h"
#include "memoire.h"

sexpr eval_list(sexpr liste, sexpr env){
    if (liste == NULL){
        return NULL;
    }
    return cons(eval(car(liste), env), eval_list(cdr(liste),env));
    }



sexpr bind(sexpr variables, sexpr liste, sexpr env){
    sexpr couple;
    if(variables == NULL){
        if (liste) erreur(NOM,  "bind/runtime", "Erreur d'arité : trop d'argument", liste);
        return env;
    }

    if (symbol_p(variables)) {
        return cons (cons( variables, liste), env);
    }

    if(liste == NULL){
        erreur(NOM,  "bind/runtime", "Erreur d'arité : pas assez d'argumennt", variables);
    }


    couple = cons(car(variables), car(liste));
    return cons(couple,bind(cdr(variables),cdr(liste),env));
}

sexpr eval(sexpr val, sexpr env){
    sexpr resultat;
    int err;


    if (val == NULL) return NULL;

    if(symbol_p(val)){
        err = trouver_variable(env, val, &resultat);
        if(err == -1){
            erreur(NOM,  "eval/runtime", "Variable inconnue", val);
        }
        return resultat;

    }
    if(cons_p(val)){
        return apply(car(val), cdr(val), env);
    }
    return val;
}

sexpr apply(sexpr fonction, sexpr parametres, sexpr env){
    sexpr f, body, variables, res, env_m ;
    int haut;
    f = eval(fonction, env);
    haut = pile_nouveau_cadre();
    if(prim_p(f)){
        res =  run_prim(f,eval_list(parametres,env),env);
        goto fin;

    }
    if(spec_p(f)){
        res = run_prim(f,parametres,env);
        goto fin;
    }

    if (cons_p(f) && symbol_p(car(f)) && symbol_match_p(car(f), "lambda")){
        parametres = eval_list(parametres, env);
        variables = car(cdr(f));
        body = cdr(cdr(f));
        env = bind(variables, parametres, env);

        while(body != NULL){
            res = eval(car(body), env);
            body = cdr(body);
        }
        goto fin;

    }

    if (cons_p(f) && symbol_p(car(f)) && symbol_match_p(car(f), "macro")){
        variables = car(cdr(f));
        body = cdr(cdr(f));
        env_m = bind(variables, parametres, env);

        while(body != NULL){
            res = eval(car(body), env_m);
            body = cdr(body);
        }
        res = eval(res, env);
        goto fin;
    }

    erreur(TYPAGE, "apply/runtime", "Pas une fonction", fonction);

 fin :
    pile_fin_cadre(haut);
    pile_ajout(res);

    return res;
}



