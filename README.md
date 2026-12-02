# Trabalho Final — Árvore Rubro-Negra

**Disciplina:** Algoritmos e Programação I (STCO01)  
**Curso:** Bacharelado em Sistemas de Informação (SIN)  
**Período:** 2º semestre / 2026  
**Professor:** Sávio S. Dias

**Integrantes:**
- Felipe Cesar Rodrigues - 2026003243
- Pedro Lucas Pires Raimundo - 2026005800

---

## 1. Visão Geral do Trabalho

O objetivo é implementar uma **Árvore Rubro-Negra (Red-Black Tree)** completa em C ou C++, com operações de manipulação, menu interativo e persistência em arquivo binário.

### Informações gerais

- **Integrantes:** grupos de até 2 pessoas.
- **Linguagem:** C ou C++.
- **Entrega:** código-fonte via Moodle (repositório Git ou arquivo ZIP).
- **Prazo de entrega:** 02/12/2026.
- **Apresentações:** 03 e 04/12/2026.
- **Duração da apresentação:** 10 a 15 minutos, mais 5 minutos para perguntas.
- **Peso:** até 40% da N2.

---

## 2. Critérios de Avaliação

| Critério | Peso |
|---|---:|
| Corretude da implementação | 35% |
| Qualidade do código (legibilidade, modularização e testes) | 20% |
| Menu e persistência em arquivo binário | 15% |
| Experimentação e análise dos resultados | 15% |
| Apresentação oral didática | 15% |
| **Total** | **100%** |

---

## 3. Conceito e Propriedades da Árvore Rubro-Negra

A Árvore Rubro-Negra é uma **árvore binária de busca auto-balanceada** que garante altura `O(log n)` no pior caso.

Cada nó possui uma cor: vermelho ou preto.

### As cinco propriedades

1. Todo nó deve ser vermelho ou preto.
2. A raiz deve ser sempre preta.
3. Toda folha (`NULL`) deve ser preta.
4. Se um nó é vermelho, seus dois filhos devem ser pretos. Portanto, não podem existir dois nós vermelhos consecutivos.
5. Todo caminho da raiz até uma folha deve conter o mesmo número de nós pretos (altura negra).

A implementação deve garantir que essas cinco propriedades sejam mantidas após as operações de inserção e remoção.

---

## 4. Estrutura de Dados

Cada nó da árvore deve armazenar:

- `chave`: valor inteiro.
- `cor`: vermelho ou preto.
- `esq`: ponteiro para o filho esquerdo.
- `dir`: ponteiro para o filho direito.
- `pai`: ponteiro para o nó pai.

### Estrutura sugerida em C

```c
enum Cor {
    VERMELHO,
    PRETO
};

struct NoFLA {
    int chave;
    Cor cor;

    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
};
```

## 5. Operações Obrigatórias

A implementação deve contemplar as seguintes operações:

| Operação | Descrição |
|---|---|
| Inserção (`insert`) | Inserir um nó e corrigir as propriedades por meio de rotações e recoloração. |
| Busca (`search`) | Procurar uma chave na árvore. |
| Remoção (`delete`) | Remover um nó e corrigir as propriedades. |
| Rotação à esquerda | Reorganizar a árvore por meio de uma rotação à esquerda. |
| Rotação à direita | Reorganizar a árvore por meio de uma rotação à direita. |
| Percurso em-ordem | Exibir as chaves em ordem crescente. |
| Mínimo e máximo | Encontrar o menor e o maior valor da árvore. |
| Altura | Calcular a altura da árvore. |
| Contagem de nós | Contar o número total de nós. |
| Verificação | Verificar se as cinco propriedades são respeitadas. |
| Salvamento | Salvar a árvore em arquivo binário. |
| Carregamento | Carregar a árvore de um arquivo binário. |

---

## 6. Menu Interativo

O programa deve apresentar o seguinte menu:

```text
===== ARVORE RUBRO-NEGRA =====

1. Inserir chave
2. Buscar chave
3. Remover chave
4. Exibir em-ordem
5. Exibir arvore (indentada)
6. Minimo e Maximo
7. Altura e numero de nos
8. Verificar propriedades
9. Salvar em arquivo binario
10. Carregar de arquivo binario
0. Sair

==============================
Escolha uma opcao:
```

### Regras do menu

| Opção | Funcionamento |
|---|---|
| 1 | Ler uma chave inteira e inserir. Avisar se ela já existir. |
| 2 | Ler uma chave e informar se foi encontrada. |
| 3 | Ler uma chave e remover. Avisar se ela não existir. |
| 4 | Imprimir as chaves em ordem crescente. |
| 5 | Exibir a árvore hierarquicamente, indicando a cor de cada nó (ex.: `50[P]`). |
| 6 | Exibir o menor e o maior valor. |
| 7 | Exibir a altura e o número de nós. |
| 8 | Verificar as cinco propriedades e informar se a árvore é válida. |
| 9 | Solicitar o nome do arquivo e salvar a árvore. |
| 10 | Solicitar o nome do arquivo e carregar a árvore. |
| 0 | Liberar a memória e encerrar o programa. |

---

## 7. Persistência em Arquivo Binário

A árvore deve ser armazenada em um arquivo binário utilizando o percurso em **pré-ordem**, com um marcador para representar nós vazios.

### Dados gravados para cada nó

- `int chave`
- `int cor`
  - `0` = vermelho
  - `1` = preto

### Representação de nós vazios

Para cada nó vazio, gravar:

- `int chave = -1` (marcador de `NULL`).

### Regras de carregamento

Durante a desserialização:

1. Reconstruir a árvore na mesma ordem em que foi salva.
2. Restaurar as chaves e as cores dos nós.
3. Recalcular os ponteiros para os nós pais.

---

## 8. Experimentos Obrigatórios

É necessário realizar experimentos comparando a Árvore Rubro-Negra com uma Árvore Binária de Busca comum (ABB).

### 8.1 Comparação de altura

- Inserir `N = 10³`, `10⁴` e `10⁵` chaves.
- Realizar inserções em ordem crescente e decrescente.
- Comparar as alturas das duas árvores.
- Verificar se a Rubro-Negra mantém altura `O(log n)`.

### 8.2 Tempo das operações

Medir o tempo de execução das seguintes operações:

- Inserção.
- Busca.
- Remoção.

Realizar as medições para as mesmas instâncias utilizadas na comparação de altura.

### 8.3 Número de rotações

Contabilizar quantas rotações foram necessárias durante as inserções.

### 8.4 Verificação das propriedades

Para cada instância, verificar se as cinco propriedades da Árvore Rubro-Negra continuam sendo respeitadas após as operações.

### 8.5 Teste de persistência

- Criar uma árvore com `10⁴` nós.
- Salvar a árvore em arquivo binário.
- Carregar a árvore novamente.
- Comparar a árvore original com a carregada.

A comparação deve considerar:

- Percurso em-ordem.
- Altura.
- Cores dos nós.

---

## 9. Compilação e Execução

Esta seção apresenta os requisitos e os comandos necessários para compilar e executar o programa principal, os testes unitários e os experimentos desenvolvidos.

### 9.1 Requisitos

Para compilar o projeto, é necessário ter um compilador C++ instalado.

Os comandos apresentados nesta documentação utilizam o compilador `g++` e o padrão C++17.

Para verificar se o compilador está disponível, execute:

```bash
g++ --version
```

Os exemplos utilizam comandos compatíveis com ambientes Linux e terminais que permitem a execução de comandos `g++`.

### 9.2 Programa principal

O programa principal é responsável por inicializar a estrutura de dados e gerenciar o fluxo de interação com o usuário por meio do menu da Árvore Rubro-Negra.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    main.cpp \
    src/arvore_rn/*.cpp \
    -o programa_principal
```

**Execução:**

```bash
./programa_principal
```

Após a execução, o menu interativo será apresentado, permitindo realizar as operações disponíveis na Árvore Rubro-Negra.

### 9.3 Testes unitários

Os testes unitários verificam o funcionamento das operações implementadas na Árvore Rubro-Negra, permitindo identificar erros e validar o comportamento da estrutura.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    testes/teste_unitario.cpp \
    src/arvore_rn/*.cpp \
    -o teste
```

**Execução:**

```bash
./teste
```

O programa executará os testes definidos no arquivo `teste_unitario.cpp` e apresentará os resultados obtidos.

### 9.4 Experimentos

Os experimentos comparam o comportamento da Árvore Rubro-Negra com o de uma Árvore Binária de Busca comum (ABB), considerando diferentes características e operações.

Os resultados são armazenados em arquivos CSV para posterior análise e geração de gráficos.

#### 9.4.1 Experimento de comparação de altura

**Objetivo:** comparar a altura da Árvore Rubro-Negra com a altura de uma ABB comum para diferentes quantidades de chaves inseridas em ordem crescente e decrescente.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    experimentos/01_altura/main.cpp \
    experimentos/comum/*.cpp \
    src/arvore_abb/*.cpp \
    src/arvore_rn/*.cpp \
    -o altura
```

**Execução:**

```bash
./altura
```

**Resultado esperado:** geração ou atualização dos arquivos CSV contendo as alturas das árvores para as diferentes quantidades e ordens de inserção avaliadas.

#### 9.4.2 Experimento de desempenho

**Objetivo:** comparar os tempos de execução das operações de inserção, busca e remoção na Árvore Rubro-Negra e na ABB.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    experimentos/02_desempenho/main.cpp \
    experimentos/comum/*.cpp \
    src/arvore_abb/*.cpp \
    src/arvore_rn/*.cpp \
    -o desempenho
```

**Execução:**

```bash
./desempenho
```

**Resultado esperado:** geração ou atualização dos arquivos CSV contendo os tempos de execução das operações avaliadas.

#### 9.4.3 Experimento de rotações

**Objetivo:** contabilizar o número de rotações realizadas durante as inserções na Árvore Rubro-Negra e analisar seu comportamento para diferentes quantidades de chaves.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    experimentos/03_rotacoes/main.cpp \
    experimentos/comum/*.cpp \
    src/arvore_abb/*.cpp \
    src/arvore_rn/*.cpp \
    -o rotacao
```

**Execução:**

```bash
./rotacao
```

**Resultado esperado:** geração ou atualização dos arquivos CSV contendo os resultados referentes ao número de rotações realizadas.

#### 9.4.4 Experimento de verificação das propriedades

**Objetivo:** verificar se as cinco propriedades da Árvore Rubro-Negra são respeitadas após as operações realizadas nos experimentos.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    experimentos/04_verificacao/main.cpp \
    experimentos/comum/*.cpp \
    src/arvore_abb/*.cpp \
    src/arvore_rn/*.cpp \
    -o verificacao
```

**Execução:**

```bash
./verificacao
```

**Resultado esperado:** apresentação ou registro dos resultados das verificações realizadas, permitindo identificar se as propriedades da Árvore Rubro-Negra foram respeitadas nas instâncias avaliadas.

#### 9.4.5 Experimento de persistência

**Objetivo:** avaliar o salvamento e o carregamento da Árvore Rubro-Negra em arquivo binário, comparando a árvore original com a árvore carregada.

**Compilação:**

```bash
g++ -std=c++17 -Iinclude \
    experimentos/05_persistencia/main.cpp \
    experimentos/comum/*.cpp \
    src/arvore_rn/*.cpp \
    -o persistencia
```

**Execução:**

```bash
./persistencia
```

**Resultado esperado:** apresentação ou registro dos resultados da comparação entre a árvore original e a árvore carregada, considerando os critérios definidos no experimento.

### 9.5 Observações

- Os arquivos executáveis são gerados no diretório atual, utilizando os nomes definidos nos comandos de compilação.
- Os arquivos CSV são utilizados para armazenar os resultados dos experimentos e podem ser analisados posteriormente pelos scripts de geração de gráficos.
- A execução de cada experimento é independente, permitindo avaliar individualmente os resultados obtidos.
- Caso os arquivos CSV sejam acumulados entre diferentes execuções, é necessário considerar essa característica durante a análise dos resultados.

## 10. Resultados Esperados

Os resultados dos experimentos devem ser apresentados por meio de tabelas e gráficos.

Devem ser incluídos:

1. Comparação da altura média da Árvore Rubro-Negra com a ABB para chaves em ordem crescente.
2. Tempo de execução de cada operação, em microssegundos (`µs`), para cada valor de `N`.
3. Número médio de rotações por inserção.
4. Taxa de sucesso na verificação das cinco propriedades.

---

## 11. Requisitos de Implementação e Apresentação

- Utilizar C ou C++ puro, sem dependências externas.
- Restringir ao máximo o uso de bibliotecas e algoritmos padrão da linguagem.
- Desenvolver código modularizado, separando arquivos `.h` e `.c`/`.cpp`.
- Implementar testes para validar as operações.
- Desenvolver o menu interativo padronizado.
- Implementar a persistência em arquivo binário.