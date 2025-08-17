#ifndef FILA_H
#define FILA_H

#include "cliente.h"

typedef struct {
    Cliente* inicio;
    Cliente* fim;
} Fila;

void inicializar_fila(Fila* f);
void enfileirar(Fila* f, Cliente* c);
Cliente* desenfileirar(Fila* f);
void liberar_fila(Fila* f);

#endif