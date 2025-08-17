#ifndef PILHA_H
#define PILHA_H

#include "log.h"

typedef struct {
    LogAtendimento* topo;
} Pilha;

void inicializar_pilha(Pilha* p);
void empilhar(Pilha* p, LogAtendimento* log);
LogAtendimento* desempilhar(Pilha* p);
void liberar_pilha(Pilha* p);

#endif