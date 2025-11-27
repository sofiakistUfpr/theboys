#include "mundo.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

// Constantes do PDF página 9
#define T_FIM_DO_MUNDO 525600
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10

int aleatorio(int min, int max) {
    return min + rand() % (max - min + 1);
}

Mundo *inicializa_mundo(void)
{
    Mundo *mundo = malloc(sizeof(Mundo));
    if (!mundo)
        return NULL;

    // Configuração conforme PDF
    mundo->n_habilidades = N_HABILIDADES;
    mundo->n_herois = N_HABILIDADES * 5;     // 50
    mundo->n_bases = mundo->n_herois / 5;    // 10
    mundo->n_missoes = T_FIM_DO_MUNDO / 100; // 5256
    mundo->n_compostosV = N_HABILIDADES * 3; // 30
    mundo->tamanho_mundo = N_TAMANHO_MUNDO;
    mundo->t_fim = T_FIM_DO_MUNDO;

    // Alocação dos arrays
    mundo->herois = malloc(mundo->n_herois * sizeof(Heroi));
    mundo->bases = malloc(mundo->n_bases * sizeof(Base));
    mundo->missoes = malloc(mundo->n_missoes * sizeof(Missao));

    // Verificar alocações
    if (!mundo->herois || !mundo->bases || !mundo->missoes)
    {
        free(mundo->herois);
        free(mundo->bases);
        free(mundo->missoes);
        free(mundo);
        return NULL;
    }

    // Inicialização do estado
    mundo->relogio = 0;
    mundo->eventos_processados = 0;
    mundo->missoes_cumpridas = 0;
    mundo->herois_mortos = 0;
    mundo->lef = NULL;

    // Inicializar entidades
    inicializa_herois(mundo);
    inicializa_bases(mundo);
    inicializa_missoes(mundo);

    return mundo;
}

void destroi_mundo(Mundo *mundo)
{
    if (!mundo)
        return;

    // Destruir LEF se existir
    if (mundo->lef)
    {
        // Retirar e liberar todos os eventos pendentes
        while (fprio_tamanho(mundo->lef) > 0)
        {
            int tipo, tempo;
            Evento *ev = fprio_retira(mundo->lef, &tipo, &tempo);
            free(ev);
        }
        fprio_destroi(mundo->lef);
    }

    // Liberar conjuntos e filas das bases
    for (int i = 0; i < mundo->n_bases; i++)
    {
        if (mundo->bases[i].presentes)
            cjto_destroi(mundo->bases[i].presentes);
        if (mundo->bases[i].espera)
            fila_destroi(mundo->bases[i].espera);
    }

    // Liberar conjuntos dos heróis
    for (int i = 0; i < mundo->n_herois; i++)
    {
        if (mundo->herois[i].habilidades)
            cjto_destroi(mundo->herois[i].habilidades);
    }

    // Liberar conjuntos das missões
    for (int i = 0; i < mundo->n_missoes; i++)
    {
        if (mundo->missoes[i].habilidade_missao)
            cjto_destroi(mundo->missoes[i].habilidade_missao);
    }

    // Liberar arrays principais
    free(mundo->herois);
    free(mundo->bases);
    free(mundo->missoes);
    free(mundo);
}

void inicializa_herois(Mundo *mundo)
{
    for (int i = 0; i < mundo->n_herois; i++)
    {
        mundo->herois[i].id_heroi = i;
        mundo->herois[i].paciencia = aleatorio(0, 100);
        mundo->herois[i].velocidade = aleatorio(50, 5000); // 3-300 km/h
        mundo->herois[i].experiencia = 0;
        mundo->herois[i].base_atual = -1; // Ainda não está em base
        mundo->herois[i].vivo = true;

        // Habilidades: 1 a 3 habilidades aleatórias
        mundo->herois[i].habilidades = cjto_cria(mundo->n_habilidades);
        int num_habs = aleatorio(1, 3);
        for (int j = 0; j < num_habs; j++)
        {
            int habilidade = aleatorio(0, mundo->n_habilidades - 1);
            cjto_insere(mundo->herois[i].habilidades, habilidade);
        }
    }
}

void inicializa_bases(Mundo *mundo)
{
    for (int i = 0; i < mundo->n_bases; i++)
    {
        mundo->bases[i].id_base = i;
        mundo->bases[i].lotacao = aleatorio(3, 10);
        mundo->bases[i].presentes = cjto_cria(mundo->n_herois);
        mundo->bases[i].espera = fila_cria();
        mundo->bases[i].local.x = aleatorio(0, mundo->tamanho_mundo - 1);
        mundo->bases[i].local.y = aleatorio(0, mundo->tamanho_mundo - 1);
        mundo->bases[i].missoes_atendidas = 0;
        mundo->bases[i].fila_max = 0;
    }
}

void inicializa_missoes(Mundo *mundo)
{
    for (int i = 0; i < mundo->n_missoes; i++)
    {
        mundo->missoes[i].id_missao = i;
        mundo->missoes[i].cumprida = false;
        mundo->missoes[i].tentativas = 0;

        // Localização aleatória
        mundo->missoes[i].local_missao.x = aleatorio(0, mundo->tamanho_mundo - 1);
        mundo->missoes[i].local_missao.y = aleatorio(0, mundo->tamanho_mundo - 1);

        // Habilidades: 6 a 10 habilidades aleatórias
        mundo->missoes[i].habilidade_missao = cjto_cria(mundo->n_habilidades);
        int num_habs = aleatorio(6, 10);
        for (int j = 0; j < num_habs; j++)
        {
            int habilidade = aleatorio(0, mundo->n_habilidades - 1);
            cjto_insere(mundo->missoes[i].habilidade_missao, habilidade);
        }
    }
}
