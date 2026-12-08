#ifndef CORRETORA_H
#define CORRETORA_H

#include "Carteira.h"

#define CAPACIDADE_INICIAL_CLIENTES 3

//Estrutura usada para guardar as informacoes de uma corretora e a lista de clientes (Carteiras) dessa corretora
typedef struct Corretora {
    int id;
    char* nome;
    unsigned int nClientes;
    unsigned int capacidadeClientes;
    Carteira** clientes;
} Corretora;

Corretora* create_corretora(int id, const char* nome);
int destroy_corretora(Corretora* corretora);
int add_new_cliente(Corretora* corretora, int id, const char* dono);
int add_cliente(Corretora* corretora, Carteira* cliente);
int remove_cliente(Corretora* corretora, int id);
Carteira* find_cliente(Corretora* corretora, int id);
int troca_cruzada(Carteira* vendedor, Carteira* comprador, int acaoId, unsigned int quantidade);
#endif