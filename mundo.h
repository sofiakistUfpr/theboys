#ifndef MUNDO_H
#define MUNDO_H

#include "entidades.h"
#include "evento.h"

int aleatorio(int min, int max);

Mundo* inicializa_mundo(void);

void destroi_mundo(Mundo *mundo);

void inicializa_herois(Mundo *mundo);

void inicializa_bases(Mundo *mundo);

void inicializa_missoes(Mundo *mundo);



#endif