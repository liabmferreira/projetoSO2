#ifndef PEDIDOTRANSACAO_H
#define PEDIDOTRANSACAO_H

#include "Carteira.h"

struct PedidoTransacao
{
    int id;
    float preco;
    Carteira* comprador;
    unsigned int quantidade;
};

PedidoTransacao* create_pedido(int id, Carteira* comprador, unsigned int quantidade, float preco);
int realizar_compra(Acao* acao, PedidoTransacao* pedidoCompra, PedidoTransacao* pedidoVenda);
int destroy_pedido(PedidoTransacao* pedido);
int print_pedido(PedidoTransacao* pedido);
#endif