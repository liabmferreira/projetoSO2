#include "PedidoTransacao.h"
#include <stdlib.h>
#include <stdio.h>

PedidoTransacao* create_pedido(int id, Carteira* comprador, unsigned int quantidade, float preco){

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

    pedido->id = id;
    pedido->comprador = comprador;
    pedido->quantidade = quantidade;
    pedido->preco = preco;

    return pedido;
}

int destroy_pedido(PedidoTransacao* pedido){
    if(!pedido){
        return -1;
    }

    free(pedido);
    return 0;
}

int print_pedido(PedidoTransacao* pedido){
    if(!pedido){
        return -1;
    }

    printf("ID:%i Maker:%s quant:%i preco:%f\n", pedido->id, pedido->comprador->dono, pedido->quantidade, pedido->preco);
}

int realizar_compra(Acao* acao, PedidoTransacao* pedidoCompra, PedidoTransacao* pedidoVenda){

    if(!pedidoCompra || !pedidoVenda || !acao){
        return -1;
    }

   unsigned int qtdTransacao = pedidoCompra->quantidade;

    if (pedidoVenda->quantidade < qtdTransacao) {
        qtdTransacao = pedidoVenda->quantidade;
    }


    if (pedidoVenda->preco > 0) {
        unsigned int maxComSaldo = (unsigned int)(pedidoCompra->comprador->dinheiro / pedidoVenda->preco);
        if (maxComSaldo < qtdTransacao) {
            qtdTransacao = maxComSaldo;
        }
    }

    pedidoCompra->quantidade -= qtdTransacao;
    pedidoVenda->quantidade -= qtdTransacao;

    float valorTotal = qtdTransacao * pedidoVenda->preco;
    pedidoCompra->comprador->dinheiro -= valorTotal;
    pedidoVenda->comprador->dinheiro += valorTotal;

    add_acao(pedidoCompra->comprador, acao, qtdTransacao);
    remove_acao(pedidoVenda->comprador, acao->id, qtdTransacao);

    return 0;
}
