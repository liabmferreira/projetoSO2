#include "Carteira.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


Carteira* create_carteira(const char* dono, const char* corretora){

    Carteira* carteira = (Carteira*)malloc(sizeof(Carteira));

    if(!carteira){
        return NULL;
    }

    acao_instance** acoes = (acao_instance**)malloc(sizeof(acao_instance*) * CAPACIDADE_INICIAL_CARTEIRA);

    if(!acoes){
        free(carteira);
        return NULL;
    }

    char* donoCarteira = (char*)malloc((strlen(dono) + 1) * sizeof(char));
    if(!donoCarteira){
        free(acoes);
        free(carteira);
        return NULL;
    }

    if(corretora){
        char* corretoraCarteira = (char*)malloc((strlen(corretora) + 1) * sizeof(char));
        if(!donoCarteira){
            free(carteira->corretora);
            free(carteira->acoes);
            free(carteira);
            return NULL;
        }
        carteira->corretora = corretoraCarteira;
        strcpy(carteira->corretora, corretora);
    }
    else{
        carteira->corretora = NULL;
    }

    carteira->dono = donoCarteira;
    strcpy(carteira->dono, dono);
 
    pthread_mutex_init(&carteira->mutex, NULL);
    carteira->ativa = 1;
    carteira->nAcoes = 0;
    carteira->capacidade = CAPACIDADE_INICIAL_CARTEIRA;
    carteira->dinheiro = DINHEIRO_INICIAL_CARTEIRA;
    carteira->acoes = acoes;

    return carteira;
}

int destroy_carteira(Carteira* carteira){

    if(!carteira){
        return -1;
    }

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        destroy_acao_instance(carteira->acoes[i]);
    }

    pthread_mutex_destroy(&carteira->mutex);
    free(carteira->acoes);
    free(carteira->dono);
    free(carteira);

    return 0;
}

//Imprime a informacao sobre uma carteira e a lista de copias de acoes que possui
int print_carteira(Carteira* carteira){
    if(!carteira){
        return -1;
    }

    printf("--- %s %f$ ---\n", carteira->dono, carteira->dinheiro);
    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        printf("%s %i\n", carteira->acoes[i]->acao->nome, carteira->acoes[i]->quantidade);
    }

    return 0;
}

int trocar_dono_carteira(Carteira* carteira, const char* dono){
    if(!carteira){
        return -1;
    }

    char* newDono = (char*)realloc(carteira->dono, (strlen(dono) + 1) * sizeof(char));
    if(!newDono){
        return -1;
    }
    carteira->dono = newDono;
    
    strcpy(carteira->dono, dono);

    return 0;
}

//Adiciona uma copia de acao com a quantidade especificada
int add_acao(Carteira* carteira, Acao* acao, unsigned int quantidade){

    if(!carteira || !acao){
        return -1;
    }

    pthread_mutex_lock(&carteira->mutex);

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        if(carteira->acoes[i]->acao == acao){
            carteira->acoes[i]->quantidade += quantidade;
            pthread_mutex_unlock(&carteira->mutex);
            return 0;
        }
    } 

    acao_instance* instance = instance_acao(acao, quantidade);
    if(!instance){
        pthread_mutex_unlock(&carteira->mutex);
        return -1;
    }

    if(carteira->nAcoes == carteira->capacidade){
        acao_instance** newAcoes = (acao_instance**)realloc(carteira->acoes, carteira->capacidade * 2 * sizeof(acao_instance*));

        if(!newAcoes){
            destroy_acao_instance(instance);
            pthread_mutex_unlock(&carteira->mutex);
            return -1;
        }

        carteira->acoes = newAcoes;
        carteira->capacidade *= 2;
    }

    carteira->acoes[carteira->nAcoes] = instance;
    carteira->nAcoes++;

    pthread_mutex_unlock(&carteira->mutex);
    return 0;
}

//Remove a quantidade especificada da copia da acao presente na carteira
//Se o valor a remover for maior que a quantidade que a carteira possui, a copis da acao é removida da lista de cópia de acao
//Para remover sempre a acao posso passar quantidade -1, como a quantidade é unsigned -1 resulta no valor maximo de unsigned int, que automaticamente elimina a acao da lista
int remove_acao(Carteira* carteira, Acao* acao, unsigned int quantidade){

    if(!carteira){
        return -1;
    }

    pthread_mutex_lock(&carteira->mutex);

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        if(carteira->acoes[i]->acao == acao){

            //Remove a quantidade especificada caso o utilizador continue com quantidade positiva de acoes no fim da remocao
            if(carteira->acoes[i]->quantidade > quantidade){
                carteira->acoes[i]->quantidade -= quantidade;
                pthread_mutex_unlock(&carteira->mutex);
                return 0;
            }

            //Apaga a copia de acao da lista e da shift a lista de copias de acoes para que nao fiquem valores perdidos no meio da array
            destroy_acao_instance(carteira->acoes[i]);
            for (size_t w = i; w < carteira->nAcoes - 1; w++)
            {
                carteira->acoes[w] = carteira->acoes[w+1];
            }
            carteira->nAcoes--;
            pthread_mutex_unlock(&carteira->mutex);
            return 0;      
        }
    }
    
    return -1;
}

acao_instance* find_acao(Carteira* carteira, Acao* acao){
    if(!carteira || !acao){
        return NULL;
    }

    for (size_t i = 0; i < carteira->nAcoes; i++)
    {
        if(carteira->acoes[i]->acao == acao){
            return carteira->acoes[i];
        }
    }
    
    return NULL;
}

void *main_loop_trader(void* args){

    DadosThreadTrader* dados = (DadosThreadTrader*)args;

    printf("%s a correr\n", dados->carteira->dono);

    for (size_t i = 0; i <  dados->nAcoes; i++)
    {
       unsigned char operacao = i % 2;

       switch (operacao)
       {    
            case 0:
                int acaoCompra = rand() % dados->mercado->nAcoesDisponiveis;
                int quantidadeCompra = (rand() % 19) + 1;
                float precoCompra = (rand() % 29) + 1;

                add_pedido_compra(dados->mercado->acoeesDisponiveis[acaoCompra], dados->carteira, quantidadeCompra, precoCompra); 
                break;
            case 1:
                if(dados->carteira->nAcoes == 0){
                    break;
                }
                int acaoVenda = rand() % dados->carteira->nAcoes;
                int quantidadeVenda = (rand() % 19) + 1;
                float precoVenda = (rand() % 29) + 1;

                add_pedido_venda(dados->carteira->acoes[acaoVenda]->acao, dados->carteira, quantidadeVenda, precoVenda); 
                break;
       }
    }  
    
    dados->carteira->ativa = 0;
    return 0;
}