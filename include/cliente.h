#ifndef CLIENTE_H
#define CLIENTE_H

typedef struct Cliente {
    int id;
    char nome[50];
    long timestamp_chegada;
    int tipo_fila;
    long timestamp_inicio_atendimento;
    long timestamp_fim_atendimento;
    struct Cliente* proximo;
} Cliente;

Cliente* criar_cliente(int tipo_fila, int* contador_clientes);

#endif