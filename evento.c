#include "evento.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

static double calcula_distancia(Localizacao a, Localizacao b)
{
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

static int aleatorio(int min, int max)
{
    return min + rand() % (max - min + 1);
}

static int base_prox(Mundo *mundo, Localizacao local)
{
    int base_prox = 0;
    double dist_prox = calcula_distancia(mundo->bases[0].local, local);

    for (int i = 1; i < mundo->n_bases; i++)
    {
        double distancia = calcula_distancia(mundo->bases[i].local, local);
        if (distancia < dist_prox)
        {
            dist_prox = distancia;
            base_prox = i;
        }
    }
    return base_prox;
}

void eventos_iniciais(Mundo *mundo)
{
    mundo->lef = fprio_cria();

    // 1. Cada herói chega em base aleatória nos primeiros 3 dias
    for (int i = 0; i < mundo->n_herois; i++)
    {
        Evento *evento = malloc(sizeof(Evento));
        evento->tempo = aleatorio(0, 4320); // 3 dias em minutos
        evento->tipo = CHEGA;
        evento->heroi = i;
        evento->base = aleatorio(0, mundo->n_bases - 1);
        evento->missao = -1;

        fprio_insere(mundo->lef, evento, evento->tipo, evento->tempo);
    }

    // 2. Cada missão agendada aleatoriamente durante o ano
    for (int i = 0; i < mundo->n_missoes; i++)
    {
        Evento *evento = malloc(sizeof(Evento));
        evento->tempo = aleatorio(0, mundo->t_fim);
        evento->tipo = MISSAO;
        evento->heroi = -1;
        evento->base = -1;
        evento->missao = i;

        fprio_insere(mundo->lef, evento, evento->tipo, evento->tempo);
    }

    // 3. Evento FIM no final da simulação
    Evento *ev_fim = malloc(sizeof(Evento));
    ev_fim->tempo = mundo->t_fim;
    ev_fim->tipo = FIM;
    ev_fim->heroi = -1;
    ev_fim->base = -1;
    ev_fim->missao = -1;

    fprio_insere(mundo->lef, ev_fim, ev_fim->tipo, ev_fim->tempo);
}

void evento_chega(Mundo *mundo, Evento *evento)
{
    // Atualiza base de H
    mundo->herois[evento->heroi].base_atual = evento->base;

    Base *base = &mundo->bases[evento->base];
    Heroi *heroi = &mundo->herois[evento->heroi];

    int vagas = base->lotacao - cjto_card(base->presentes);
    int tamanho_fila = fila_tamanho(base->espera);
    bool espera;

    // se há vagas em B e a fila de espera em B está vazia:
    if (vagas > 0 && tamanho_fila == 0)
    {
        espera = true;
    }
    else
    {
        // espera = (paciencia de H) > (10 * tamanho da fila em B)
        espera = (heroi->paciencia > (10 * tamanho_fila));
    }

    // Mensagem conforme página 10
    printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) ",
           mundo->relogio, evento->heroi, evento->base,
           cjto_card(base->presentes), base->lotacao);

    if (espera)
    {
        printf("ESPERA\n");
        // cria e insere na LEF o evento ESPERA (agora, H, B)
        Evento *ev_espera = malloc(sizeof(Evento));
        ev_espera->tempo = mundo->relogio;
        ev_espera->tipo = ESPERA;
        ev_espera->heroi = evento->heroi;
        ev_espera->base = evento->base;
        ev_espera->missao = -1;
        fprio_insere(mundo->lef, ev_espera, ev_espera->tipo, ev_espera->tempo);
    }
    else
    {
        printf("DESISTE\n");
        // cria e insere na LEF o evento DESISTE (agora, H, B)
        Evento *ev_desiste = malloc(sizeof(Evento));
        ev_desiste->tempo = mundo->relogio;
        ev_desiste->tipo = DESISTE;
        ev_desiste->heroi = evento->heroi;
        ev_desiste->base = evento->base;
        ev_desiste->missao = -1;
        fprio_insere(mundo->lef, ev_desiste, ev_desiste->tipo, ev_desiste->tempo);
    }
}

void evento_espera(Mundo *mundo, Evento *evento)
{
    Base *base = &mundo->bases[evento->base];

    // adiciona H ao fim da fila de espera de B
    fila_insere(base->espera, evento->heroi);

    // Atualiza estatística de fila máxima
    int tamanho_fila = fila_tamanho(base->espera);
    if (tamanho_fila > base->fila_max)
    {
        base->fila_max = tamanho_fila;
    }

    // cria e insere na LEF o evento AVISA (agora, B)
    Evento *ev_avisa = malloc(sizeof(Evento));
    ev_avisa->tempo = mundo->relogio;
    ev_avisa->tipo = AVISA;
    ev_avisa->heroi = -1;
    ev_avisa->base = evento->base;
    ev_avisa->missao = -1;
    fprio_insere(mundo->lef, ev_avisa, ev_avisa->tipo, ev_avisa->tempo);

    // Mensagem conforme página 10
    printf("%6d: ESPERA HEROI %2d BASE %d (%2d)\n",
           mundo->relogio, evento->heroi, evento->base, tamanho_fila);
}

void evento_desiste(Mundo *mundo, Evento *evento)
{
    // escolhe uma base destino D aleatoria
    int base_destino;
    do
    {
        base_destino = aleatorio(0, mundo->n_bases - 1);
    } while (base_destino == evento->base); // Evitar mesma base

    // cria e insere na LEF o evento VIAJA (agora, H, D)
    Evento *ev_viaja = malloc(sizeof(Evento));
    ev_viaja->tempo = mundo->relogio;
    ev_viaja->tipo = VIAJA;
    ev_viaja->heroi = evento->heroi;
    ev_viaja->base = base_destino; // base destino
    ev_viaja->missao = -1;
    fprio_insere(mundo->lef, ev_viaja, ev_viaja->tipo, ev_viaja->tempo);

    // Mensagem conforme página 10
    printf("%6d: DESISTE HEROI %2d BASE %d\n",
           mundo->relogio, evento->heroi, evento->base);
}

void evento_avisa(Mundo *mundo, Evento *evento)
{
    Base *base = &mundo->bases[evento->base];

    // Mensagem inicial conforme página 11
    printf("%6d: AVISA PORTEIRO BASE %d (%2d/%2d) FILA [ ",
           mundo->relogio, evento->base,
           cjto_card(base->presentes), base->lotacao);

    // Imprimir fila (simplificado - na prática precisaria percorrer a fila)
    printf("... ]\n");

    // enquanto houver vaga em B e houver herois esperando na fila:
    while (cjto_card(base->presentes) < base->lotacao &&
           fila_tamanho(base->espera) > 0)
    {

        // retira primeiro heroi (H') da fila de B
        int heroi_id;
        fila_retira(base->espera, &heroi_id);

        // adiciona H' ao conjunto de herois presentes em B
        cjto_insere(base->presentes, heroi_id);

        // cria e insere na LEF o evento ENTRA (agora, H', B)
        Evento *ev_entra = malloc(sizeof(Evento));
        ev_entra->tempo = mundo->relogio;
        ev_entra->tipo = ENTRA;
        ev_entra->heroi = heroi_id;
        ev_entra->base = evento->base;
        ev_entra->missao = -1;
        fprio_insere(mundo->lef, ev_entra, ev_entra->tipo, ev_entra->tempo);

        // Mensagem de admissão conforme página 11
        printf("%6d: AVISA PORTEIRO BASE %d ADMITE %2d\n",
               mundo->relogio, evento->base, heroi_id);
    }
}

void evento_entra(Mundo *mundo, Evento *evento)
{
    Heroi *heroi = &mundo->herois[evento->heroi];
    Base *base = &mundo->bases[evento->base];

    // calcula TPB = tempo de permanencia na base:
    // TPB = 15 + paciencia de H * aleatorio [1...20]
    int TPB = 15 + heroi->paciencia * aleatorio(1, 20);

    // cria e insere na LEF o evento SAI (agora + TPB, H, B)
    Evento *ev_sai = malloc(sizeof(Evento));
    ev_sai->tempo = mundo->relogio + TPB;
    ev_sai->tipo = SAI;
    ev_sai->heroi = evento->heroi;
    ev_sai->base = evento->base;
    ev_sai->missao = -1;
    fprio_insere(mundo->lef, ev_sai, ev_sai->tipo, ev_sai->tempo);

    // Mensagem conforme página 11
    printf("%6d: ENTRA HEROI %2d BASE %d (%2d/%2d) SAI %d\n",
           mundo->relogio, evento->heroi, evento->base,
           cjto_card(base->presentes), base->lotacao,
           mundo->relogio + TPB);
}

void evento_sai(Mundo *mundo, Evento *evento)
{
    Base *base = &mundo->bases[evento->base];
    Heroi *heroi = &mundo->herois[evento->heroi];

    // Se herói está morto, ignora o evento
    if (!heroi->vivo)
    {
        return;
    }

    // retira H do conjunto de herois presentes em B
    cjto_retira(base->presentes, evento->heroi);

    // escolhe uma base destino D aleatoria
    int base_destino;
    do
    {
        base_destino = aleatorio(0, mundo->n_bases - 1);
    } while (base_destino == evento->base);

    // cria e insere na LEF o evento VIAJA (agora, H, D)
    Evento *ev_viaja = malloc(sizeof(Evento));
    ev_viaja->tempo = mundo->relogio;
    ev_viaja->tipo = VIAJA;
    ev_viaja->heroi = evento->heroi;
    ev_viaja->base = base_destino; // base destino
    ev_viaja->missao = -1;
    fprio_insere(mundo->lef, ev_viaja, ev_viaja->tipo, ev_viaja->tempo);

    // cria e insere na LEF o evento AVISA (agora, B)
    Evento *ev_avisa = malloc(sizeof(Evento));
    ev_avisa->tempo = mundo->relogio;
    ev_avisa->tipo = AVISA;
    ev_avisa->heroi = -1;
    ev_avisa->base = evento->base;
    ev_avisa->missao = -1;
    fprio_insere(mundo->lef, ev_avisa, ev_avisa->tipo, ev_avisa->tempo);

    // Mensagem conforme página 11
    printf("%6d: SAI HEROI %2d BASE %d (%2d/%2d)\n",
           mundo->relogio, evento->heroi, evento->base,
           cjto_card(base->presentes), base->lotacao);
}

void evento_viaja(Mundo *mundo, Evento *evento)
{
    Heroi *heroi = &mundo->herois[evento->heroi];
    int base_origem = heroi->base_atual;
    int base_destino = evento->base; // D é a base destino

    // calcula duração da viagem:
    // distância = distância cartesiana entre a base atual de H e a base D
    Localizacao orig = mundo->bases[base_origem].local;
    Localizacao dest = mundo->bases[base_destino].local;
    double distancia = calcula_distancia(orig, dest);

    // duração = distância / velocidade de H
    int duracao = (int)ceil(distancia / heroi->velocidade);

    // cria e insere na LEF o evento CHEGA (agora + duração, H, D)
    Evento *ev_chega = malloc(sizeof(Evento));
    ev_chega->tempo = mundo->relogio + duracao;
    ev_chega->tipo = CHEGA;
    ev_chega->heroi = evento->heroi;
    ev_chega->base = base_destino;
    ev_chega->missao = -1;
    fprio_insere(mundo->lef, ev_chega, ev_chega->tipo, ev_chega->tempo);

    // Atualiza base atual do herói para a destino durante a viagem
    heroi->base_atual = base_destino;

    // Mensagem conforme página 11
    printf("%6d: VIAJA HEROI %2d BASE %d BASE %d DIST %d VEL %d CHEGA %d\n",
           mundo->relogio, evento->heroi, base_origem, base_destino,
           (int)distancia, heroi->velocidade, mundo->relogio + duracao);
}

void evento_morre(Mundo *mundo, Evento *evento)
{
    Heroi *heroi = &mundo->herois[evento->heroi];
    Base *base = &mundo->bases[evento->base];

    // O herói é retirado da base B
    cjto_retira(base->presentes, evento->heroi);

    // muda o status de H para morto
    heroi->vivo = false;
    mundo->herois_mortos++;

    // O porteiro de B deve ser avisado da nova vaga
    Evento *ev_avisa = malloc(sizeof(Evento));
    ev_avisa->tempo = mundo->relogio;
    ev_avisa->tipo = AVISA;
    ev_avisa->heroi = -1;
    ev_avisa->base = evento->base;
    ev_avisa->missao = -1;
    fprio_insere(mundo->lef, ev_avisa, ev_avisa->tipo, ev_avisa->tempo);

    // Mensagem conforme página 12
    printf("%6d: MORRE HEROI %2d MISSAO %d\n",
           mundo->relogio, evento->heroi, evento->missao);
}

void evento_missao(Mundo *mundo, Evento *evento)
{
    Missao *missao = &mundo->missoes[evento->missao];

    // Mensagem inicial conforme página 12
    printf("%6d: MISSAO %d TENT %d HAB REQ: [ ",
           mundo->relogio, evento->missao, missao->tentativas + 1);
    cjto_imprime(missao->habilidade_missao);
    printf("]\n");

    // calcula a distancia de cada base ao local da missao M
    // encontra BMP = base mais proxima da missao cujos herois possam cumpri-la
    int base_apta = -1;
    double menor_distancia = -1;

    for (int i = 0; i < mundo->n_bases; i++)
    {
        Base *base = &mundo->bases[i];
        double dist = calcula_distancia(base->local, missao->local_missao);

        // Verifica se a base tem equipe apta
        struct cjto_t *uniao_habs = cjto_cria(mundo->n_habilidades);
        for (int j = 0; j < mundo->n_herois; j++)
        {
            if (cjto_pertence(base->presentes, j))
            {
                cjto_uniao(uniao_habs, mundo->herois[j].habilidades);
            }
        }

        bool apta = cjto_contem(uniao_habs, missao->habilidade_missao);
        cjto_destroi(uniao_habs);

        if (apta && (base_apta == -1 || dist < menor_distancia))
        {
            base_apta = i;
            menor_distancia = dist;
        }
    }

    // se houver uma BMP:
    if (base_apta != -1)
    {
        Base *base = &mundo->bases[base_apta];

        // marca a missao M como cumprida
        missao->cumprida = true;
        mundo->missoes_cumpridas++;
        base->missoes_atendidas++;

        // incrementa a experiencia dos herois presentes na BMP
        for (int i = 0; i < mundo->n_herois; i++)
        {
            if (cjto_pertence(base->presentes, i))
            {
                mundo->herois[i].experiencia++;
            }
        }

        // Mensagem de missão cumprida conforme página 12
        printf("%6d: MISSAO %d CUMPRIDA BASE %d\n",
               mundo->relogio, evento->missao, base_apta);
    }
    else
    {
        // verifica se existem compostos V disponiveis
        // e T for multiplo de 2500:
        if (mundo->n_compostosV > 0 && (mundo->relogio % 2500 == 0))
        {
            // encontra base mais proxima
            int base_proxima = base_prox(mundo, missao->local_missao);
            Base *base = &mundo->bases[base_proxima];

            // encontra heroi mais experiente
            int heroi_experiente = -1;
            int max_experiencia = -1;
            for (int i = 0; i < mundo->n_herois; i++)
            {
                if (cjto_pertence(base->presentes, i) &&
                    mundo->herois[i].experiencia > max_experiencia)
                {
                    max_experiencia = mundo->herois[i].experiencia;
                    heroi_experiente = i;
                }
            }

            if (heroi_experiente != -1)
            {
                // decrementa a quantidade total de compostos V
                mundo->n_compostosV--;

                // marca a missao M como cumprida
                missao->cumprida = true;
                mundo->missoes_cumpridas++;
                base->missoes_atendidas++;

                // incrementa a experiencia dos demais herois presentes na BMP
                for (int i = 0; i < mundo->n_herois; i++)
                {
                    if (cjto_pertence(base->presentes, i) && i != heroi_experiente)
                    {
                        mundo->herois[i].experiencia++;
                    }
                }

                // cria e insere na LEF o evento MORRE (agora, H)
                Evento *ev_morre = malloc(sizeof(Evento));
                ev_morre->tempo = mundo->relogio;
                ev_morre->tipo = MORRE;
                ev_morre->heroi = heroi_experiente;
                ev_morre->base = base_proxima;
                ev_morre->missao = evento->missao;
                fprio_insere(mundo->lef, ev_morre, ev_morre->tipo, ev_morre->tempo);

                printf("%6d: MISSAO %d CUMPRIDA BASE %d (COMPOSTO V)\n",
                       mundo->relogio, evento->missao, base_proxima);
            }
        }
        else
        {
            // cria evento MISSAO (T + 24*60, M) para o dia seguinte
            Evento *ev_missao_rec = malloc(sizeof(Evento));
            ev_missao_rec->tempo = mundo->relogio + 24 * 60; // 24 horas
            ev_missao_rec->tipo = MISSAO;
            ev_missao_rec->heroi = -1;
            ev_missao_rec->base = -1;
            ev_missao_rec->missao = evento->missao;
            fprio_insere(mundo->lef, ev_missao_rec, ev_missao_rec->tipo, ev_missao_rec->tempo);

            missao->tentativas++;

            // Mensagem de missão impossível conforme página 12
            printf("%6d: MISSAO %d IMPOSSIVEL\n", mundo->relogio, evento->missao);
        }
    }
}

void evento_fim(Mundo *mundo, Evento *evento)
{
    // Mensagem inicial conforme página 13
    printf("%6d: FIM\n", evento->tempo);

    // Estatísticas dos heróis conforme página 13
    for (int i = 0; i < mundo->n_herois; i++)
    {
        Heroi *h = &mundo->herois[i];
        if (h->vivo)
        {
            printf("HEROI %2d VIVO  PAC %3d VEL %4d EXP %4d HABS [ ",
                   h->id_heroi, h->paciencia, h->velocidade, h->experiencia);
        }
        else
        {
            printf("HEROI %2d MORTO PAC %3d VEL %4d EXP %4d HABS [ ",
                   h->id_heroi, h->paciencia, h->velocidade, h->experiencia);
        }
        cjto_imprime(h->habilidades);
        printf(" ]\n");
    }

    // Estatísticas das bases conforme página 13
    for (int i = 0; i < mundo->n_bases; i++)
    {
        Base *b = &mundo->bases[i];
        printf("BASE %2d LOT %2d FILA MAX %2d MISSOES %d\n",
               b->id_base, b->lotacao, b->fila_max, b->missoes_atendidas);
    }

    // Estatísticas gerais conforme página 13-14
    printf("EVENTOS TRATADOS: %d\n", mundo->eventos_processados);

    double percent_missoes = 100.0 * mundo->missoes_cumpridas / mundo->n_missoes;
    printf("MISSOES CUMPRIDAS: %d/%d (%.1f%%)\n",
           mundo->missoes_cumpridas, mundo->n_missoes, percent_missoes);

    // Cálculo de tentativas por missão (simplificado)
    int min_tentativas = 1; // Todas as missões têm pelo menos 1 tentativa
    int max_tentativas = 0;
    int total_tentativas = 0;

    for (int i = 0; i < mundo->n_missoes; i++)
    {
        if (mundo->missoes[i].tentativas > max_tentativas)
        {
            max_tentativas = mundo->missoes[i].tentativas;
        }
        total_tentativas += mundo->missoes[i].tentativas;
    }

    double media_tentativas = (double)total_tentativas / mundo->n_missoes;
    printf("TENTATIVAS/MISSAO: MIN %d, MAX %d, MEDIA %.1f\n",
           min_tentativas, max_tentativas, media_tentativas);

    double taxa_mortalidade = 100.0 * mundo->herois_mortos / mundo->n_herois;
    printf("TAXA MORTALIDADE: %.1f%%\n", taxa_mortalidade);
}