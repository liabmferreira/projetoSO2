#include "Acao.h"
#include "Carteira.h"
#include "ClearingHouse.h"
#include "PedidoTransacao.h"
#include <stdlib.h>
#include <stdio.h>

ClearingHouse* create_mercado(){

    ClearingHouse* mercado = (ClearingHouse*)malloc(sizeof(ClearingHouse));

    if(!mercado){
        return NULL;
    }

    Carteira** lista_investidores = (Carteira**)malloc(sizeof(Carteira*) * CAPACIDADE_INICIAL_INVESTIDORES);

    if(!lista_investidores){
        free(mercado);
        return NULL;
    }

    Acao** lista_acoes = (Acao**)malloc(sizeof(Acao*) * CAPACIDADE_ACOES_DISPONIVEIS);

    if(!lista_acoes){
        free(mercado);
        free(lista_investidores);
        return NULL;
    }

    mercado->nAcoesDisponiveis = 0;
    mercado->capacidadeAcoes = CAPACIDADE_ACOES_DISPONIVEIS;

    mercado->nInvestidores = 0;
    mercado->capacidadeInvestidoes = CAPACIDADE_INICIAL_INVESTIDORES;

    mercado->investidores = lista_investidores;
    mercado->acoeesDisponiveis = lista_acoes;

    return mercado;
}

//Destruir um mercado destroi tudo o que foi associado a esse mercado
//O mercado é feito para ser usado apenas 1
int destroy_mercado(ClearingHouse* mercado){
    
    if(!mercado){
        return -1;
    }
    

    for (size_t i = 0; i < mercado->nInvestidores; i++)
    {
        destroy_carteira(mercado->investidores[i]);
    }
    
    free(mercado->investidores);

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        destroy_acao(mercado->acoeesDisponiveis[i]);
    }
    
    free(mercado->acoeesDisponiveis);

    free(mercado);
    return 0;
}


int add_new_investidor(ClearingHouse* mercado, const char* dono, const char* corretora){
    if(!mercado){
        return -1;
    }

    Carteira* investidor = create_carteira(dono, corretora);
    if(!investidor){
        return -1;
    }

    int out = add_investidor(mercado, investidor);
    return out;
}

int add_investidor(ClearingHouse* mercado, Carteira* investidor){
    if(!investidor || !mercado){
        return -1;
    }

    if(mercado->nInvestidores == mercado->capacidadeInvestidoes){
        Carteira** newInvestidores = (Carteira**)realloc(mercado->investidores, sizeof(Carteira*) * mercado->capacidadeInvestidoes * 2);

        if(!newInvestidores){
            return -1;
        }

        mercado->capacidadeInvestidoes *= 2;
        mercado->investidores = newInvestidores;
    }

    mercado->investidores[mercado->nInvestidores] = investidor;
    mercado->nInvestidores++;

    return 0;
}

int remove_investidor(ClearingHouse* mercado, Carteira* investidor){
    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nInvestidores; i++)
    {
        if(mercado->investidores[i] == investidor){
            destroy_carteira(mercado->investidores[i]);
            for (size_t w = i; w < mercado->nInvestidores - 1; w++)
            {
                mercado->investidores[w] = mercado->investidores[w + 1];
            }
            mercado->nInvestidores--;
            return 0;            
        }
    }
    
    return -1;
}

int add_new_acao_disponivel(ClearingHouse* mercado, const char* nome){
    if(!mercado){
        return -1;
    }

    Acao* acao = create_acao(nome);
    if(!acao){
        return -1;
    }

    int out = add_acao_disponivel(mercado, acao);
    return out;
}

int add_acao_disponivel(ClearingHouse* mercado, Acao* acao){

    if(!acao || !mercado){
        return -1;
    }

    //Duplica o tamanho da array caso ela esteja cheia
    if(mercado->nAcoesDisponiveis == mercado->capacidadeAcoes){
        Acao** newAcoesDisponiveis = (Acao**)realloc(mercado->acoeesDisponiveis, sizeof(Acao*) * mercado->capacidadeAcoes * 2);
        if(!newAcoesDisponiveis){
            return -1;
        }

        mercado->acoeesDisponiveis = newAcoesDisponiveis;
        mercado->capacidadeAcoes*=2;
    }

    //Caso a acao nao exista na lista cria uma nova copia dessa acao com a quantidade pedida e adiciona a lista
    mercado->acoeesDisponiveis[mercado->nAcoesDisponiveis] = acao;
    mercado->nAcoesDisponiveis++;  

    return 0;
}

int remove_acao_disponivel(ClearingHouse* mercado, Acao* acao){
    if(!acao || !mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        if(mercado->acoeesDisponiveis[i] == acao){


            //A acao é removida da lista e da shift a array para nao sobrarem valores perdidos
            destroy_acao(mercado->acoeesDisponiveis[i]);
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

//Funcao usada para verificar se existem correspondencias entre os pedidos de ccompra e venda de cada acao, se existirem devem ser efetuadas as trocas
int efetuar_transacoes(ClearingHouse* mercado){
    if(!mercado){
        return -1;
    }


    for (size_t a = 0; a < mercado->nAcoesDisponiveis; a++)
    {
        Acao* acao = mercado->acoeesDisponiveis[a];
        OrderBook* orderBook = acao->orderBook;

        for (size_t c = 0; c < orderBook->nPedidosCompra; c++)
        {
            PedidoTransacao* pedidoCompra = orderBook->pedidosCompra[c];

            for (size_t v = 0; v < orderBook->nPedidosVenda; v++)
            {
                PedidoTransacao* pedidoVenda = orderBook->pedidosVenda[v];

                //Passa para o proximo pedido de compra caso chegue a vendas demasiado caras
                if(pedidoVenda->preco > pedidoCompra->preco){
                    break;
                }

                realizar_compra(acao, pedidoCompra, pedidoVenda);

                //Remove o pedido de venda do order book se ele ficou completo
                if(pedidoVenda->quantidade == 0){
                    remove_pedido_venda(acao, pedidoVenda);
                }

                //Passa para o proximo pedido de compra caso o pedido de compra esteja concluido e remove o pedido da lista de pedidos de compra
                if(pedidoCompra->quantidade == 0){
                    remove_pedido_compra(acao, pedidoCompra);
                    break;
                }                
            }         
        }    
    } 
    
    return 0;
}

void *main_loop_mercado(void* args){

    ClearingHouse* clearingHouse = (ClearingHouse*)args;

    char todosInativos = 1;
    while (todosInativos)
    {
        for (size_t i = 0; i < clearingHouse->nInvestidores; i++)
        {
            if(clearingHouse->investidores[i]->ativa == 1){
                todosInativos = 0;
            }
        }
        
        efetuar_transacoes((ClearingHouse*)args);
    }

    return 0;
}