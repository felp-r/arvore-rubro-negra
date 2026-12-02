#include <iostream>
#include <vector>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/persistencia.hpp"
#include "../../include/arvore_rn/verificacao.hpp"

#include "../comum/gerador_dados.hpp"
#include "../comum/csv.hpp"

using namespace std;

// Compara recursivamente duas arvores
bool arvores_identicas(ArvoreRN *a1, NoFLA *n1, ArvoreRN *a2, NoFLA *n2){

    if(n1 == a1->NIL && n2 == a2->NIL) return true;
    if(n1 == a1->NIL || n2 == a2->NIL) return false;

    if(n1->chave != n2->chave) return false;
    if(n1->cor != n2->cor) return false;

    if(n2->pai != a2->NIL && n2->pai->chave != n1->pai->chave) return false;
    if((n2->pai == a2->NIL) != (n1->pai == a1->NIL)) return false;

    return arvores_identicas(a1, n1->esq, a2, n2->esq) &&
           arvores_identicas(a1, n1->dir, a2, n2->dir);
}


// Executa o teste para uma quantidade N
bool testar_persistencia(int N){

    string sufixo = to_string(N / 1000) + "k";
    string arquivo_bin = "arvore_" + sufixo;

    // Cria e preenche a arvore original
    ArvoreRN *original = criar_arvore();

    vector<int> dados = valores(N, true);

    for(int v : dados){
        inserir(original, v);
    }

    // Salva a arvore
    salvar_arvore(original, arquivo_bin);

    // Carrega em uma nova estrutura
    ArvoreRN *carregada = criar_arvore();
    carregar_arvore(carregada, arquivo_bin);

    // Calcula metricas
    int alt_orig = altura(original);
    int alt_carr = altura(carregada);

    int nos_orig = nro_nos(original);
    int nos_carr = nro_nos(carregada);

    bool identicas = arvores_identicas(
        original, original->Raiz,
        carregada, carregada->Raiz
    );

    bool valida = verificar_arvore(carregada);

    // Salva no mesmo CSV
    salvar_csv(
        "resultados/dados/persistencia.csv",
        "quantidade,altura_original,altura_carregada,nos_original,nos_carregada,arvores_identicas,arvore_carregada_valida",
        {
            to_string(N),
            to_string(alt_orig),
            to_string(alt_carr),
            to_string(nos_orig),
            to_string(nos_carr),
            identicas ? "1" : "0",
            valida ? "1" : "0"
        }
    );

    // Exibe resultados
    cout << "TESTE DE PERSISTENCIA (N = " << N << ")\n";

    cout << "Altura -> Original: " << alt_orig
         << " | Carregada: " << alt_carr << "\n";

    cout << "Qtd Nos -> Original: " << nos_orig
         << " | Carregada: " << nos_carr << "\n";

    cout << "Estrutura identica: " << (identicas ? "SIM" : "NAO") << "\n";
    cout << "Propriedades validas: " << (valida ? "SIM" : "NAO") << "\n";

    liberar_arvore(original);
    liberar_arvore(carregada);

    return (identicas && valida &&
            alt_orig == alt_carr &&
            nos_orig == nos_carr);
}


int main(){

    int tamanhos[] = {1000, 10000, 100000};

    bool todos_validos = true;

    for(int N : tamanhos){
        if(!testar_persistencia(N)){
            todos_validos = false;
        }
    }

    cout << "\nTodos os testes aprovados: "
         << (todos_validos ? "SIM" : "NAO") << "\n";

    return 0;
}