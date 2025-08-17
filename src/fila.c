#include <stdlib.h>
#include "fila.h"

// Inicializa fila
void inicializar_fila(Fila* f) {
    f->inicio = f->fim = NULL;
}

// Enfileira cliente
void enfileirar(Fila* f, Cliente* c) {
    c->proximo = NULL;
    if (f->fim)
        f->fim->proximo = c;
    else
        f->inicio = c;
    f->fim = c;
}

// Desenfileira cliente
Cliente* desenfileirar(Fila* f) {
    if (!f->inicio) return NULL;
    Cliente* c = f->inicio;
    f->inicio = c->proximo;
    if (!f->inicio) f->fim = NULL;
    c->proximo = NULL;
    return c;
}

// Libera memória da fila
void liberar_fila(Fila* f) {
    Cliente* c = f->inicio;
    while (c) {
        Cliente* prox = c->proximo;
        free(c);
        c = prox;
    }
}