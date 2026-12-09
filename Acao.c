#include "Acao.h"
#include "Carteira.h"
#include "PedidoTransacao.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

//Troca o nome de uma acao, como altera memória partilhada tem de bloquear threads
int troca_nome_acao(Acao* acao, const char* nome){
    if(!acao){
        return -1;
    }

    pthread_mutex_lock(&acao->mutex);

    char* newNome = (char*)realloc(acao->nome ,(strlen(nome) + 1) * sizeof(char));

    if(!newNome){
        pthread_mutex_unlock(&acao->mutex);
        return -1;
    }

    strcpy(acao->nome, nome);

    pthread_mutex_unlock(&acao->mutex);

    return 0;
}

Acao* create_acao(const char* nome){

    Acao* acao = (Acao*)malloc(sizeof(Acao));

    if(!acao){
        return NULL;
    }

    char* acaoNome = (char*)malloc((strlen(nome) + 1) * sizeof(char));

    if(!acaoNome){
        free(acao);
        return NULL;
    }

    acao->nome = acaoNome;
    strcpy(acao->nome, nome);

    OrderBook* orderBook = create_orderBook();
    if(!orderBook){
        free(acao->nome);
        free(acao);
        return NULL;
    }

    pthread_mutex_init(&acao->mutex, NULL);

    acao->orderBook = orderBook;
    return acao;
}

int destroy_acao(Acao* acao){

    if(!acao){
        return -1;
    }

    pthread_mutex_destroy(&acao->mutex);

    destroy_orderBook(acao->orderBook);
    
    free(acao->nome);
    free(acao);

    return 0;
}

//Imprime a informação de uma ação e o que está contido no seu order book
int print_acao(Acao* acao){
    if(!acao){
        return -1;
    }

    printf("%s\n", acao->nome);

    printf("--- PEDIDOS VENDA ---\n");
    for (size_t i = 0; i < acao->orderBook->nPedidosVenda; i++)
    {
        print_pedido(acao->orderBook->pedidosVenda[i]);
    }
    printf("--- PEDIDOS COMPRA ---\n");
    for (size_t i = 0; i < acao->orderBook->nPedidosCompra; i++)
    {
        print_pedido(acao->orderBook->pedidosCompra[i]);
    }
    
    return 0;
}

/*--------------------------------------------------------------------------------*/

//Cria uma copia de uma acao para ser guardada numa carteira
//Como aponta para a estrutura original da acao tem sempre a mesma informacao que a acao original
acao_instance* instance_acao(Acao* acao, unsigned int quantidade){

    if(!acao){
        return NULL;
    }

    if(quantidade == 0){
        return NULL;
    }

    acao_instance* instance = (acao_instance*)malloc(sizeof(acao_instance));
    if(!instance){
        return NULL;
    }

    instance->acao = acao;
    instance->quantidade = quantidade;
    return instance;
}

//Destroi a copia da acao sem destruir a estrutura que contem informacao sobre a acao
int destroy_acao_instance(acao_instance* instance){
    if(!instance){
        return -1;
    }

    free(instance);
    return 0;
}

/*--------------------------------------------------------------------------------*/

//Cria um orderbook (chamado quando se cria uma acao nova) para guardar a informacao referente a orders de cada funcao
OrderBook* create_orderBook(){

     OrderBook* orderBook = (OrderBook*)malloc(sizeof(OrderBook));
    if(!orderBook){
        return NULL;
    }

    PedidoTransacao** listaPedidosCompra = (PedidoTransacao**)malloc(sizeof(PedidoTransacao*) * CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO);
    if(!listaPedidosCompra){
        free(orderBook);
        return NULL;
    }

    PedidoTransacao** listaPedidosVenda = (PedidoTransacao**)malloc(sizeof(PedidoTransacao*) * CAPACIDADE_INICIAL_PEDIDOS_TRANSACAO);
    if(!listaPedidosVenda){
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

    for (size_t i = 0; i < orderBook->nPedidosVenda; i++)
    {
       destroy_pedido(orderBook->pedidosVenda[i]);
    }
    free(orderBook->pedidosVenda);

    for (size_t i = 0; i < orderBook->nPedidosCompra; i++)
    {
       destroy_pedido(orderBook->pedidosCompra[i]);
    }
    free(orderBook->pedidosCompra);
    
    free(orderBook);
    return 0;
}

//Permite adicionar um pedido de venda de forma a que a lista de pedidos de venda fique sempre organizada do mais barato para o mais caro
int add_pedido_venda(Acao* acao, Carteira* vendedor, unsigned int quantidade, float preco){

    if(!acao || !vendedor){
        return -1;
    }

    if(!find_acao(vendedor, acao)){
        return -1;
    }

    if(find_acao(vendedor, acao)->quantidade < quantidade){
        return -1;
    }

    pthread_mutex_lock(&acao->mutex);

    //Duplica o tamanho da array de pedidos de venda caso esteja cheia
    if(acao->orderBook->nPedidosVenda == acao->orderBook->capacidadePedidosVenda){
        PedidoTransacao** newPedidosVenda = (PedidoTransacao**)realloc(acao->orderBook->pedidosVenda, acao->orderBook->capacidadePedidosVenda * 2 * sizeof(PedidoTransacao*));
        if(!newPedidosVenda){
            pthread_mutex_unlock(&acao->mutex);
            return -1;
        }
        acao->orderBook->pedidosVenda = newPedidosVenda;
        acao->orderBook->capacidadePedidosVenda *= 2;
    }

    //Cria o pedido em memoria e retorna erro se nao for possivel criar
    PedidoTransacao* pedido = create_pedido(vendedor, quantidade, preco);
    if(!pedido){
        pthread_mutex_unlock(&acao->mutex);
        return -1;
    }

    //Descobre qual o index em que o pedido deve ser introduzido para que a lista fique organizada por preço crescente
    unsigned int index = 0; 
    for (size_t i = 0; i < acao->orderBook->nPedidosVenda; i++)
    {
        if(preco < acao->orderBook->pedidosVenda[i]->preco){
            break;
        }
        index++;
    }

    //Da shift a array para a direita (do fim para o inicio) para caber o novo valor
    if(acao->orderBook->nPedidosVenda != 0){
        for (size_t i = acao->orderBook->nPedidosVenda; i > index; i--)
        {
            acao->orderBook->pedidosVenda[i] = acao->orderBook->pedidosVenda[i - 1];
        }
    }

    //Define o pedido e incrementa o numero de nPedidos
    acao->orderBook->pedidosVenda[index] = pedido;
    acao->orderBook->nPedidosVenda++;
    pthread_mutex_unlock(&acao->mutex);
    return 0;
}

int remove_pedido_venda(Acao* acao, PedidoTransacao* pedidoVenda){
    if(!acao || !pedidoVenda){
        return -1;
    }

    pthread_mutex_lock(&acao->mutex);

    for (size_t i = 0; i < acao->orderBook->nPedidosVenda; i++)
    {
        if(acao->orderBook->pedidosVenda[i] == pedidoVenda){
            //Da shift aos elemetos da array para a esquerda a comecar no elemento removido, assim a array nao fica com valores perdidos no meio
            for (size_t w = i; w < acao->orderBook->nPedidosVenda - 1; w++)         {
                acao->orderBook->pedidosVenda[w] = acao->orderBook->pedidosVenda[w + 1];
            }
            acao->orderBook->nPedidosVenda--;
            pthread_mutex_unlock(&acao->mutex);
            return 0;
        }
    }
    
    pthread_mutex_unlock(&acao->mutex);
    return -1;
}

//Permite adicionar um pedido de compra de forma a que a lista de pedidos de compra fique sempre organizada por ordem de chegada
int add_pedido_compra(Acao* acao, Carteira* comprador, unsigned int quantidade, float preco){
    if(!acao || !comprador){
        return -1;
    }

    pthread_mutex_lock(&acao->mutex);

    //Duplica o tamanho da array caso não exista mais espaço disponivel
    if(acao->orderBook->nPedidosCompra == acao->orderBook->capacidadePedidosCompra){
        PedidoTransacao** newPedidosCompra = (PedidoTransacao**)realloc(acao->orderBook->pedidosCompra, acao->orderBook->capacidadePedidosCompra * 2 * sizeof(PedidoTransacao*));
        if(!newPedidosCompra){
            pthread_mutex_unlock(&acao->mutex);
            return -1;
        }
        acao->orderBook->pedidosCompra = newPedidosCompra;
        acao->orderBook->capacidadePedidosCompra *= 2;
    }

    //Cria o pedido em memoria e retorna erro se nao for possivel criar
    PedidoTransacao* pedido = create_pedido(comprador, quantidade, preco);
    if(!pedido){
        pthread_mutex_unlock(&acao->mutex);
        return -1;
    }


    //Define o pedido e incrementa o numero de nPedidos
    acao->orderBook->pedidosCompra[acao->orderBook->nPedidosCompra] = pedido;
    acao->orderBook->nPedidosCompra++;
    pthread_mutex_unlock(&acao->mutex);
    return 0;
}

int remove_pedido_compra(Acao* acao, PedidoTransacao* pedidoCompra){

    if(!acao){
        return -1;
    }

    pthread_mutex_lock(&acao->mutex);

    for (size_t i = 0; i < acao->orderBook->nPedidosCompra; i++)
    {
        if(acao->orderBook->pedidosCompra[i] == pedidoCompra){

            //Da shift aos elemetos da array para a esquerda a comecar no elemento removido, assim a array nao fica com valores perdidos no meio
            for (size_t w = i; w < acao->orderBook->nPedidosCompra - 1; w++)         {
                acao->orderBook->pedidosCompra[w] = acao->orderBook->pedidosCompra[w + 1];
            }
            acao->orderBook->nPedidosCompra--;
            pthread_mutex_unlock(&acao->mutex);
            return 0;
        }
    }
    
    pthread_mutex_unlock(&acao->mutex);
    return -1;
}
