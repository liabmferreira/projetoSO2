#include "Corretora.h"
#include <stdlib.h>
#include <string.h>

Corretora* create_corretora(int id, const char* nome){

    Corretora* corretora = (Corretora*)malloc(sizeof(Corretora));

    if(corretora == NULL){
        return NULL;
    }

    Carteira** clientes = (Carteira**)malloc(sizeof(Carteira*) * CAPACIDADE_INICIAL_CLIENTES);

    if(clientes == NULL){
        free(corretora);
        return NULL;
    }

    char* corretoraNome = (char*)malloc((strlen(nome) + 1) * sizeof(char));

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

//Destruir uma corretora destroi os clientes (carteiras) associados
int destroy_corretora(Corretora* corretora){

    if(!corretora){
        return -1;
    }

    for (size_t i = 0; i < corretora->nClientes; i++)
    {
        destroy_carteira(corretora->clientes[i]);
    }
    free(corretora->clientes);

    free(corretora->nome);
    free(corretora);
    return 0;
}

int add_new_cliente(Corretora* corretora, int id, const char* dono){
    if(!corretora){
        return -1;
    }

    Carteira* cliente = create_carteira(id, dono);
    if(cliente == NULL){
        return -1;
    }

    int out = add_cliente(corretora, cliente);
    return out;
}

//Adiciona uma carteira a uma corretora com cliente
int add_cliente(Corretora* corretora, Carteira* cliente){

    if(!corretora || !cliente){
        return -1;
    }

    //Duplica o tamanho da array de clientes caso esteja cheia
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

//Remove um cliente de uma corretora e da shift a array para que nao fiquem valores perdidos no meio da array
//Remover uma carteira de uma corretora destroi a carteira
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

//Passa diretamente quantidade de acao da carteira vendedor para a carteida comprador, caso o vendedor tenha quantidade suficiente dessa acao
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