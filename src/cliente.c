#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cliente.h"

// Cria um novo cliente
Cliente* criar_cliente(int tipo_fila, int* contador_clientes) {
    Cliente* c = (Cliente*)malloc(sizeof(Cliente));
    c->id = (*contador_clientes)++;
    printf("Nome do cliente: ");
    scanf(" %[^\n]", c->nome);
    c->timestamp_chegada = time(NULL);
    c->tipo_fila = tipo_fila;
    c->timestamp_inicio_atendimento = 0;
    c->timestamp_fim_atendimento = 0;
    c->proximo = NULL;
    return c;
}