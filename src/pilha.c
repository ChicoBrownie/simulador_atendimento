#include <stdlib.h>
#include "pilha.h"

// Inicializa pilha
void inicializar_pilha(Pilha* p) {
    p->topo = NULL;
}

// Empilha log
void empilhar(Pilha* p, LogAtendimento* log) {
    log->proximo = p->topo;
    p->topo = log;
}

// Desempilha log
LogAtendimento* desempilhar(Pilha* p) {
    if (!p->topo) return NULL;
    LogAtendimento* log = p->topo;
    p->topo = log->proximo;
    log->proximo = NULL;
    return log;
}

// Libera memória da pilha
void liberar_pilha(Pilha* p) {
    LogAtendimento* l = p->topo;
    while (l) {
        LogAtendimento* prox = l->proximo;
        free(l);
        l = prox;
    }
}