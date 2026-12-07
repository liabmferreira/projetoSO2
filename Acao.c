#include "Acao.h"
#include "Carteira.h"
#include "PedidoTransacao.h"
#include <stdlib.h>
#include <string.h>

int troca_nome_acao(Acao* acao, const char* nome){
    if(!acao){
        return -1;
    }

    pthread_mutex_lock(&acao->mutex);

    char* newNome = (char*)realloc(acao->nome ,strlen(nome) * sizeof(char));

    if(newNome == NULL){
        return -1;
    }

    strcpy(acao->nome, nome);

    pthread_mutex_unlock(&acao->mutex);

    return 0;
}

Acao* create_acao(int id, const char* nome){

    Acao* acao = (Acao*)malloc(sizeof(Acao));

    if(acao == NULL){
        return NULL;
    }

    char* acaoNome = (char*)malloc(strlen(nome) * sizeof(char));

    if(acaoNome == NULL){
        free(acao);
        return NULL;
    }

    acao->nome = acaoNome;
    strcpy(acao->nome, nome);

    OrderBook* orderBook = create_orderBook();
    if(orderBook == NULL){
        free(acao->nome);
        free(acao);
        return NULL;
    }

    pthread_mutex_init(&acao->mutex, NULL);

    acao->id = id;
    acao->orderBook = orderBook;
    return acao;
}

int destroy_acao(Acao* acao){

    if(!acao){
        return -1;
    }

    pthread_mutex_destroy(&acao->mutex);
    free(acao->nome);
    free(acao);

    return 0;
}

/*--------------------------------------------------------------------------------*/

acao_instance* instance_acao(Acao* acao, unsigned int quantidade){

    if(!acao){
        return NULL;
    }

    if(quantidade == 0){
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

/*--------------------------------------------------------------------------------*/

OrderBook* create_orderBook(){

     OrderBook* orderBook = (OrderBook*)malloc(sizeof(OrderBook));
    if(orderBook == NULL){
        return NULL;
    }

    PedidoTransacao** listaPedidosCompra = (PedidoTransacao**)malloc(sizeof(PedidoTransacao*) * CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO);
    if(listaPedidosCompra == NULL){
        free(orderBook);
        return NULL;
    }

    PedidoTransacao** listaPedidosVenda = (PedidoTransacao**)malloc(sizeof(PedidoTransacao*) * CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO);
    if(listaPedidosVenda == NULL){
        free(orderBook);
        free(listaPedidosCompra);
        return NULL;
    }

    orderBook->pedidosCompra = listaPedidosCompra;
    orderBook->pedidosVenda = listaPedidosVenda;
    orderBook->nPedidosCompra = 0;
    orderBook->nPedidosVenda = 0;
    orderBook->capacidadePedidosCompra = CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO;
    orderBook->capacidadePedidosVenda = CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO;

    return orderBook;
}

int destroy_orderBook(OrderBook* orderBook){
    if(!orderBook){
        return -1;
    }

    free(orderBook->pedidosCompra);
    free(orderBook->pedidosVenda);
    free(orderBook);
    return 0;
}

int add_pedido_venda(Acao* acao, int id, Carteira* vendedor, unsigned int quantidade, float preco){
    if(!acao || !vendedor){
        return -1;
    }

    if(acao->orderBook->nPedidosVenda == acao->orderBook->capacidadePedidosVenda){
        PedidoTransacao** newPedidosVenda = (PedidoTransacao**)realloc(acao->orderBook->pedidosVenda, acao->orderBook->capacidadePedidosVenda * 2 * sizeof(PedidoTransacao*));
        if(newPedidosVenda == NULL){
            return -1;
        }
        acao->orderBook->capacidadePedidosVenda *= 2;
    }

    PedidoTransacao* pedido = create_pedido(id, vendedor, quantidade, preco);
    if(pedido == NULL){
        return -1;
    }

    acao->orderBook->pedidosVenda[acao->orderBook->nPedidosVenda] = pedido;
    acao->orderBook->pedidosVenda++;
    return 0;
}

int remove_pedido_venda(Acao* acao, int id){
    if(!acao){
        return -1;
    }

    for (size_t i = 0; i < acao->orderBook->nPedidosVenda; i++)
    {
        if(acao->orderBook->pedidosVenda[i]->id == id){
            for (size_t w = i; w < acao->orderBook->nPedidosVenda - 1; w++)         {
                acao->orderBook->pedidosVenda[w] = acao->orderBook->pedidosVenda[w + 1];
            }
            acao->orderBook->nPedidosVenda--;
            return 0;
        }
    }
    
    return -1;
}

int add_pedido_compra(Acao* acao, int id, Carteira* comprador, unsigned int quantidade, float preco){
    if(!acao || !comprador){
        return -1;
    }

    if(acao->orderBook->nPedidosCompra == acao->orderBook->capacidadePedidosCompra){
        PedidoTransacao** newPedidosCompra = (PedidoTransacao**)realloc(acao->orderBook->pedidosCompra, acao->orderBook->capacidadePedidosCompra * 2 * sizeof(PedidoTransacao*));
        if(newPedidosCompra == NULL){
            return -1;
        }
        acao->orderBook->capacidadePedidosCompra *= 2;
    }

    PedidoTransacao* pedido = create_pedido(id, comprador, quantidade, preco);
    if(pedido == NULL){
        return -1;
    }

    acao->orderBook->pedidosCompra[acao->orderBook->nPedidosCompra] = pedido;
    acao->orderBook->nPedidosCompra++;
    return 0;
}

int remove_pedido_compra(Acao* acao, int id){

    if(!acao){
        return -1;
    }

    for (size_t i = 0; i < acao->orderBook->nPedidosCompra; i++)
    {
        if(acao->orderBook->pedidosCompra[i]->id == id){
            for (size_t w = i; w < acao->orderBook->nPedidosCompra - 1; w++)         {
                acao->orderBook->pedidosCompra[w] = acao->orderBook->pedidosCompra[w + 1];
            }
            acao->orderBook->nPedidosCompra--;
            return 0;
        }
    }
    
    return -1;
}

int destroy_order_book(OrderBook* orderBook){
    if(!orderBook){
        return -1;
    }

    free(orderBook->pedidosCompra);
    free(orderBook->pedidosVenda);
    return 0;
}