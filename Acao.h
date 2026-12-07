#ifndef ACAO_H
#define ACAO_H

#include <pthread.h>

#define CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO 2

typedef struct Carteira Carteira;
typedef struct PedidoTransacao PedidoTransacao;

typedef struct OrderBook{
    PedidoTransacao** pedidosCompra;
    unsigned int nPedidosCompra;
    unsigned int capacidadePedidosCompra;

    PedidoTransacao** pedidosVenda;
    unsigned int nPedidosVenda;
    unsigned int capacidadePedidosVenda;

} OrderBook;

typedef struct Acao{
    int id;
    char* nome;
    OrderBook* orderBook;
    pthread_mutex_t mutex;
} Acao;

typedef struct acao_instance{
    Acao* acao;
    unsigned int quantidade;

} acao_instance;

/*--------------------------------------------------------------------*/

Acao* create_acao(int id, const char* nome);
int destroy_acao(Acao* acao);
int troca_nome_acao(Acao* acao, const char* nome);
int print_acao(Acao* acao);

/*--------------------------------------------------------------------*/

acao_instance* instance_acao(Acao* acao, unsigned int quantidade);
int destroy_acao_instance(acao_instance* instance);

/*--------------------------------------------------------------------*/

OrderBook* create_orderBook();
int destroy_orderBook(OrderBook* orderBook);

int add_pedido_venda(Acao* acao, int id, Carteira* vendedor, unsigned int quantidade, float preco);
int remove_pedido_venda(Acao* acao, int id);

int add_pedido_compra(Acao* acao, int id, Carteira* comprador, unsigned int quantidade, float preco);
int remove_pedido_compra(Acao* acao, int id);

int destroy_order_book(OrderBook* orderBook);
#endif