#ifndef GUICHE_H
#define GUICHE_H

#include "cliente.h"

typedef struct NoGuiche {
    int id;
    int disponivel;
    Cliente* cliente_atual;
    struct NoGuiche* proximo;
    struct NoGuiche* anterior;
} NoGuiche;

NoGuiche* inicializar_guiches(int n);
NoGuiche* proximo_guiche_disponivel(NoGuiche** atual, NoGuiche* guiches);
NoGuiche* buscar_guiche_por_id(NoGuiche* guiches, int id);
void liberar_guiches(NoGuiche* guiches);

#endif