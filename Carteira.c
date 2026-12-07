#include "Carteira.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Carteira* create_carteira(int id, const char* dono){

    Carteira* carteira = (Carteira*)malloc(sizeof(Carteira));

    if(carteira == NULL){
        return NULL;
    }

    acao_instance** acoes = (acao_instance**)malloc(sizeof(acao_instance*) * CAPACIDA_INICIAL_CARTEIRA);

    if(acoes == NULL){
        free(carteira);
        return NULL;
    }

    char* donoCarteira = (char*)malloc(strlen(dono) * sizeof(char));
    if(donoCarteira == NULL){
        free(carteira->acoes);
        free(carteira);
        return NULL;
    }
    carteira->dono = donoCarteira;
    strcpy(carteira->dono, dono);

    carteira->id = id; 
    carteira->nAcoes = 0;
    carteira->capacidade = CAPACIDA_INICIAL_CARTEIRA;
    carteira->dinheiro = 0;
    carteira->acoes = acoes;

    return carteira;
}

int destroy_carteira(Carteira* carteira){

    if(!carteira){
        return -1;
    }

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        free(carteira->acoes[i]);
    }
    free(carteira->acoes);
    free(carteira->dono);
    free(carteira);

    return 0;
}

int print_carteira(Carteira* carteira){
    if(!carteira){
        return -1;
    }

    printf("--- ID:%i %s ---\n", carteira->id, carteira->dono);
    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        printf("ID: %i %s %i\n", carteira->acoes[i]->acao->id, carteira->acoes[i]->acao->nome, carteira->acoes[i]->quantidade);
    }

    return 0;
}

int trocar_dono_carteira(Carteira* carteira, const char* dono){
    if(!carteira){
        return -1;
    }

    char* newDono = (char*)realloc(carteira->dono, strlen(dono) * sizeof(char));
    if(newDono == NULL){
        return -1;
    }
    carteira->dono = newDono;
    
    strcpy(carteira->dono, dono);

    return 0;
}

int add_acao(Carteira* carteira, Acao* acao, unsigned int quantidade){

    if(!carteira || !acao){
        return -1;
    }

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        if(carteira->acoes[i]->acao->id == acao->id){
            carteira->acoes[i]->quantidade += quantidade;
            return 0;
        }
    } 

    acao_instance* instance = instance_acao(acao, quantidade);
    if(instance == NULL){
        return -1;
    }

    if(carteira->nAcoes == carteira->capacidade){
        acao_instance** newAcoes = (acao_instance**)realloc(carteira->acoes, carteira->capacidade * 2 * sizeof(acao_instance*));

        if(newAcoes == NULL){
            destroy_acao_instance(instance);
            return -1;
        }

        carteira->acoes = newAcoes;
        carteira->capacidade *= 2;
    }

    carteira->acoes[carteira->nAcoes] = instance;
    carteira->nAcoes++;

    return 0;
}

//Para remover sempre a acao posso passar quantidade -1, que automaticamente elimina a acao da lista
int remove_acao(Carteira* carteira, int idAcao, unsigned int quantidade){

    if(!carteira){
        return -1;
    }

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        if(carteira->acoes[i]->acao->id == idAcao){

            if(carteira->acoes[i]->quantidade > quantidade){
                carteira->acoes[i]->quantidade -= quantidade;
                return 0;
            }

            destroy_acao_instance(carteira->acoes[i]);
            for (size_t w = i; w < carteira->nAcoes - 1; w++)
            {
                carteira->acoes[w] = carteira->acoes[w+1];
            }
            carteira->nAcoes--;
            return 0;      
        }
    }
    
    return -1;
}

acao_instance* find_acao(Carteira* carteira, int idAcao){

    if(!carteira){
        return NULL;
    }

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        if(carteira->acoes[i]->acao->id == idAcao){
            return carteira->acoes[i];
        }
    }

    return NULL;
}