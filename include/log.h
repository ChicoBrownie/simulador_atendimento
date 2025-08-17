#ifndef LOG_H
#define LOG_H

typedef struct LogAtendimento {
    int id_cliente, id_guiche;
    long tempo_espera, tempo_atendimento;
    int tipo_fila;
    struct LogAtendimento* proximo;
} LogAtendimento;

LogAtendimento* criar_log(int id_cliente, int id_guiche, long tempo_espera, long tempo_atendimento, int tipo_fila);

#endif