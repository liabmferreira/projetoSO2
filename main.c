#include "Acao.h"
#include "Carteira.h"
#include "Corretora.h"
#include "Mercado.h"
#include <stdio.h>
int main() {
    // 1. Criar ativos (ações)
    Acao* acao1 = create_acao(1, "Apple");
    Acao* acao2 = create_acao(2, "Tesla");

    // 2. Criar o mercado
    Mercado* mercado = create_mercado();

    // 3. Criar carteiras (investidores)
    Carteira* cart1 = create_carteira(1, "Alice");
    Carteira* cart2 = create_carteira(2, "Bruno");
    Carteira* cart3 = create_carteira(3, "Carla");

    // Dar dinheiro inicial às carteiras para poderem transacionar
    // (Ajusta conforme a função que tiveres para definir dinheiro, ex: cart1->dinheiro = 1000.0f;)

    // Distribuir ações iniciais pelas carteiras
    add_acao(cart1, acao1, 50); // Alice tem 50 ações da Apple
    add_acao(cart2, acao2, 30); // Bruno tem 30 ações da Tesla

    // Registar investidores e ações no mercado
    add_investidor_autonomo(mercado, cart1);
    add_investidor_autonomo(mercado, cart2);
    add_investidor_autonomo(mercado, cart3);

    add_acao_disponivel(mercado, acao1);
    add_acao_disponivel(mercado, acao2);

    // 4. PRINT INICIAL: Estado antes das transações
    printf("=== ESTADO INICIAL ===\n");
    print_carteira(cart1);
    print_carteira(cart2);
    print_carteira(cart3);
    printf("\n\n");

    // 5. Adicionar vários pedidos de compra e venda
    // Apple (Acao 1)
    add_pedido_venda(acao1, 1, cart1, 20, 1.2f); // Alice quer vender 20 a 1.2
    add_pedido_compra(acao1, 2, cart2, 10, 1.4f); // Bruno quer comprar 10 a 1.4
    add_pedido_compra(acao1, 3, cart3, 15, 1.3f); // Carla quer comprar 15 a 1.3

    // Tesla (Acao 2)
    add_pedido_venda(acao2, 4, cart2, 10, 5.0f); // Bruno quer vender 10 a 5.0
    add_pedido_compra(acao2, 5, cart3, 10, 5.5f); // Carla quer comprar 10 a 5.5

    // 6. Executar o ciclo de transações no mercado
    printf("A executar transacoes...\n");
    efetuar_transacoes(mercado);
    efetuar_transacoes(mercado);
    printf("\n\n");

    // 7. PRINT FINAL: Estado após as transações
    printf("=== ESTADO FINAL (APOS TRANSACOES) ===\n");
    print_carteira(cart1);
    print_carteira(cart2);
    print_carteira(cart3);
    printf("\n\n");

    // Ver o livro de ordens e estado final de cada ação
    print_acao(acao1);
    print_acao(acao2);

    return 0;
}