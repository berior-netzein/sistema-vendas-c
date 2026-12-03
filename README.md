# Sistema de Gestão de Vendas e Estoque (C)

Trabalho prático desenvolvido em linguagem C para a disciplina de Algoritmos e Estrutura de Dados II (UTFPR - Campus Santa Helena), simulando um sistema de controle de produtos, vendas e faturamento.

## Funcionalidades

- **Cadastro de Produtos:** inserção de código, nome, preço, quantidade em estoque e data de cadastro.
- **Listagem e Destaque:** exibição dos itens cadastrados e identificação automática do produto de maior valor unitário.
- **Busca por Nome:** pesquisa parcial por substring no catálogo de produtos.
- **Registro de Vendas:** validação de estoque, baixa automática na quantidade e contabilização por dia da semana e turno.
- **Relatório de Faturamento:** matriz consolidada de vendas por dia (Segunda a Sexta) e turno (Manhã e Tarde).
- **Persistência em Arquivo:** carregamento inicial e salvamento automático dos produtos em `produtos.txt`.

## Conceitos Aplicados

- Modularização em múltiplos arquivos (`main.c`, `vendas.h` e `vendas.c`)
- Ponteiros e alocação dinâmica de memória (`realloc` e `free`)
- Estruturas heterogêneas (`struct`) com aninhamento (`Data` dentro de `Produto`)
- Passagem de parâmetros por valor e por referência
- Estruturas homogêneas (vetores, strings e matrizes)
- Manipulação e validação de arquivos de texto (`fopen`, `fscanf`, `fprintf`, `fclose`)

## Como Compilar e Executar

### Via CodeBlocks
- Executar SistemaVendas.cbp

### Via Terminal (GCC)
```bash
gcc main.c vendas.c -o sistema_vendas
./sistema_vendas
