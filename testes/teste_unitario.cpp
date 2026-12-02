
#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>
#include <random>
#include <utility>

#include "../include/arvore_rn/arvore_rn.hpp"
#include "../include/arvore_rn/insercao.hpp"
#include "../include/arvore_rn/busca.hpp"
#include "../include/arvore_rn/remocao.hpp"
#include "../include/arvore_rn/verificacao.hpp"
#include "../include/arvore_rn/persistencia.hpp"

using namespace std;

// Funcoes auxiliares

void verificar_propriedades(ArvoreRN *arvore){
    assert(verificar_arvore(arvore));
}

void coletar_nos(
    ArvoreRN *arvore,
    NoFLA *no,
    vector<pair<int, Cor>> &resultado
){
    if(no == arvore->NIL){
        return;
    }

    coletar_nos(arvore, no->esq, resultado);

    resultado.push_back({no->chave, no->cor});

    coletar_nos(arvore, no->dir, resultado);
}

vector<pair<int, Cor>> obter_chaves_e_cores(ArvoreRN *arvore){
    vector<pair<int, Cor>> resultado;

    coletar_nos(arvore, arvore->Raiz, resultado);

    return resultado;
}

vector<int> obter_chaves(ArvoreRN *arvore){
    vector<int> resultado;

    for(const auto &par : obter_chaves_e_cores(arvore)){
        resultado.push_back(par.first);
    }

    return resultado;
}

void inserir_e_verificar(ArvoreRN *arvore, int chave){
    inserir(arvore, chave);
    verificar_propriedades(arvore);
}

void remover_e_verificar(ArvoreRN *arvore, int chave){
    NoFLA *no = buscar(arvore, chave);

    assert(no != arvore->NIL);

    remover(arvore, no);

    assert(buscar(arvore, chave) == arvore->NIL);
    verificar_propriedades(arvore);
}

// Teste de criacao

void teste_criacao(){
    cout << "Teste de criacao...\n";

    ArvoreRN *arvore = criar_arvore();

    assert(arvore != nullptr);
    assert(arvore->NIL != nullptr);
    assert(arvore->Raiz == arvore->NIL);

    assert(nro_nos(arvore) == 0);
    assert(altura(arvore) == 0);

    verificar_propriedades(arvore);

    liberar_arvore(arvore);
}

// Teste de insercao de um unico no

void teste_insercao_unica(){
    cout << "Teste de insercao unica...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 10);

    assert(arvore->Raiz != arvore->NIL);
    assert(arvore->Raiz->chave == 10);
    assert(arvore->Raiz->cor == PRETO);

    assert(nro_nos(arvore) == 1);
    assert(buscar(arvore, 10) != arvore->NIL);

    liberar_arvore(arvore);
}

// Testes de rotacao e recoloracao

void teste_rotacao_esquerda(){
    cout << "Teste de rotacao a esquerda...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 10);
    inserir_e_verificar(arvore, 20);
    inserir_e_verificar(arvore, 30);

    assert(arvore->Raiz->chave == 20);
    assert(arvore->Raiz->esq->chave == 10);
    assert(arvore->Raiz->dir->chave == 30);

    assert(nro_nos(arvore) == 3);

    liberar_arvore(arvore);
}

void teste_rotacao_direita(){
    cout << "Teste de rotacao a direita...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 30);
    inserir_e_verificar(arvore, 20);
    inserir_e_verificar(arvore, 10);

    assert(arvore->Raiz->chave == 20);
    assert(arvore->Raiz->esq->chave == 10);
    assert(arvore->Raiz->dir->chave == 30);

    liberar_arvore(arvore);
}

void teste_rotacao_dupla(){
    cout << "Teste de rotacao dupla...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 30);
    inserir_e_verificar(arvore, 10);
    inserir_e_verificar(arvore, 20);

    assert(arvore->Raiz->chave == 20);
    assert(arvore->Raiz->esq->chave == 10);
    assert(arvore->Raiz->dir->chave == 30);

    liberar_arvore(arvore);
}

void teste_recoloracao(){
    cout << "Teste de recoloracao...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {10, 5, 15, 1};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    assert(arvore->Raiz->cor == PRETO);
    assert(nro_nos(arvore) == 4);

    liberar_arvore(arvore);
}

// Testes de insercao em diferentes ordens

void teste_insercao_crescente(){
    cout << "Teste de insercao crescente...\n";

    ArvoreRN *arvore = criar_arvore();

    for(int i = 1; i <= 100; i++){
        inserir_e_verificar(arvore, i);
    }

    assert(nro_nos(arvore) == 100);

    liberar_arvore(arvore);
}

void teste_insercao_decrescente(){
    cout << "Teste de insercao decrescente...\n";

    ArvoreRN *arvore = criar_arvore();

    for(int i = 100; i >= 1; i--){
        inserir_e_verificar(arvore, i);
    }

    assert(nro_nos(arvore) == 100);

    liberar_arvore(arvore);
}

// Teste de busca, minimo e maximo
void teste_busca_minimo_maximo(){
    cout << "Teste de busca, minimo e maximo...\n";

    ArvoreRN *arvore = criar_arvore();

    assert(buscar(arvore, 10) == arvore->NIL);

    int chaves[] = {50, 30, 70, 20, 40, 60, 80};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    assert(buscar(arvore, 50) != arvore->NIL);
    assert(buscar(arvore, 20) != arvore->NIL);
    assert(buscar(arvore, 80) != arvore->NIL);

    assert(buscar(arvore, 10) == arvore->NIL);
    assert(buscar(arvore, 90) == arvore->NIL);

    assert(minimo(arvore)->chave == 20);
    assert(maximo(arvore)->chave == 80);

    assert(nro_nos(arvore) == 7);

    liberar_arvore(arvore);
}

// Teste de chaves negativas e zero
void teste_chaves_negativas_zero(){
    cout << "Teste de chaves negativas e zero...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {0, -10, 10, -20, 20};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    assert(buscar(arvore, 0) != arvore->NIL);
    assert(buscar(arvore, -10) != arvore->NIL);
    assert(buscar(arvore, 20) != arvore->NIL);

    assert(minimo(arvore)->chave == -20);
    assert(maximo(arvore)->chave == 20);

    assert(nro_nos(arvore) == 5);

    liberar_arvore(arvore);
}

// Teste de chaves duplicadas
void teste_chaves_duplicadas(){
    cout << "Teste de chaves duplicadas...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 10);
    inserir_e_verificar(arvore, 10);
    inserir_e_verificar(arvore, 20);
    inserir_e_verificar(arvore, 20);

    assert(nro_nos(arvore) == 2);

    assert(buscar(arvore, 10) != arvore->NIL);
    assert(buscar(arvore, 20) != arvore->NIL);

    liberar_arvore(arvore);
}

// Testes de remocao

void teste_remocao_arvore_vazia(){
    cout << "Teste de remocao em arvore vazia...\n";

    ArvoreRN *arvore = criar_arvore();

    assert(arvore->Raiz == arvore->NIL);
    assert(nro_nos(arvore) == 0);

    verificar_propriedades(arvore);

    liberar_arvore(arvore);
}

void teste_remocao_unico_no(){
    cout << "Teste de remocao do unico no...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 10);
    remover_e_verificar(arvore, 10);

    assert(arvore->Raiz == arvore->NIL);
    assert(nro_nos(arvore) == 0);
    assert(altura(arvore) == 0);

    liberar_arvore(arvore);
}

void teste_remocao_folha(){
    cout << "Teste de remocao de folha...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {20, 10, 30};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    NoFLA *no = buscar(arvore, 10);

    assert(no != arvore->NIL);
    assert(no->esq == arvore->NIL);
    assert(no->dir == arvore->NIL);

    remover_e_verificar(arvore, 10);

    assert(nro_nos(arvore) == 2);

    liberar_arvore(arvore);
}

void teste_remocao_no_com_um_filho(){
    cout << "Teste de remocao de no com um filho...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {20, 10, 30, 25};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    NoFLA *no = buscar(arvore, 30);

    assert(no != arvore->NIL);

    assert(
        (no->esq != arvore->NIL && no->dir == arvore->NIL) ||
        (no->esq == arvore->NIL && no->dir != arvore->NIL)
    );

    remover_e_verificar(arvore, 30);

    assert(nro_nos(arvore) == 3);

    liberar_arvore(arvore);
}

void teste_remocao_no_com_dois_filhos(){
    cout << "Teste de remocao de no com dois filhos...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {20, 10, 30, 25, 40};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    NoFLA *no = buscar(arvore, 30);

    assert(no != arvore->NIL);
    assert(no->esq != arvore->NIL);
    assert(no->dir != arvore->NIL);

    remover_e_verificar(arvore, 30);

    assert(nro_nos(arvore) == 4);

    liberar_arvore(arvore);
}

void teste_remocao_raiz(){
    cout << "Teste de remocao da raiz...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {20, 10, 30, 25, 40};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    int chave_raiz = arvore->Raiz->chave;

    remover_e_verificar(arvore, chave_raiz);

    assert(nro_nos(arvore) == 4);
    assert(arvore->Raiz != arvore->NIL);
    assert(arvore->Raiz->cor == PRETO);

    liberar_arvore(arvore);
}

// Teste de remocao de todos os nos
void teste_remocao_completa(){
    cout << "Teste de remocao completa...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {50, 30, 70, 20, 40, 60, 80};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    for(int chave : chaves){
        remover_e_verificar(arvore, chave);
    }

    assert(arvore->Raiz == arvore->NIL);
    assert(nro_nos(arvore) == 0);
    assert(altura(arvore) == 0);

    liberar_arvore(arvore);
}

// Teste de persistencia
void teste_persistencia(){
    cout << "Teste de persistencia...\n";

    ArvoreRN *arvore = criar_arvore();

    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    vector<pair<int, Cor>> dados_originais =
        obter_chaves_e_cores(arvore);

    salvar_arvore(arvore, "/teste_unitario");

    ArvoreRN *arvore_lida = criar_arvore();

    carregar_arvore(arvore_lida, "/teste_unitario");

    assert(nro_nos(arvore_lida) == nro_nos(arvore));
    assert(altura(arvore_lida) == altura(arvore));

    assert(obter_chaves(arvore_lida) == obter_chaves(arvore));

    assert(
        obter_chaves_e_cores(arvore_lida) == dados_originais
    );

    verificar_propriedades(arvore_lida);

    liberar_arvore(arvore);
    liberar_arvore(arvore_lida);
}

// Teste de persistencia de arvore vazia
void teste_persistencia_arvore_vazia(){
    cout << "Teste de persistencia de arvore vazia...\n";

    ArvoreRN *arvore = criar_arvore();

    salvar_arvore(arvore, "/teste_vazia");

    ArvoreRN *arvore_lida = criar_arvore();

    carregar_arvore(arvore_lida, "/teste_vazia");

    assert(arvore_lida->Raiz == arvore_lida->NIL);
    assert(nro_nos(arvore_lida) == 0);

    verificar_propriedades(arvore_lida);

    liberar_arvore(arvore);
    liberar_arvore(arvore_lida);
}

// Teste de persistencia com um unico no
void teste_persistencia_unico_no(){
    cout << "Teste de persistencia com um unico no...\n";

    ArvoreRN *arvore = criar_arvore();

    inserir_e_verificar(arvore, 10);

    salvar_arvore(arvore, "/teste_unico");

    ArvoreRN *arvore_lida = criar_arvore();

    carregar_arvore(arvore_lida, "/teste_unico");

    assert(nro_nos(arvore_lida) == 1);
    assert(buscar(arvore_lida, 10) != arvore_lida->NIL);

    assert(
        obter_chaves_e_cores(arvore_lida) ==
        obter_chaves_e_cores(arvore)
    );

    verificar_propriedades(arvore_lida);

    liberar_arvore(arvore);
    liberar_arvore(arvore_lida);
}

// Teste de sequencia aleatoria
void teste_sequencia_aleatoria(){
    cout << "Teste de sequencia aleatoria...\n";

    ArvoreRN *arvore = criar_arvore();

    vector<int> chaves;

    for(int i = 1; i <= 1000; i++){
        chaves.push_back(i);
    }

    mt19937 gerador(42);

    shuffle(chaves.begin(), chaves.end(), gerador);

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    assert(nro_nos(arvore) == 1000);

    shuffle(chaves.begin(), chaves.end(), gerador);

    for(int chave : chaves){
        remover_e_verificar(arvore, chave);
    }

    assert(arvore->Raiz == arvore->NIL);
    assert(nro_nos(arvore) == 0);

    liberar_arvore(arvore);
}

// Teste de insercao e remocao em ordem aleatoria
void teste_sequencia_aleatoria_com_chaves_negativas(){
    cout << "Teste aleatorio com chaves negativas...\n";

    ArvoreRN *arvore = criar_arvore();

    vector<int> chaves;

    for(int i = -500; i <= 500; i++){
        chaves.push_back(i);
    }

    mt19937 gerador(123);

    shuffle(chaves.begin(), chaves.end(), gerador);

    for(int chave : chaves){
        inserir_e_verificar(arvore, chave);
    }

    assert(nro_nos(arvore) == 1001);

    shuffle(chaves.begin(), chaves.end(), gerador);

    for(int chave : chaves){
        remover_e_verificar(arvore, chave);
    }

    assert(arvore->Raiz == arvore->NIL);
    assert(nro_nos(arvore) == 0);

    liberar_arvore(arvore);
}

// Programa principal
int main(){
    cout << "Iniciando testes unitarios da Arvore Rubro-Negra...\n\n";

    teste_criacao();
    teste_insercao_unica();

    teste_rotacao_esquerda();
    teste_rotacao_direita();
    teste_rotacao_dupla();
    teste_recoloracao();

    teste_insercao_crescente();
    teste_insercao_decrescente();

    teste_busca_minimo_maximo();
    teste_chaves_negativas_zero();
    teste_chaves_duplicadas();

    teste_remocao_arvore_vazia();
    teste_remocao_unico_no();
    teste_remocao_folha();
    teste_remocao_no_com_um_filho();
    teste_remocao_no_com_dois_filhos();
    teste_remocao_raiz();
    teste_remocao_completa();

    teste_persistencia();
    teste_persistencia_arvore_vazia();
    teste_persistencia_unico_no();

    teste_sequencia_aleatoria();
    teste_sequencia_aleatoria_com_chaves_negativas();

    cout << "\nTodos os testes unitarios passaram!\n";

    return 0;
}

