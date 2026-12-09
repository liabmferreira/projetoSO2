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
} Mercado;

Mercado* create_mercado();
int destroy_mercado(Mercado* mercado);

int add_new_investidor(Mercado* mercado, const char* dono, const char* corretora);
int add_investidor(Mercado* mercado, Carteira* investidor);
int remove_investidor(Mercado* mercado, Carteira* carteira);

int add_new_acao_disponivel(Mercado* mercado , const char* nome);
int add_acao_disponivel(Mercado* mercado, Acao* acao);
int remove_acao_disponivel(Mercado* mercado, Acao* acao);

int efetuar_transacoes(Mercado* mercado);
#endif