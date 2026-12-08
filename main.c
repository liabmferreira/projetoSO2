#include "Acao.h"
#include "Carteira.h"
#include "Corretora.h"
#include "Mercado.h"

int main(void) {

    Mercado* mercado = create_mercado();

    add_new_acao_disponivel(mercado, 1, "Apple");

    add_new_corretora(mercado, 1, "Corretora1");
    add_new_corretora(mercado, 1, "Corretora2");

    add_new_cliente(mercado->corretoras[0], 1, "Cart1");
    add_new_cliente(mercado->corretoras[1], 2, "Cart2");
    add_new_cliente(mercado->corretoras[1], 3, "Cart3");

    add_pedido_venda(mercado->acoeesDisponiveis[0], 1, mercado->corretoras[0]->clientes[0], 10, 1.2f);
    add_pedido_venda(mercado->acoeesDisponiveis[0], 2, mercado->corretoras[1]->clientes[0], 10, 1.4f);
    add_pedido_venda(mercado->acoeesDisponiveis[0], 3, mercado->corretoras[1]->clientes[1], 10, 0.4f);

    add_pedido_compra(mercado->acoeesDisponiveis[0], 1, mercado->corretoras[0]->clientes[0], 10, 1.4f);
    add_pedido_compra(mercado->acoeesDisponiveis[0], 2, mercado->corretoras[1]->clientes[0], 10, 1.2f);
    add_pedido_compra(mercado->acoeesDisponiveis[0], 3, mercado->corretoras[1]->clientes[1], 10, 2.4f);

    print_acao(mercado->acoeesDisponiveis[0]);

    add_new_investidor_autonomo(mercado, 4, "Cart4");

    destroy_mercado(mercado);
    
    return 0;
}