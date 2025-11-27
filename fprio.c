// TAD Fila de prioridades (FPRIO) genérica
// Carlos Maziero, DINF/UFPR, Out 2024
// Marcos Castilho, inclui as structs no arquivo.c, Out 2025
// Implementação com lista encadeada simples

// descreve um nodo da fila de prioridades
// NAO altere estas estruturas
#include <stdio.h>
#include <stdlib.h>
#include "fprio.h"


struct fprio_t *fprio_cria ()
{
  struct fprio_t *fp ;

  fp = malloc (sizeof (struct fprio_t)) ;
  if (!fp)
    return NULL ;

  fp->prim = NULL ;
  fp->num  = 0 ;

  return (fp) ;
}


// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fprio_t *fprio_destroi (struct fprio_t *f){
  struct fpnodo_t *atual, *prox ;

  if (!f)
    return (NULL) ;

  atual = f->prim ;
  while (atual)
  {
    prox = atual->prox ;
    free (atual->item) ; 
    free (atual) ;      
    atual = prox ;
  }

  free (f) ;

  return (NULL) ;
}


int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio){
  struct fpnodo_t *novo, *atual, *ant ;

  if (!f || !item)
    return (-1) ;

  // verifica se o item já está na fila
  atual = f->prim ;
  while (atual)
  {
    if (atual->item == item)
      return (-1) ;
    atual = atual->prox ;
  }

  // cria o novo nodo
  novo = malloc (sizeof (struct fpnodo_t)) ;
  if (!novo)
    return (-1) ;

  novo->item = item ;
  novo->tipo = tipo ;
  novo->prio = prio ;
  novo->prox = NULL ;

  // encontra a posição correta 
  ant = NULL ;
  atual = f->prim ;
  
  while (atual && prio >= atual->prio)
  {
    ant = atual ;
    atual = atual->prox ;
  }

  // insere o novo nodo
  if (!ant)
  {
    novo->prox = f->prim ;
    f->prim = novo ;
  }
  else
  {
    ant->prox = novo ;
    novo->prox = atual ;
  }

  f->num++ ;
  return (f->num) ;
}

// Retira o primeiro item da fila e o devolve; o tipo e a prioridade
// do item são devolvidos nos parâmetros "tipo" e "prio".
// Retorno: ponteiro para o item retirado ou NULL se fila vazia ou erro.
void *fprio_retira (struct fprio_t *f, int *tipo, int *prio){
  struct fpnodo_t *remover ;
  void *item ;

  if (!f || !tipo || !prio || f->num == 0)
    return (NULL) ;

  remover = f->prim ;
  item = remover->item ;

  *tipo = remover->tipo ;
  *prio = remover->prio ;

  f->prim = remover->prox ;
  free (remover) ;

  f->num-- ;

  return (item) ;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fprio_tamanho (struct fprio_t *f){
  if (!f)
    return (-1) ;

  return (f->num) ;
}

// Imprime o conteúdo da fila no formato "(tipo prio) (tipo prio) ..."
// Para cada item deve ser impresso seu tipo e sua prioridade, com um
// espaço entre valores, sem espaços antes ou depois e sem nova linha.
void fprio_imprime (struct fprio_t *f){
  struct fpnodo_t *atual ;
  int primeiro = 1 ;

  if (!f)
    return ;

  atual = f->prim ;
  while (atual)
  {
    if (!primeiro)
      printf (" ") ;
    printf ("(%d %d)", atual->tipo, atual->prio) ;
    primeiro = 0 ;
    atual = atual->prox ;
  }
}



