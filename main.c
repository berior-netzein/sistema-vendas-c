#include <stdio.h>
#include <stdlib.h>
#include "vendas.h"

int main(void) {
    Produto *lista = NULL; // Ponteiro fora de parametro
    int total = 0, op;
    float faturamento[DIAS][TURNOS] = {0};

    carregarProdutos(&lista, &total);

    do {
        printf("\n=== SISTEMA DE VENDAS ===\n");
        printf("1. Cadastrar produto\n");
        printf("2. Listar produtos\n");
        printf("3. Buscar por nome\n");
        printf("4. Realizar venda\n");
        printf("5. Relatorio (Matriz)\n");
        printf("0. Salvar e Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);
        limparBuffer();

        switch (op) {
            case 1: cadastrarProduto(&lista, &total); break;
            case 2: listarProdutos(lista, total); break;
            case 3: buscarPorNome(lista, total); break;
            case 4: realizarVenda(lista, total, faturamento); break;
            case 5: exibirRelatorio(faturamento); break;
            case 0: salvarProdutos(lista, total); break;
            default: printf("[Erro] Opcao invalida.\n");
        }
    } while (op != 0);

    free(lista);
    return 0;
}
