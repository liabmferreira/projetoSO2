#include "Acao.h"
#include "Carteira.h"
#include "Corretora.h"
#include "Mercado.h"
#include "PedidoTransacao.h"
#include <stdlib.h>
#include <stdio.h>

Mercado* create_mercado(){

    Mercado* mercado = (Mercado*)malloc(sizeof(Mercado));

    if(mercado == NULL){
        return NULL;
    }

    Corretora** lista_corretoras = (Corretora**)malloc(sizeof(Corretora*) * CAPACIDADE_INICIAL_CORRETORAS);

    if(lista_corretoras == NULL){
        free(mercado);
        return NULL;
    }

    Carteira** lista_investidores = (Carteira**)malloc(sizeof(Carteira*) * CAPACIDADE_INICIAL_INVESTIDORES);

    if(lista_investidores == NULL){
        free(mercado);
        free(lista_corretoras);
        return NULL;
    }

    Acao** lista_acoes = (Acao**)malloc(sizeof(Acao*) * CAPACIDADE_ACOES_DISPONIVEIS);

    if(lista_acoes == NULL){
        free(mercado);
        free(lista_corretoras);
        free(lista_investidores);
        return NULL;
    }

    mercado->nAcoesDisponiveis = 0;
    mercado->capacidadeAcoes = CAPACIDADE_ACOES_DISPONIVEIS;

    mercado->nInvestidoresAutonomos = 0;
    mercado->capacidadeInvestidoresAutonomos = CAPACIDADE_INICIAL_INVESTIDORES;

    mercado->nCorretoras = 0;
    mercado->capacidadeCorretoras = CAPACIDADE_INICIAL_CORRETORAS;

    mercado->corretoras = lista_corretoras;
    mercado->investidoresAutonomos = lista_investidores;
    mercado->acoeesDisponiveis = lista_acoes;

    return mercado;
}

//Destruir um mercado destroi tudo o que foi associado a esse mercado
//O mercado é feito para ser usado apenas 1
int destroy_mercado(Mercado* mercado){
    
    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nCorretoras; i++)
    {
        destroy_corretora(mercado->corretoras[i]);
    }    

    free(mercado->corretoras);
    

    for (size_t i = 0; i < mercado->nInvestidoresAutonomos; i++)
    {
        destroy_carteira(mercado->investidoresAutonomos[i]);
    }
    
    free(mercado->investidoresAutonomos);

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        destroy_acao(mercado->acoeesDisponiveis[i]);
    }
    
    free(mercado->acoeesDisponiveis);

    free(mercado);
    return 0;
}

//Cria uma nova corretora e adiciona-a diretamente ao mercado
int add_new_corretora(Mercado* mercado, int id, const char* nome){
    if(!mercado){
        return -1;
    }

    Corretora* corretora = create_corretora(id, nome);
    if(corretora == NULL){
        return -1;
    }

    int out = add_corretora(mercado, corretora);
    return out;
}

int add_corretora(Mercado* mercado, Corretora* corretora){

    if(!corretora || !mercado){
        return -1;
    }

    if(mercado->nCorretoras == mercado->capacidadeCorretoras){
        Corretora** newCorretoras = (Corretora**)realloc(mercado->corretoras, sizeof(Corretora*) * mercado->capacidadeCorretoras * 2);

        if(newCorretoras == NULL){
            return -1;
        }

        mercado->capacidadeCorretoras *= 2;
        mercado->corretoras = newCorretoras;
    }

    mercado->corretoras[mercado->nCorretoras] = corretora;
    mercado->nCorretoras++;

    return 0;
}

int remove_corretora(Mercado* mercado, int id){

    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nCorretoras; i++)
    {
        if(mercado->corretoras[i]->id == id){
            destroy_corretora(mercado->corretoras[i]);
            for (size_t w = i; w < mercado->nCorretoras - 1; w++)
            {
                mercado->corretoras[w] = mercado->corretoras[w + 1];
            }
            mercado->nCorretoras--;
            return 0;            
        }
    }
    
    return -1;
}

int add_new_investidor_autonomo(Mercado* mercado ,int id, const char* dono){
    if(!mercado){
        return -1;
    }

    Carteira* investidor = create_carteira(id, dono);
    if(investidor == NULL){
        return -1;
    }

    int out = add_investidor_autonomo(mercado, investidor);
    return out;
}

int add_investidor_autonomo(Mercado* mercado, Carteira* investidor){
    if(!investidor || !mercado){
        return -1;
    }

    if(mercado->nInvestidoresAutonomos == mercado->capacidadeInvestidoresAutonomos){
        Carteira** newInvestidoresAutonomos = (Carteira**)realloc(mercado->investidoresAutonomos, sizeof(Carteira*) * mercado->capacidadeInvestidoresAutonomos * 2);

        if(newInvestidoresAutonomos == NULL){
            return -1;
        }

        mercado->capacidadeInvestidoresAutonomos *= 2;
        mercado->investidoresAutonomos = newInvestidoresAutonomos;
    }

    mercado->investidoresAutonomos[mercado->nInvestidoresAutonomos] = investidor;
    mercado->nInvestidoresAutonomos++;

    return 0;
}

int remove_investidor_autonomo(Mercado* mercado, int id){
    if(!mercado){
        return -1;
    }

    for (size_t i = 0; i < mercado->nInvestidoresAutonomos; i++)
    {
        if(mercado->investidoresAutonomos[i]->id == id){
            destroy_carteira(mercado->investidoresAutonomos[i]);
            for (size_t w = i; w < mercado->nInvestidoresAutonomos - 1; w++)
            {
                mercado->investidoresAutonomos[w] = mercado->investidoresAutonomos[w + 1];
            }
            mercado->nInvestidoresAutonomos--;
            return 0;            
        }
    }
    
    return -1;
}

int add_new_acao_disponivel(Mercado* mercado ,int id, const char* nome){
    if(!mercado){
        return -1;
    }

    Acao* acao = create_acao(id, nome);
    if(acao == NULL){
        return -1;
    }

    int out = add_acao_disponivel(mercado, acao);
    return out;
}

int add_acao_disponivel(Mercado* mercado, Acao* acao){

    if(!acao || !mercado){
        return -1;
    }

    //Duplica o tamanho da array caso ela esteja cheia
    if(mercado->nAcoesDisponiveis == mercado->capacidadeAcoes){
        Acao** newAcoesDisponiveis = (Acao**)realloc(mercado->acoeesDisponiveis, sizeof(Acao*) * mercado->capacidadeAcoes * 2);
        if(newAcoesDisponiveis == NULL){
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

int remove_acao_disponivel(Mercado* mercado, Acao* acao){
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
int efetuar_transacoes(Mercado* mercado){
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
                    remove_pedido_venda(acao, pedidoVenda->id);
                }

                //Passa para o proximo pedido de compra caso o pedido de compra esteja concluido e remove o pedido da lista de pedidos de compra
                if(pedidoCompra->quantidade == 0){
                    remove_pedido_compra(acao, pedidoCompra->id);
                    break;
                }                
            }         
        }    
    } 
    
    return 0;
}

int find_investidor_corretoras(Mercado* mercado, int idInvestidor){

    if(!mercado){
        return 0;
    }
    
    for (size_t c = 0; c < mercado->nCorretoras; c++)
    {
        for (size_t i = 0; i < mercado->corretoras[c]->nClientes; i++)
        {
            if(mercado->corretoras[c]->clientes[i]->id == idInvestidor) {return 1;}
        }      
    }
    
    return 0;
}

int find_investidor_autonomo(Mercado* mercado, int idInvestidor){

    if(!mercado){
        return 0;
    }

    for (size_t i = 0; i < mercado->nInvestidoresAutonomos; i++)
    {
        if(mercado->investidoresAutonomos[i]->id == idInvestidor){
            return 1;
        }
    }

    return 0;
}

int find_investidor_mercado(Mercado* mercado, int idInvestidor){

    if(!mercado){
        return 0;
    }

    return (find_investidor_autonomo(mercado, idInvestidor) | find_investidor_corretoras(mercado, idInvestidor));
}