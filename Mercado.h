#include "Corretora.h"
#include "PedidoTransacao.h"

typedef struct{

    Corretora** corretoras;
    Carteira** investidoresAutonomos;
    PedidoTransacao** listaPedidosCompra;
    PedidoTransacao** listaPedidosVenda;
    acao_instance**  acoeesDisponiveis;
} Mercado;