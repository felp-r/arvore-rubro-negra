#include <iostream>
#include <vector>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/persistencia.hpp"
#include "../../include/arvore_rn/verificacao.hpp"
#include "../comum/gerador_dados.hpp"

using namespace std;

// Compara recursivamente duas arvores (chaves, cores, estrutura e ponteiros pai)
bool arvores_identicas(ArvoreRN *a1, NoFLA *n1, ArvoreRN *a2, NoFLA *n2){
    if(n1 == a1->NIL && n2 == a2->NIL) return true;
    if(n1 == a1->NIL || n2 == a2->NIL) return false;

    // Verifica chave e cor
    if(n1->chave != n2->chave) return false;
    if(n1->cor != n2->cor) return false;

    // Verifica se os ponteiros para o pai foram reconstruidos corretamente
    if(n2->pai != a2->NIL && n2->pai->chave != n1->pai->chave) return false;
    if((n2->pai == a2->NIL) != (n1->pai == a1->NIL)) return false;

    return arvores_identicas(a1, n1->esq, a2, n2->esq) &&
           arvores_identicas(a1, n1->dir, a2, n2->dir);
}

int main(){
    const int N = 10000;
    const string arquivo_bin = "arvore_10k.bin";

    // Cria e preenche a arvore original com 10.000 nos
    ArvoreRN *original = criar_arvore();
    vector<int> dados = valores(N, true);

    for(int v : dados){
        inserir(original, v);
    }

    // Salva a arvore em disco (serializacao binaria)
    salvar_arvore(original, arquivo_bin);

    // Carrega a arvore em uma nova estrutura
    ArvoreRN *carregada = criar_arvore();
    carregar_arvore(carregada, arquivo_bin);

    // Compara metricas e estrutura entre a original e a carregada
    int alt_orig = altura(original);
    int alt_carr = altura(carregada);
    int nos_orig = nro_nos(original);
    int nos_carr = nro_nos(carregada);
    bool identicas = arvores_identicas(original, original->Raiz, carregada, carregada->Raiz);
    bool valida = verificar_arvore(carregada);

    cout << "===== TESTE DE PERSISTENCIA (N = " << N << ") =====\n";
    cout << "Altura   -> Original: " << alt_orig << " | Carregada: " << alt_carr << "\n";
    cout << "Qtd Nos  -> Original: " << nos_orig << " | Carregada: " << nos_carr << "\n";
    cout << "Estrutura, chaves, cores e pais identicos: " << (identicas ? "SIM" : "NAO") << "\n";
    cout << "5 Propriedades validas apos carregar:      " << (valida ? "SIM" : "NAO") << "\n";

    // Libera memoria
    liberar_arvore(original);
    liberar_arvore(carregada);

    return (identicas && valida && alt_orig == alt_carr && nos_orig == nos_carr) ? 0 : 1;
}