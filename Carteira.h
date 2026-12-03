#include "Acao.h"

#define CAPACIDA_INICIAL_CARTEIRA 3

typedef struct {
    int id;
    char dono[256];
    unsigned int nAcoes;
    unsigned int capacidade;
    float dinheiro;
    acao_instance** acoes;
} Carteira;

Carteira* create_carteira(int id, char dono[256]);
int destroy_carteira(Carteira* carteira);
int trocar_dono_carteira(Carteira* carteira, char dono[256]);
int add_acao(Carteira* carteira, Acao* acao, unsigned int quantidade);
int remove_acao(Carteira* carteira, int idAcao, unsigned int quantidade);
acao_instance* find_acao(Carteira* carteira, int idAcao);

