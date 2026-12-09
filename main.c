#include "Acao.h"
#include "Carteira.h"
#include "ClearingHouse.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. Criar ativos (ações)
    Acao* acao1 = create_acao("Apple");
    Acao* acao2 = create_acao("Tesla");
    Acao* acao3 = create_acao("Mc");

    // 2. Criar o mercado
    ClearingHouse* mercado = create_mercado();

    // 3. Criar carteiras (investidores)
    Carteira* cart1 = create_carteira("Alice", NULL);
    Carteira* cart2 = create_carteira("Bruno", NULL);
    Carteira* cart3 = create_carteira("Carla", NULL);
    Carteira* cart4 = create_carteira("Pedro", NULL);

    // Dar dinheiro inicial às carteiras para poderem transacionar
    // (Ajusta conforme a função que tiveres para definir dinheiro, ex: cart1->dinheiro = 1000.0f;)

    // Distribuir ações iniciais pelas carteiras
    add_acao(cart1, acao1, 50); // Alice tem 50 ações da Apple
    add_acao(cart2, acao2, 30); // Bruno tem 30 ações da Tesla
    add_acao(cart3, acao3, 40);

    // Registar investidores e ações no mercado
    add_investidor(mercado, cart1);
    add_investidor(mercado, cart2);
    add_investidor(mercado, cart3);
    add_investidor(mercado, cart4);

    add_acao_disponivel(mercado, acao1);
    add_acao_disponivel(mercado, acao2);
    add_acao_disponivel(mercado, acao3);

    // 4. PRINT INICIAL: Estado antes das transações
    printf("=== ESTADO INICIAL ===\n");
    print_carteira(cart1);
    print_carteira(cart2);
    print_carteira(cart3);
    print_carteira(cart4);
    printf("\n\n");

    pthread_t threads[4];
    pthread_t clearing_house;
    DadosThreadTrader dados[4];

    srand(time(NULL));

    for (size_t i = 0; i < 4; i++)
    {
        dados[i] = (DadosThreadTrader){mercado, mercado->investidores[i], 10};
        if (pthread_create(&threads[i], NULL, main_loop_trader, &dados[i]) != 0) {
            perror("Erro ao criar thread 1");
            return 1;
        }
    }

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        print_acao(mercado->acoeesDisponiveis[i]);
    }

    if (pthread_create(&clearing_house, NULL, main_loop_mercado, (void*)mercado) != 0) {
        perror("Erro ao criar thread 1");
        return 1;
    }

    for (size_t i = 0; i < 4; i++){
        pthread_join(threads[i], NULL);
    }
    pthread_join(clearing_house, NULL);

    for (size_t i = 0; i < mercado->nAcoesDisponiveis; i++)
    {
        print_acao(mercado->acoeesDisponiveis[i]);
    }
    

    // 6. Executar o ciclo de transações no mercado
    //printf("A executar transacoes...\n");
    //efetuar_transacoes(mercado);
    //efetuar_transacoes(mercado);
    //printf("\n\n");

    // 7. PRINT FINAL: Estado após as transações
    printf("=== ESTADO FINAL (APOS TRANSACOES) ===\n");
    print_carteira(cart1);
    print_carteira(cart2);
    print_carteira(cart3);
    printf("\n\n");

    return 0;
}