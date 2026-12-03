#include "Acao.h"
#include <stdlib.h>

int troca_preco_acao(Acao* acao, float preco){
    if(!acao){
        return -1;
    }

    acao->preco = preco;
    return 0;
}

int troca_nome_acao(Acao* acao, char nome[256]){
    if(!acao){
        return -1;
    }

    unsigned char i = 0;
    while (nome[i] != '\0')
    {
        acao->nome[i] = nome[i];
        i++;
    }
    
    return 0;
}

Acao* create_acao(int id, char nome[256], float preco){

    Acao* acao = (Acao*)malloc(sizeof(Acao));

    if(acao == NULL){
        return NULL;
    }

    acao->id = id;
    
    unsigned char i = 0;
    while(nome[i] != '\0'){
        acao->nome[i] = nome[i];
        i++;
    }
    
    acao->preco = preco;

    return acao;
}

int destroy_acao(Acao* acao){

    if(!acao){
        return -1;
    }

    free(acao);

    return 0;
}

acao_instance* instance_acao(Acao* acao, unsigned int quantidade){

    if(!acao){
        return NULL;
    }

    acao_instance* instance = (acao_instance*)malloc(sizeof(acao_instance));
    if(instance == NULL){
        return NULL;
    }

    instance->acao = acao;
    instance->quantidade = quantidade;
    return instance;
}

int destroy_acao_instance(acao_instance* instance){
    if(!instance){
        return -1;
    }
    free(instance);
    return 0;
}