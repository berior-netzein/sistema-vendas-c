#ifndef VENDAS_H
#define VENDAS_H

#define DIAS 5      // Segunda a Sexta
#define TURNOS 2    // Manha e Tarde
#define TAM_NOME 40

typedef struct {
    int dia, mes, ano;
} Data;

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    float preco;
    int estoque;
    Data cadastro; // Aninhamento de struct
} Produto;

void limparBuffer(void);
void carregarProdutos(Produto **lista, int *total);
void salvarProdutos(Produto *lista, int total);

void cadastrarProduto(Produto **lista, int *total);
void exibirProduto(Produto p); // Struct por VALOR
void listarProdutos(Produto *lista, int total);
void buscarPorNome(Produto *lista, int total);
void realizarVenda(Produto *lista, int total, float mat[DIAS][TURNOS]);
void darBaixaEstoque(Produto *p, int qtd); // Struct por REFERENCIA
void exibirRelatorio(float mat[DIAS][TURNOS]);

#endif
