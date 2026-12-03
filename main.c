#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "Corretora.h"

void test_acao() {
    printf("--> [INICIO] A testar modulo Acao...\n");
    
    // Testar criação
    printf("    -> A testar create_acao...\n");
    Acao* acao = create_acao(1, "Apple", 150.5f);
    assert(acao != NULL);
    assert(acao->id == 1);
    assert(strcmp(acao->nome, "Apple") == 0);
    assert(acao->preco == 150.5f);
    printf("       create_acao passou com sucesso.\n");

    // Testar alteração de preço e nome (0 = sucesso)
    printf("    -> A testar troca_preco_acao...\n");
    assert(troca_preco_acao(acao, 155.0f) == 0);
    assert(acao->preco == 155.0f);
    printf("       troca_preco_acao passou com sucesso.\n");

    printf("    -> A testar troca_nome_acao...\n");
    assert(troca_nome_acao(acao, "Apple Inc.") == 0);
    assert(strcmp(acao->nome, "Apple Inc.") == 0);
    printf("       troca_nome_acao passou com sucesso.\n");

    // Testar casos de erro (-1 = falha)
    printf("    -> A testar casos de erro em Acao (ponteiros NULL)...\n");
    assert(troca_preco_acao(NULL, 100.0f) == -1);
    assert(troca_nome_acao(NULL, "Teste") == -1);
    assert(destroy_acao(NULL) == -1);
    printf("       Casos de erro de Acao passaram com sucesso.\n");

    // Testar destruição
    printf("    -> A testar destroy_acao...\n");
    assert(destroy_acao(acao) == 0);
    printf("       destroy_acao passou com sucesso.\n");
    
    printf("--> [SUCESSO] Todos os testes de Acao concluídos.\n\n");
}

void test_carteira() {
    printf("--> [INICIO] A testar modulo Carteira...\n");
    
    // Testar criação de carteira
    printf("    -> A testar create_carteira...\n");
    Carteira* carteira = create_carteira(10, "Joao");
    assert(carteira != NULL);
    assert(carteira->id == 10);
    assert(strcmp(carteira->dono, "Joao") == 0);
    assert(carteira->nAcoes == 0);
    printf("       create_carteira passou com sucesso.\n");

    // Testar troca de dono
    printf("    -> A testar trocar_dono_carteira...\n");
    assert(trocar_dono_carteira(carteira, "Maria") == 0);
    assert(strcmp(carteira->dono, "Maria") == 0);
    assert(trocar_dono_carteira(NULL, "Pedro") == -1);
    printf("       trocar_dono_carteira passou com sucesso.\n");

    // Testar adição de ação
    printf("    -> A testar add_acao...\n");
    Acao* acao1 = create_acao(1, "Tesla", 200.0f);
    assert(add_acao(carteira, acao1, 10) == 0);
    assert(carteira->nAcoes == 1);
    assert(add_acao(NULL, acao1, 5) == -1);
    assert(add_acao(carteira, NULL, 5) == -1);
    printf("       add_acao passou com sucesso.\n");

    // Testar procura de ação
    printf("    -> A testar find_acao...\n");
    acao_instance* inst = find_acao(carteira, 1);
    assert(inst != NULL);
    assert(inst->quantidade == 10);
    assert(inst->acao->id == 1);
    assert(find_acao(carteira, 999) == NULL);
    printf("       find_acao passou com sucesso.\n");

    // Testar remoção parcial e total de ação
    printf("    -> A testar remove_acao (parcial e total)...\n");
    assert(remove_acao(carteira, 1, 4) == 0);
    assert(inst->quantidade == 6);

    // Tentar remover mais do que existe ou ação inexistente
    assert(remove_acao(carteira, 999, 1) == -1);

    // Remoção total
    assert(remove_acao(carteira, 1, 6) == 0);
    assert(carteira->nAcoes == 0);
    printf("       remove_acao passou com sucesso.\n");

    // Limpeza
    printf("    -> A limpar recursos de Carteira...\n");
    assert(destroy_acao(acao1) == 0);
    assert(destroy_carteira(NULL) == -1);
    assert(destroy_carteira(carteira) == 0);
    printf("       Limpeza de Carteira concluída.\n");
    
    printf("--> [SUCESSO] Todos os testes de Carteira concluídos.\n\n");
}

void test_corretora() {
    printf("--> [INICIO] A testar modulo Corretora...\n");
    
    // Testar criação de corretora
    printf("    -> A testar create_corretora...\n");
    Corretora* corretora = create_corretora(100, "BolsaLisboa");
    assert(corretora != NULL);
    assert(corretora->id == 100);
    assert(strcmp(corretora->nome, "BolsaLisboa") == 0);
    assert(corretora->nClientes == 0);
    printf("       create_corretora passou com sucesso.\n");

    // Criar carteiras para clientes
    Carteira* c1 = create_carteira(1, "Investidor1");
    Carteira* c2 = create_carteira(2, "Investidor2");

    // Adicionar clientes
    printf("    -> A testar add_cliente...\n");
    assert(add_cliente(corretora, c1) == 0);
    assert(add_cliente(corretora, c2) == 0);
    assert(corretora->nClientes == 2);
    assert(add_cliente(NULL, c1) == -1);
    assert(add_cliente(corretora, NULL) == -1);
    printf("       add_cliente passou com sucesso.\n");

    // Encontrar clientes
    printf("    -> A testar find_cliente...\n");
    assert(find_cliente(corretora, 1) == c1);
    assert(find_cliente(corretora, 2) == c2);
    assert(find_cliente(corretora, 999) == NULL);
    printf("       find_cliente passou com sucesso.\n");

    // Adicionar ação ao cliente vendedor (c1)
    printf("    -> A preparar dados para troca_cruzada...\n");
    Acao* a1 = create_acao(5, "Galp", 12.5f);
    assert(add_acao(c1, a1, 100) == 0);

    // Testar troca cruzada (vendedor c1 vende 20 ações a c2)
    printf("    -> A testar troca_cruzada...\n");
    assert(troca_cruzada(c1, c2, 5, 20) == 0);
    
    acao_instance* inst_c1 = find_acao(c1, 5);
    acao_instance* inst_c2 = find_acao(c2, 5);
    assert(inst_c1->quantidade == 80);
    assert(inst_c2 != NULL);
    assert(inst_c2->quantidade == 20);

    // Testar troca cruzada inválida (quantidade insuficiente ou ação inexistente)
    assert(troca_cruzada(c1, c2, 5, 500) == -1);
    assert(troca_cruzada(c1, c2, 999, 10) == -1);
    printf("       troca_cruzada passou com sucesso.\n");

    // Remover clientes
    printf("    -> A testar remove_cliente...\n");
    assert(remove_cliente(corretora, 1) == 0);
    assert(remove_cliente(corretora, 2) == 0);
    assert(remove_cliente(corretora, 999) == -1);
    assert(corretora->nClientes == 0);
    printf("       remove_cliente passou com sucesso.\n");

    // Limpeza
    printf("    -> A limpar recursos de Corretora...\n");
    assert(destroy_acao(a1) == 0);
    assert(destroy_corretora(NULL) == -1);
    assert(destroy_corretora(corretora) == 0);
    printf("       Limpeza de Corretora concluída.\n");
    
    printf("--> [SUCESSO] Todos os testes de Corretora concluídos.\n\n");
}

int main() {
    printf("=== INICIO DA TEST SUITE ===\n\n");
    test_acao();
    test_carteira();
    test_corretora();
    printf("=== TODOS OS TESTES PASSARAM COM SUCESSO! ===\n");
    return 0;
}