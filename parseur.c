#include <stdio.h>
#include <stdlib.h>
#include "parseur.h"
#include "types.h"
#include "memoire.h"
#include "erreurs.h"

int est_espace(char c){
    return (c == ' ' || c == '\n' || c == '\t' || c == '\f');
}

int est_chiffre(char c){
    return ( c >= '0' && c <= '9');
}

int est_symbole(char c){
    switch (c) {
    case '(':
    case ')':
    case '\'':
    case '\0':
    case ';':
        return 0;
    default:
        return !est_espace(c);

    }
    /*return (!est_espace(c) && c != '(' && c != ')' && c != '\'' && c != '\0') ;*/
}

int fin_mot(char c) {
    return (est_espace(c) || c == ')' || c == ';' || c == '\0');
}

#define TAILLE_CHAINE_MAX 1024

char *sous_chaine(char *texte, int deb, int fin){
    int i, j;
    static char res[TAILLE_CHAINE_MAX];
    i = deb ;
    j = 0 ;

    while( i<fin && texte[i] != '\0'){
        if(texte[i] == '\\' && i+1 < fin ){
            i++;
            switch(texte[i]){
            case 'n' :
                res[j] = '\n';
                j++;
                break;
            case 't' :
                res[j] = '\t';
                j++;
                break;
            case 'f' :
                res[j] = '\f';
                j++;
                break;
            case '"' :
                res[j] = '"';
                j++;
                break;
            case '\'':
                res[j] = '\'';
                j++;
                break;
            case '\\' :
                res[j] = '\\';
                j++;
                break;
            default :
                res[j] = texte[i];
                j++;
                break;
            }
        }
        else {
            res[j] = texte[i];
            j++;
        }
        i++;
    }
    res[j] = '\0';
    return res ;
}


int nettoyer_espaces(char *texte, int i) {
    int j;
    j=i;
    while( texte[j] != '\0') {
        if (est_espace(texte[j])){
            j++;
        }else{
            if(texte[j] == ';'){
                while(texte[j] != '\n' && texte[j] != '\0'){
                    j++;
                }
            }else{
                break;
            }
        }
    }
    return j;
}


int parse_chaine(char *texte, int i, sexpr *res){
    char *s ;
    int deb;
    i++;
    deb = i;
    while(texte[i] != '\0' && texte[i] != '"'){
        i++;
    }
    if(texte[i] != '"'){
        return ERREUR_PARSEUR_CHAINE;
    }
    s = sous_chaine(texte ,deb, i);
    *res = new_string(s);
    return i+1;
}

int parse_entier(char *texte, int i, sexpr * res){
    int n, signe;
    signe = 1;
    n = 0;
    if(texte[i] == '-'){
        signe = -1;
        i++;
    }
    if(!est_chiffre(texte[i])){
           return ERREUR_PARSEUR_ENTIER;
        }
    while(est_chiffre(texte[i])){
        n = n*10 + (texte[i] - '0');
        i++;
    }
    n = signe*n;
    *res = new_integer(n);
    return i+1;
}

int parse_symbole(char *texte, int i, sexpr * res){
    char *s;
    int deb = i;
    while(est_symbole(texte[i])){
        i++;
    }
    if (deb == i){
        return ERREUR_PARSEUR_IMPLEMENTATION;
    }
    s = sous_chaine(texte, deb, i);
    *res= new_symbol(s);
    return i+1;
}

int parse_liste(char *texte, int i, sexpr *res){
    sexpr temp;
    int k1, k2;
    i = nettoyer_espaces(texte, i);
    if(texte[i] == '\0'){
        return ERREUR_PARSEUR_INCOMPLET;
    }
    if(texte[i] == ')'){
        *res = NULL;
        return i+1;
    }
    k1 = parseur(texte, i , &temp);
    if(k1<0) return k1;
    k2 = parse_liste(texte, k1, res);
    if(k2<0) return k2;

    *res = cons(temp, *res);
    return k2;
}

int parseur(char* texte, int i, sexpr* res) {
    int k;
    sexpr temp;
    i = nettoyer_espaces(texte, i);
    if (texte[i] == '\0'){
        return ERREUR_PARSEUR_VIDE;
    }

    if (texte[i] == ')'){
        return ERREUR_PARSEUR_PARENTHESE;
    }

    if (texte[i] == '('){
        return parse_liste(texte, i + 1, res);
    }

    if(texte[i] == '"'){
        return parse_chaine(texte, i, res);
    }

    if(est_chiffre(texte[i]) || (texte[i] == '-' && est_chiffre(texte[i+1]))){
        return parse_entier(texte, i, res);
    }

    if(texte[i] == '\''){
        k = parseur(texte, i+1, &temp);
        if(k<0){
            return k;
        }
        *res = cons(new_symbol("quote"), cons(temp, NULL));
        return k;
    }
    return parse_symbole(texte, i, res);
}
