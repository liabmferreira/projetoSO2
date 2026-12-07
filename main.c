#include "Acao.h"
#include "Carteira.h"
#include "Corretora.h"
#include "Mercado.h"

int main(void) {

    Acao* acao1 = create_acao(1, "Apple");

    Mercado* mercado = create_mercado();
    Corretora* corretora1 = create_corretora(1, "Corretora1");
    Corretora* corretora2 = create_corretora(1, "Corretora2");

    Carteira* cart1 = create_carteira(1, "Cart1");
    Carteira* cart2 = create_carteira(2, "Cart2");
    Carteira* cart3 = create_carteira(3, "Cart3");
    Carteira* cart4 = create_carteira(4, "Cart4");

    add_corretora(mercado,corretora1);
    add_corretora(mercado, corretora2);

    add_cliente(corretora1, cart1);
    add_cliente(corretora2, cart2);
    add_cliente(corretora2, cart3);

    add_pedido_venda(acao1, 1, cart1, 10, 1.2f);
    add_pedido_venda(acao1, 2, cart2, 10, 1.4f);
    add_pedido_venda(acao1, 3, cart3, 10, 0.4f);

    add_pedido_compra(acao1, 1, cart1, 10, 1.4f);
    add_pedido_compra(acao1, 2, cart2, 10, 1.2f);
    add_pedido_compra(acao1, 3, cart3, 10, 2.4f);

    print_acao(acao1);

    add_investidor_autonomo(mercado, cart4);
    
    return 0;
}