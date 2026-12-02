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

--- 
## 10. Análise dos Resultados Experimentais

### 10.1 Comparação da altura das árvores

![Gráfico de comparação de altura: ARN vs ABB](./resultados/graficos/comparacao_altura.png)

![Gráfico de comparação de altura: ARN vs ABB (escala logarítmica)](./resultados/graficos/comparacao_altura_log.png)

Os experimentos demonstraram uma diferença significativa entre as alturas da Árvore Rubro-Negra e da Árvore Binária de Busca convencional (ABB), considerando inserções em ordem crescente e decrescente.

A Árvore Rubro-Negra apresentou alturas de 17, 24 e 31 para conjuntos de 1.000, 10.000 e 100.000 elementos, respectivamente. Além disso, os resultados foram iguais para as duas ordens de inserção, demonstrando que o balanceamento é mantido independentemente da sequência utilizada.

Por outro lado, a ABB apresentou alturas equivalentes à quantidade de elementos inseridos: 1.000, 10.000 e 100.000. Isso ocorre porque a inserção ordenada provoca a degeneração da estrutura, fazendo com que ela se aproxime de uma lista encadeada.

Os resultados evidenciam a importância das operações de balanceamento da Árvore Rubro-Negra, que permitem manter uma altura limitada por uma função logarítmica, enquanto a ABB pode atingir altura linear no pior caso.

Dessa forma, a Árvore Rubro-Negra consegue preservar a complexidade O(log n) no pior caso para suas operações fundamentais, enquanto a ABB pode apresentar complexidade O(n) quando degenerada.

---

### 10.2 Comparação do tempo de execução das operações

#### Tempo médio

![Gráfico de linhas para comparação do tempo médio da operação de inserção: ARN vs ABB](./resultados/graficos/tempo_operacao_insercao.png)

![Gráfico de linhas para comparação do tempo médio da operação de busca: ARN vs ABB](./resultados/graficos/tempo_operacao_busca.png)

![Gráfico de linhas para comparação do tempo médio da operação de remoção: ARN vs ABB](./resultados/graficos/tempo_operacao_remocao.png)

Os gráficos apresentam uma comparação entre os tempos médios de execução das operações de inserção, busca e remoção nas duas estruturas, considerando conjuntos de 1.000, 10.000 e 100.000 elementos.

Na operação de busca, a Árvore Rubro-Negra apresentou tempos significativamente menores, com valores próximos de 0,05 µs para 1.000 elementos e aproximadamente 0,1 µs para 100.000 elementos. Na ABB, os tempos cresceram de aproximadamente 1 µs para cerca de 600 µs no maior conjunto.

Na inserção, observa-se comportamento semelhante. A Árvore Rubro-Negra manteve tempos médios próximos de 0,1 µs a 0,15 µs, enquanto a ABB apresentou crescimento expressivo, chegando a aproximadamente 600 µs para 100.000 elementos.

Na remoção, a Árvore Rubro-Negra também apresentou tempos reduzidos, permanecendo abaixo de aproximadamente 0,25 µs nos cenários avaliados. Já a ABB atingiu valores próximos de 400 µs para 100.000 elementos.

Essa diferença está relacionada à altura das estruturas. Na ABB, a inserção ordenada provoca degeneração, aumentando a quantidade de nós percorridos durante as operações. Na Árvore Rubro-Negra, as rotações e recolorações mantêm o balanceamento, reduzindo o custo dos percursos.

Portanto, os resultados demonstram que a Árvore Rubro-Negra apresenta melhor desempenho médio nas três operações avaliadas, principalmente conforme aumenta a quantidade de elementos.

#### Tempo total

![Gráfico do tempo total da operação de inserção: ARN vs ABB](./resultados/graficos/tempo_total_insercao.png)

![Gráfico do tempo total da operação de busca: ARN vs ABB](./resultados/graficos/tempo_total_busca.png)

![Gráfico do tempo total da operação de remoção: ARN vs ABB](./resultados/graficos/tempo_total_remocao.png)

Os gráficos de tempo total apresentam o custo acumulado das operações realizadas sobre cada estrutura, permitindo observar o impacto do desempenho individual ao longo de um conjunto de operações.

Na busca, a Árvore Rubro-Negra apresentou tempo total próximo de 11.000 µs para 100.000 elementos, enquanto a ABB alcançou aproximadamente 60.000.000 µs.

Na inserção, a Árvore Rubro-Negra registrou aproximadamente 17.000 µs para o maior conjunto, enquanto a ABB atingiu cerca de 60.000.000 µs.

Na remoção, os resultados também evidenciaram uma diferença expressiva: aproximadamente 25.000 µs para a Árvore Rubro-Negra e 40.000.000 µs para a ABB, considerando 100.000 elementos.

Esses resultados reforçam que a vantagem do balanceamento não se limita ao desempenho de uma operação isolada. Quando diversas operações são executadas, a diferença entre as estruturas se torna ainda mais significativa, especialmente nos conjuntos maiores.

---

### 10.3 Análise do número de rotações

![Gráfico mostrando a média de rotações em relação à quantidade de elementos inseridos](./resultados/graficos/comparacao_rotacoes.png)

O experimento de contabilização de rotações permite analisar o custo estrutural necessário para manter o balanceamento da Árvore Rubro-Negra durante as inserções.

Os resultados apresentaram médias de 0,983, 0,9976 e 0,99969 para conjuntos de 1.000, 10.000 e 100.000 elementos, respectivamente. Os valores foram iguais para as ordens crescente e decrescente.

Observa-se que a média se aproxima de uma rotação por inserção conforme aumenta a quantidade de elementos, sem apresentar crescimento proporcional ao tamanho da árvore.

As rotações são operações utilizadas para reorganizar os nós sem comprometer as propriedades de árvore binária de busca. Embora representem um custo adicional durante as modificações, elas contribuem para evitar a degeneração da estrutura.

Dessa forma, os resultados demonstram que a Árvore Rubro-Negra consegue manter seu balanceamento com uma média reduzida de rotações por inserção, mesmo para conjuntos maiores de elementos.

---

### 10.4 Verificação das propriedades da Árvore Rubro-Negra

![Tabela de verificação das propriedades da ARN](./resultados/graficos/tabela_verificacao.png)

A verificação das propriedades da Árvore Rubro-Negra foi realizada para avaliar se as operações implementadas preservam as condições necessárias para garantir o balanceamento da estrutura.

Foram consideradas as cinco propriedades fundamentais: cores válidas para os nós, raiz preta, folhas nulas pretas, ausência de nós vermelhos consecutivos e igualdade da quantidade de nós pretos em todos os caminhos da raiz até as folhas.

Os testes foram realizados para conjuntos de 1.000, 10.000 e 100.000 elementos, considerando inserções em ordem crescente e decrescente. A verificação ocorreu em dois momentos: após as operações de inserção e após as operações de remoção.

Em todos os cenários, as cinco propriedades foram aprovadas, indicando que a estrutura permaneceu válida após as modificações.

Esses resultados demonstram que os mecanismos de balanceamento implementados estão funcionando corretamente, preservando as propriedades fundamentais da Árvore Rubro-Negra mesmo diante de diferentes quantidades e ordens de inserção.

---

### 10.5 Teste de persistência

![Tabela de comparação do experimento de persistência](./resultados/graficos/tabela_persistencia.png)

O experimento de persistência teve como objetivo verificar se a estrutura da Árvore Rubro-Negra poderia ser armazenada em arquivo binário e posteriormente reconstruída sem perda de informações.

Foram realizados testes com árvores contendo 1.000, 10.000 e 100.000 elementos. Em cada cenário, a árvore original foi salva em arquivo binário e, posteriormente, carregada em uma nova estrutura.

A comparação entre as árvores original e reconstruída considerou a altura, a quantidade de nós e a identidade estrutural, incluindo a organização dos nós e suas respectivas cores.

Os resultados demonstraram que, em todos os cenários, as alturas e as quantidades de nós permaneceram iguais após o carregamento. Além disso, a comparação estrutural confirmou que as árvores reconstruídas eram idênticas às originais.

Portanto, o experimento demonstrou que o processo de serialização e desserialização preserva corretamente a estrutura da Árvore Rubro-Negra, permitindo armazenar e recuperar os dados sem comprometer suas propriedades.

---

### 10.6 Análise geral dos resultados

Considerando os resultados apresentados, observa-se que a Árvore Rubro-Negra apresenta vantagens significativas em relação à ABB convencional quando submetida a sequências ordenadas de inserção.

A ABB apresentou crescimento linear de altura nos cenários avaliados, atingindo uma estrutura degenerada. Esse comportamento afetou diretamente o desempenho das operações de busca, inserção e remoção, provocando aumentos expressivos nos tempos médios e totais.

Por outro lado, a Árvore Rubro-Negra manteve alturas reduzidas em todos os experimentos, com valores de 17, 24 e 31 para conjuntos de 1.000, 10.000 e 100.000 elementos, respectivamente. Os resultados também permaneceram dentro do limite teórico de altura dessa estrutura.

Os testes de propriedades demonstraram que a implementação preservou todas as condições necessárias após as operações de inserção e remoção. Além disso, o teste de persistência confirmou que as árvores puderam ser salvas e recuperadas sem alterações em sua estrutura, altura ou quantidade de nós.

Outro resultado relevante foi a média de rotações, que permaneceu próxima de uma rotação por inserção, mesmo com o aumento da quantidade de elementos. Isso demonstra que o balanceamento foi mantido sem um crescimento expressivo dessa média.

Portanto, os experimentos demonstram que a Árvore Rubro-Negra é uma estrutura mais eficiente e previsível para operações de busca, inserção e remoção nos cenários avaliados, especialmente quando comparada a uma ABB convencional submetida a sequências ordenadas de inserção.