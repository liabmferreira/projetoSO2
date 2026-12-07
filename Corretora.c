#include "Corretora.h"
#include <stdlib.h>
#include <string.h>

Corretora* create_corretora(int id, const char* nome){

    Corretora* corretora = (Corretora*)malloc(sizeof(Corretora));

    if(corretora == NULL){
        return NULL;
    }

    Carteira** clientes = (Carteira**)malloc(sizeof(Carteira*) * CAPACIDA_INICIAL_CARTEIRA);

    if(clientes == NULL){
        free(corretora);
        return NULL;
    }

    char* corretoraNome = (char*)malloc(strlen(nome) * sizeof(char));

    if(corretoraNome == NULL){
        free(corretora->clientes);
        free(corretora);
        return NULL;
    }
    corretora->nome = corretoraNome;
    strcpy(corretora->nome, nome);

    corretora->clientes = clientes;
    corretora->id = id;
    corretora->capacidadeClientes = CAPACIDADE_INICIAL_CLIENTES;
    corretora->nClientes = 0;
    
    return corretora;
}

int destroy_corretora(Corretora* corretora){

    if(!corretora){
        return -1;
    }

    for (size_t i = 0; i < corretora->nClientes; i++)
    {
        destroy_carteira(corretora->clientes[i]);
    }

    free(corretora->nome);
    free(corretora->clientes);
    free(corretora);
    return 0;
}

int add_cliente(Corretora* corretora, Carteira* cliente){

    if(!corretora || !cliente){
        return -1;
    }

    if(corretora->nClientes == corretora->capacidadeClientes){
        Carteira** newClientes = (Carteira**)realloc(corretora->clientes, sizeof(Carteira*) * corretora->capacidadeClientes * 2);

        if(newClientes == NULL){
            return -1;
        }

        corretora->capacidadeClientes *= 2;
        corretora->clientes = newClientes;
    }

    corretora->clientes[corretora->nClientes] = cliente;
    corretora->nClientes++;

    return 0;
}

int remove_cliente(Corretora* corretora, int id){

    if(!corretora){
        return -1;
    }

    for (size_t i = 0; i < corretora->nClientes; i++)
    {
        if(corretora->clientes[i]->id == id){
            destroy_carteira(corretora->clientes[i]);
            for (size_t w = i; w < corretora->nClientes - 1; w++)
            {
                corretora->clientes[w] = corretora->clientes[w+1];
            }
            corretora->nClientes--;
            return 0;
            
        }
    }

    return -1;  
}

Carteira* find_cliente(Corretora* corretora, int id){

    if(!corretora){
        return NULL;
    }

    for (size_t i = 0; i < corretora->nClientes; i++)
    {
        if(corretora->clientes[i]->id == id){
            return corretora->clientes[i];
        }
    }
    
    return NULL;
}

int troca_cruzada(Carteira* vendedor, Carteira* comprador, int acaoId, unsigned int quantidade){

    if(!comprador || !vendedor){
        return -1;
    }

    acao_instance* acaoVendedor = find_acao(vendedor, acaoId);
    if(acaoVendedor == NULL){
        return -1;
    }

    if(acaoVendedor->quantidade < quantidade){
        return -1;
    }

    Acao* acao = acaoVendedor->acao;
    remove_acao(vendedor, acaoId, quantidade);
    add_acao(comprador, acao, quantidade);

    return 0;
}