#ifndef ACAO_H
#define ACAO_H

#include <pthread.h>

#define CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO 2

//Forward declarations para evitar erros com include
typedef struct Carteira Carteira;
typedef struct PedidoTransacao PedidoTransacao;

//Estrutura responsavel por manter os pedidos de compra e venda de cada acao
typedef struct OrderBook{
    PedidoTransacao** pedidosCompra;
    unsigned int nPedidosCompra;
    unsigned int capacidadePedidosCompra;

    PedidoTransacao** pedidosVenda;
    unsigned int nPedidosVenda;
    unsigned int capacidadePedidosVenda;

} OrderBook;

//Estrutura responsavel por guardar a informacao de uma acao
//Para mudar a informacao de uma acao basta mudar o que está contido nesta estrutura, visto que todas as copias apontam para a mesma informacao
typedef struct Acao{
    int id;
    char* nome;
    OrderBook* orderBook;
    pthread_mutex_t mutex;
} Acao;

//Cópia de uma acao, aponta para a informacao de uma acao e possui uma quantidade
typedef struct acao_instance{
    Acao* acao;
    unsigned int quantidade;

} acao_instance;

/*------------------- Funcoes de criar acoes novas -------------------*/

Acao* create_acao(int id, const char* nome);
int destroy_acao(Acao* acao);
int troca_nome_acao(Acao* acao, const char* nome);
int print_acao(Acao* acao);

/*--- Funcoes de criar copias de acoes para guardar nas carteiras ---*/

acao_instance* instance_acao(Acao* acao, unsigned int quantidade);
int destroy_acao_instance(acao_instance* instance);

/*------- Funcoes referentes a gestao de order books de acoes -------*/

OrderBook* create_orderBook();
int destroy_orderBook(OrderBook* orderBook);

int add_pedido_venda(Acao* acao, int id, Carteira* vendedor, unsigned int quantidade, float preco);
int remove_pedido_venda(Acao* acao, int id);

int add_pedido_compra(Acao* acao, int id, Carteira* comprador, unsigned int quantidade, float preco);
int remove_pedido_compra(Acao* acao, int id);
#endif