#include "Carteira.h"

typedef struct
{
    Carteira* comprador;
    int acaoId;
    unsigned int quantidade;
} PedidoTransacao;

int realizar_pedido(PedidoTransacao* pedido, Carteira* vendedor);
PedidoTransacao* create_pedido(Carteira* comprador, unsigned int acaoId, int quantidade);
int destroy_pedido(PedidoTransacao* pedido);