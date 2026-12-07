#include "Acao.h"
#include "Carteira.h"
#include "Corretora.h"
#include "Mercado.h"
#include <stdlib.h>

Mercado* create_mercado(){

    Mercado* mercado = (Mercado*)malloc(sizeof(Mercado));

    if(mercado == NULL){
        return NULL;
    }

    Corretora** lista_corretoras = (Corretora**)malloc(sizeof(Corretora*) * CAPACIDADE_INICIAL_CORRETORAS);

    if(lista_corretoras == NULL){
        free(mercado);
        return NULL;
    }

    Carteira** lista_investidores = (Carteira**)malloc(sizeof(Carteira*) * CAPACIDADE_INICIAL_INVESTIDORES);

    if(lista_investidores == NULL){
        free(mercado);
        free(lista_corretoras);
        return NULL;
    }

    acao_instance** lista_acoes = (acao_instance**)malloc(sizeof(acao_instance*) * CAPACIDADE_ACOES_DISPONIVEIS);

    if(lista_acoes == NULL){
        free(mercado);
        free(lista_corretoras);
        free(lista_investidores);
        return NULL;
    }

    mercado->nAcoesDisponiveis = 0;
    mercado->capacidadeAcoes = CAPACIDADE_ACOES_DISPONIVEIS;

    mercado->nInvestidoresAutonomos = 0;
    mercado->capacidadeInvestidoresAutonomos = CAPACIDADE_INICIAL_INVESTIDORES;

    mercado->nCorretoras = 0;
    mercado->capacidadeCorretoras = CAPACIDADE_INICIAL_CORRETORAS;

    mercado->corretoras = lista_corretoras;
    mercado->investidoresAutonomos = lista_investidores;
    mercado->acoeesDisponiveis = lista_acoes;

    return mercado;
}

int destroy_mercado(Mercado* mercado){
    
    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nCorretoras; i++)
    {
        destroy_corretora(mercado->corretoras[i]);
    }    

    free(mercado->corretoras);
    

    for (size_t i = 0; i < mercado->nInvestidoresAutonomos; i++)
    {
        destroy_carteira(mercado->investidoresAutonomos[i]);
    }

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        destroy_acao_instance(mercado->acoeesDisponiveis[i]);
    }
    
    free(mercado->acoeesDisponiveis);

    free(mercado);
    return 0;
}

int add_corretora(Mercado* mercado, Corretora* corretora){

    if(!corretora || !mercado){
        return -1;
    }

    if(mercado->nCorretoras == mercado->capacidadeCorretoras){
        Corretora** newCorretoras = (Corretora**)realloc(mercado->corretoras, sizeof(Corretora*) * mercado->capacidadeCorretoras * 2);

        if(newCorretoras == NULL){
            return -1;
        }

        mercado->capacidadeCorretoras *= 2;
        mercado->corretoras = newCorretoras;
    }

    mercado->corretoras[mercado->nCorretoras] = corretora;
    mercado->nCorretoras++;

    return 0;
}

int remove_corretora(Mercado* mercado, int id){

    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nCorretoras; i++)
    {
        if(mercado->corretoras[i]->id == id){
            destroy_corretora(mercado->corretoras[i]);
            for (size_t w = i; w < mercado->nCorretoras - 1; w++)
            {
                mercado->corretoras[w] = mercado->corretoras[w + 1];
            }
            mercado->nCorretoras--;
            return 0;            
        }
    }
    
    return -1;
}

int add_investidor_autonomo(Mercado* mercado, Carteira* investidor){
    if(!investidor || !mercado){
        return -1;
    }

    if(mercado->nInvestidoresAutonomos == mercado->capacidadeInvestidoresAutonomos){
        Carteira** newInvestidoresAutonomos = (Carteira**)realloc(mercado->investidoresAutonomos, sizeof(Carteira*) * mercado->capacidadeInvestidoresAutonomos * 2);

        if(newInvestidoresAutonomos == NULL){
            return -1;
        }

        mercado->capacidadeInvestidoresAutonomos *= 2;
        mercado->investidoresAutonomos = newInvestidoresAutonomos;
    }

    mercado->investidoresAutonomos[mercado->nInvestidoresAutonomos] = investidor;
    mercado->nInvestidoresAutonomos++;

    return 0;
}

int remove_investidor_autonomo(Mercado* mercado, int id){
    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nInvestidoresAutonomos; i++)
    {
        if(mercado->investidoresAutonomos[i]->id == id){
            destroy_carteira(mercado->investidoresAutonomos[i]);
            for (size_t w = i; w < mercado->nInvestidoresAutonomos - 1; w++)
            {
                mercado->investidoresAutonomos[w] = mercado->investidoresAutonomos[w + 1];
            }
            mercado->nInvestidoresAutonomos--;
            return 0;            
        }
    }
    
    return -1;
}

int add_acoes_disponiveis(Mercado* mercado, Acao* acao, unsigned int quantidade){

    if(!acao || !mercado){
        return -1;
    }

    if(quantidade == 0){
        return -1;
    }

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        if(mercado->acoeesDisponiveis[i]->acao == acao){
            mercado->acoeesDisponiveis[i]->quantidade += quantidade;
            return 0;
        }
    }

    if(mercado->nAcoesDisponiveis == mercado->capacidadeAcoes){
        acao_instance** newAcoesDisponiveis = (acao_instance**)realloc(mercado->acoeesDisponiveis, sizeof(acao_instance*) * mercado->capacidadeAcoes * 2);
        if(newAcoesDisponiveis == NULL){
            return -1;
        }

        mercado->acoeesDisponiveis = newAcoesDisponiveis;
        mercado->capacidadeAcoes*=2;
    }

    mercado->acoeesDisponiveis[mercado->nAcoesDisponiveis]->acao = acao;
    mercado->acoeesDisponiveis[mercado->nAcoesDisponiveis]->quantidade = quantidade;
    mercado->nAcoesDisponiveis++;  

    return 0;
}

int remove_acoes_disponives(Mercado* mercado, Acao* acao, unsigned int quantidade){
    if(!acao || !mercado){
        return -1;
    }

    if(quantidade == 0){
        return -1;
    }

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        if(mercado->acoeesDisponiveis[i]->acao == acao){

            if(quantidade < mercado->acoeesDisponiveis[i]->quantidade){
                mercado->acoeesDisponiveis[i]->quantidade -= quantidade;
                return 0;
            }

            destroy_acao_instance(mercado->acoeesDisponiveis[i]);
            for (size_t w = i; w < mercado->nAcoesDisponiveis - 1; w++)
            {
                mercado->acoeesDisponiveis[w] = mercado->acoeesDisponiveis[w + 1];
            }
            mercado->nAcoesDisponiveis--;
            return 0;
        }
    }

    return -1;
}

int efetuar_transacoes(Mercado* mercado){
    
}

int find_investidor_corretoras(Mercado* mercado, int idInvestidor){

    if(!mercado){
        return 0;
    }
    
    for (size_t c = 0; c < mercado->nCorretoras; c++)
    {
        for (size_t i = 0; i < mercado->corretoras[c]->nClientes; i++)
        {
            if(mercado->corretoras[c]->clientes[i]->id == idInvestidor) {return 1;}
        }      
    }
    
    return 0;
}

int find_investidor_autonomo(Mercado* mercado, int idInvestidor){

    if(!mercado){
        return 0;
    }

    for (size_t i = 0; i < mercado->nInvestidoresAutonomos; i++)
    {
        if(mercado->investidoresAutonomos[i]->id == idInvestidor){
            return 1;
        }
    }

    return 0;
}

int find_investidor_mercado(Mercado* mercado, int idInvestidor){

    if(!mercado){
        return 0;
    }

    return (find_investidor_autonomo(mercado, idInvestidor) | find_investidor_corretoras(mercado, idInvestidor));
}