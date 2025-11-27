#ifndef ENTIDADES_H
#define ENTIDADES_H

#include "conjunto.h"
#include "fila.h"
#include "fprio.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int x;  
    int y;  
} Localizacao;


typedef struct {
    int id_heroi;                
    struct cjto_t *habilidades;  
    int paciencia;         
    int velocidade;         
    int experiencia;       
    int base_atual;
    bool vivo;               
} Heroi;


typedef struct {
    int id_base;               
    int lotacao;           
    struct cjto_t *presentes;    
    struct fila_t *espera;        
    Localizacao local;
    int missoes_atendidas;
    int fila_max;      
} Base;

typedef struct{
        int id_missao;
        struct cjto_t *habilidade_missao;
        Localizacao local_missao;
		bool cumprida;
		int tentativas;
} Missao;

typedef struct {
    int n_herois;           
    Heroi* herois; 

    int n_bases;            
    Base* bases;  

    int n_missoes;           
    Missao* missoes; 

    int n_habilidades;      
    int n_compostosV;       
    int tamanho_mundo;      
    int relogio;
    int missoes_cumpridas;
    int eventos_processados;
    int t_fim;
    int herois_mortos;

    struct fprio_t *lef;

} Mundo;

#endif