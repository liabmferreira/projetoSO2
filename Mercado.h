#ifndef MERCADO_H
#define MERCADO_H

#include "Corretora.h"
#include "Carteira.h"
#include "Acao.h"

#define CAPACIDADE_INICIAL_CORRETORAS 2
#define CAPACIDADE_INICIAL_INVESTIDORES 2
#define CAPACIDADE_ACOES_DISPONIVEIS 2

typedef struct{
    Corretora** corretoras;
    unsigned int nCorretoras;
    unsigned int capacidadeCorretoras;

    Carteira** investidoresAutonomos;
    unsigned int nInvestidoresAutonomos;
    unsigned int capacidadeInvestidoresAutonomos;

    acao_instance**  acoeesDisponiveis;
    unsigned int nAcoesDisponiveis;
    unsigned int capacidadeAcoes;
} Mercado;

Mercado* create_mercado();
int destroy_mercado(Mercado* mercado);

int add_corretora(Mercado* mercado, Corretora* corretora);
int remove_corretora(Mercado* mercado, int id);

int add_investidor_autonomo(Mercado* mercado, Carteira* investidor);
int remove_investidor_autonomo(Mercado* mercado, int id);

int add_acoes_disponiveis(Mercado* mercado, Acao* acao, unsigned int quantidade);
int remove_acoes_disponives(Mercado* mercado, Acao* acao, unsigned int quantidade);

int efetuar_transacoes(Mercado* mercado);

int find_investidor_corretoras(Mercado* mercado, int idInvestidor);
int find_investidor_autonomo(Mercado* mercado, int idInvestidor);
int find_investidor_mercado(Mercado* mercado, int idInvestidor);
#endif