typedef struct {
    int id;
    char nome[256];
    float preco;
} Acao;

typedef struct {
    Acao* acao;
    unsigned int quantidade;
} acao_instance;


/*--------------------------------------------------------------------*/

Acao* create_acao(int id, char nome[256], float preco);
int destroy_acao(Acao* acao);
int troca_preco_acao(Acao* acao, float preco);
int troca_nome_acao(Acao* acao, char nome[256]);

/*--------------------------------------------------------------------*/

acao_instance* instance_acao(Acao* acao, unsigned int quantidade);
int destroy_acao_instance(acao_instance* instance);