#include "fila.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>


struct fila_t *fila_cria()
{
    struct fila_t *nova_fila = malloc(sizeof(struct fila_t));

    if (!nova_fila)
    {
        return NULL;
    }

    memset(nova_fila, 0, sizeof(struct fila_t));

    return nova_fila;
}

struct fila_t *fila_destroi(struct fila_t *f)
{
    if (!f)
    {
        return NULL;
    }

    struct fila_nodo_t *atual = (f)->prim;
    struct fila_nodo_t *proximo;

    while (atual != NULL)
    {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    free(f);

    return NULL;
}

int fila_insere(struct fila_t *f, int item)
{
    if (!f)
    {
        return 0;
    }

    struct fila_nodo_t *novo = malloc(sizeof(struct fila_nodo_t));
    if (!novo)
    {
        return 0;
    }

    novo->item = item;
    novo->prox = NULL;

    if (f->ult == NULL)
    {
        f->prim = novo;
        f->ult = novo;
    }
    else
    {
        f->ult->prox = novo;
        f->ult = novo;
    }
    
    f->num++;
    return 1;
}

int fila_retira(struct fila_t *f, int *item)
{

    if (!f || !item || f->prim == NULL)
    {
        return 0;
    }

    struct fila_nodo_t *aux = f->prim;
    *item = aux->item;

    f->prim = aux->prox;

    if (f->prim == NULL)
    {
        f->ult = NULL;
    }

    f->num--;

    free(aux);

    return 1;
}

int fila_tamanho(struct fila_t *f)
{

    if (!f)
    {
        return -1;
    }

    return f->num;
}

void fila_imprime(struct fila_t *f)
{
    if (!f)
    {
        return;
    }

    struct fila_nodo_t *atual = f->prim;

    while (atual != NULL)
    {
        printf("%d ", (atual->item));
        atual = atual->prox;
    }
}
