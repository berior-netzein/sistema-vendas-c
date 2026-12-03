#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vendas.h"

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void carregarProdutos(Produto **lista, int *total) {
    FILE *fp = fopen("produtos.txt", "r");
    if (fp == NULL) {
        printf("[Aviso] 'produtos.txt' nao encontrado. Iniciando vazio.\n");
        return;
    }

    Produto p;
    while (fscanf(fp, "%d;%39[^;];%f;%d;%d/%d/%d\n",
                  &p.codigo, p.nome, &p.preco, &p.estoque,
                  &p.cadastro.dia, &p.cadastro.mes, &p.cadastro.ano) == 7) {
        Produto *temp = realloc(*lista, (*total + 1) * sizeof(Produto));
        if (temp == NULL) {
            printf("[Erro] Falha ao alocar memoria!\n");
            fclose(fp);
            return;
        }
        *lista = temp;
        (*lista)[*total] = p;
        (*total)++;
    }

    fclose(fp);
    printf("[OK] %d produto(s) carregado(s).\n", *total);
}

void salvarProdutos(Produto *lista, int total) {
    FILE *fp = fopen("produtos.txt", "w");
    if (fp == NULL) {
        printf("[Erro] Nao foi possivel salvar 'produtos.txt'!\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        fprintf(fp, "%d;%s;%.2f;%d;%02d/%02d/%04d\n",
                lista[i].codigo, lista[i].nome, lista[i].preco, lista[i].estoque,
                lista[i].cadastro.dia, lista[i].cadastro.mes, lista[i].cadastro.ano);
    }

    fclose(fp);
    printf("[OK] Dados salvos em 'produtos.txt'.\n");
}

void cadastrarProduto(Produto **lista, int *total) {
    Produto novo;

    printf("\nCodigo: ");
    scanf("%d", &novo.codigo);
    limparBuffer();

    printf("Nome: ");
    fgets(novo.nome, TAM_NOME, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    printf("Preco (R$): ");
    scanf("%f", &novo.preco);

    printf("Quantidade em estoque: ");
    scanf("%d", &novo.estoque);

    printf("Data de cadastro (DD MM AAAA): ");
    scanf("%d %d %d", &novo.cadastro.dia, &novo.cadastro.mes, &novo.cadastro.ano);
    limparBuffer();

    Produto *temp = realloc(*lista, (*total + 1) * sizeof(Produto));
    if (temp == NULL) {
        printf("[Erro] Sem memoria para cadastrar produto!\n");
        return;
    }

    *lista = temp;
    (*lista)[*total] = novo;
    (*total)++;
    printf("[OK] Produto cadastrado!\n");
}

void exibirProduto(Produto p) {
    printf("Cod: %d | %-20s | R$ %6.2f | Estoque: %d | Cad: %02d/%02d/%04d\n",
           p.codigo, p.nome, p.preco, p.estoque,
           p.cadastro.dia, p.cadastro.mes, p.cadastro.ano);
}

void listarProdutos(Produto *lista, int total) {
    if (total == 0) {
        printf("\nNenhum produto cadastrado.\n");
        return;
    }

    Produto *maisCaro = &lista[0]; // Ponteiro fora de parametro
    printf("\n--- PRODUTOS ---\n");
    for (int i = 0; i < total; i++) {
        exibirProduto(lista[i]);
        if (lista[i].preco > maisCaro->preco) {
            maisCaro = &lista[i];
        }
    }
    printf("Mais caro: %s (R$ %.2f)\n", maisCaro->nome, maisCaro->preco);
}

void buscarPorNome(Produto *lista, int total) {
    char busca[TAM_NOME];
    int achou = 0;

    printf("\nNome para buscar: ");
    fgets(busca, TAM_NOME, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < total; i++) {
        if (strstr(lista[i].nome, busca) != NULL) {
            exibirProduto(lista[i]);
            achou = 1;
        }
    }

    if (!achou) {
        printf("[Aviso] Nenhum produto encontrado com '%s'.\n", busca);
    }
}

void darBaixaEstoque(Produto *p, int qtd) {
    p->estoque -= qtd;
}

void realizarVenda(Produto *lista, int total, float mat[DIAS][TURNOS]) {
    int cod, qtd, dia, turno, idx = -1;

    printf("\nCodigo do produto: ");
    scanf("%d", &cod);

    for (int i = 0; i < total; i++) {
        if (lista[i].codigo == cod) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("[Aviso] Produto nao encontrado.\n");
        limparBuffer();
        return;
    }

    printf("Quantidade (Disponivel: %d): ", lista[idx].estoque);
    scanf("%d", &qtd);

    if (qtd <= 0 || qtd > lista[idx].estoque) {
        printf("[Erro] Quantidade invalida ou estoque insuficiente.\n");
        limparBuffer();
        return;
    }

    printf("Dia (1-Seg a 5-Sex): ");
    scanf("%d", &dia);
    printf("Turno (1-Manha, 2-Tarde): ");
    scanf("%d", &turno);
    limparBuffer();

    if (dia < 1 || dia > DIAS || turno < 1 || turno > TURNOS) {
        printf("[Erro] Dia ou turno invalido.\n");
        return;
    }

    float valor = lista[idx].preco * qtd;
    darBaixaEstoque(&lista[idx], qtd); // Passagem por referencia
    mat[dia - 1][turno - 1] += valor;

    printf("[OK] Venda realizada! Total: R$ %.2f\n", valor);
}

void exibirRelatorio(float mat[DIAS][TURNOS]) {
    const char *dias[DIAS] = {"Seg", "Ter", "Qua", "Qui", "Sex"};
    float totalGeral = 0;

    printf("\n--- VENDAS (DIA x TURNO) ---\n");
    printf("Dia |    Manha   |    Tarde\n");
    for (int i = 0; i < DIAS; i++) {
        printf("%s | R$ %7.2f | R$ %7.2f\n", dias[i], mat[i][0], mat[i][1]);
        totalGeral += mat[i][0] + mat[i][1];
    }
    printf("Total da sessao: R$ %.2f\n", totalGeral);
}
