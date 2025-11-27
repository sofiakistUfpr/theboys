#ifndef EVENTO_H
#define EVENTO_H

#include "entidades.h"
#include "fprio.h"
#include "mundo.h"

typedef enum
{
    CHEGA,
    ESPERA,
    DESISTE,
    AVISA,
    ENTRA,
    SAI,
    VIAJA,
    MORRE,
    MISSAO,
    FIM
} TipoEvento;

typedef struct Evento
{
    int tempo;
    TipoEvento tipo;
    int heroi;
    int base;
    int missao;
} Evento;

void eventos_iniciais(Mundo *mundo);

void evento_chega(Mundo *mundo, Evento *evento);
void evento_espera(Mundo *mundo, Evento *evento);
void evento_desiste(Mundo *mundo, Evento *evento);
void evento_avisa(Mundo *mundo, Evento *evento);
void evento_entra(Mundo *mundo, Evento *evento);
void evento_sai(Mundo *mundo, Evento *evento);
void evento_viaja(Mundo *mundo, Evento *evento);
void evento_morre(Mundo *mundo, Evento *evento);
void evento_missao(Mundo *mundo, Evento *evento);
void evento_fim(Mundo *mundo, Evento *evento);

#endif