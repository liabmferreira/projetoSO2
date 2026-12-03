#include "PedidoTransacao.h"
#include <stdlib.h>

int realizar_pedido(PedidoTransacao* pedido, Carteira* vendedor){

    if(!pedido){
        return -1;
    }

    acao_instance* acaoVendedor = find_acao(vendedor, pedido->acaoId);

    //Verifica se o vendedor tem a ação
    if(acaoVendedor == NULL){
        return -1;
    }

    //Verifica se o vendedor tem acoes que chegue
    if(acaoVendedor->quantidade < pedido->quantidade){
        return -1;
    }

    //Verifica se o comprador tem dinheiro
    if(acaoVendedor->acao->preco * pedido->quantidade > pedido->comprador->dinheiro){
        return -1;
    }

    remove_acao(vendedor, pedido->acaoId, pedido->quantidade);
    add_acao(pedido->comprador, acaoVendedor->acao, pedido->quantidade);

    pedido->comprador->dinheiro -= pedido->quantidade * acaoVendedor->acao->preco;
    vendedor->dinheiro += pedido->quantidade * acaoVendedor->acao->preco;

    destroy_pedido(pedido);

    return 0;
}

PedidoTransacao* create_pedido(Carteira* comprador, unsigned int acaoId, int quantidade){

    if(!comprador){
        return NULL;
    }

    if(quantidade == 0){
        return NULL;
    }

    PedidoTransacao* pedido = (PedidoTransacao*)malloc(sizeof(PedidoTransacao));

    if(pedido == NULL){
        return NULL;
    }

    pedido->comprador = comprador;
    pedido->acaoId = acaoId;
    pedido->quantidade = quantidade;

    return pedido;
}

int destroy_pedido(PedidoTransacao* pedido){
    if(!pedido){
        return -1;
    }

    free(pedido);
    return 0;
}
