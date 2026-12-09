#ifndef CARTEIRA_H
#define CARTEIRA_H

#include "Acao.h"

#define CAPACIDADE_INICIAL_CARTEIRA 3
#define DINHEIRO_INICIAL_CARTEIRA 1000

//Estrututa que contem a informacao da carteira e uma lista para as copias de acoes que tem 
struct Carteira{
    char* dono;
    char* corretora;
    unsigned int nAcoes;
    unsigned int capacidade;
    float dinheiro;
    acao_instance** acoes; //Lista que contem ponteiros para copias de acoes
};

Carteira* create_carteira(const char* dono, const char* corretora);
int destroy_carteira(Carteira* carteira);
int print_carteira(Carteira* carteira);
int trocar_dono_carteira(Carteira* carteira, const char* dono);
int add_acao(Carteira* carteira, Acao* acao, unsigned int quantidade);
int remove_acao(Carteira* carteira, Acao* acao, unsigned int quantidade);
acao_instance* find_acao(Carteira* carteira, Acao* acao);
#endif