#ifndef INTERPRETEUR_H
#define INTERPRETEUR_H

#include <stdio.h>
#include "types.h"


sexpr eval(sexpr val, sexpr env);

sexpr apply(sexpr fonction, sexpr liste, sexpr env);

#endif
