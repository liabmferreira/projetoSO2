#ifndef MERCADO_H
#define MERCADO_H

#include "Acao.h"

#define CAPACIDADE_INICIAL_CORRETORAS 2
#define CAPACIDADE_INICIAL_INVESTIDORES 2
#define CAPACIDADE_ACOES_DISPONIVEIS 2

//Estrutura responsavel por manter a lista de todas as corretoras, a lista de todos os investidores autonomos e a lista de todas acoes disponiveis
typedef struct{
    Carteira** investidores;
    unsigned int nInvestidores;
    unsigned int capacidadeInvestidoes;

    Acao**  acoeesDisponiveis;
    unsigned int nAcoesDisponiveis;
    unsigned int capacidadeAcoes;
} ClearingHouse;

ClearingHouse* create_mercado();
int destroy_mercado(ClearingHouse* mercado);

int add_new_investidor(ClearingHouse* mercado, const char* dono, const char* corretora);
int add_investidor(ClearingHouse* mercado, Carteira* investidor);
int remove_investidor(ClearingHouse* mercado, Carteira* carteira);

int add_new_acao_disponivel(ClearingHouse* mercado , const char* nome);
int add_acao_disponivel(ClearingHouse* mercado, Acao* acao);
int remove_acao_disponivel(ClearingHouse* mercado, Acao* acao);

int efetuar_transacoes(ClearingHouse* mercado);
void *main_loop_mercado(void* args);
#endif