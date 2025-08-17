#ifndef UTILS_H
#define UTILS_H

#include "fila.h"
#include "guiche.h"
#include "pilha.h"

void buscar_cliente_por_id(int id, Fila* fila_normal, Fila* fila_prioritaria, NoGuiche* guiches);
void gerar_relatorio_tempos(Pilha* pilha_log);
void salvar_log_em_arquivo(LogAtendimento* log, const char* nome_cliente);

#endif