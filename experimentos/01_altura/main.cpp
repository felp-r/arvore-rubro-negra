#include <iostream>
#include <vector>
#include <string>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_abb/abb.hpp"

#include "../comum/gerador_dados.hpp"
#include "../comum/csv.hpp"

using namespace std;

// Executa um cenário para uma quantidade de nos
void testar_altura(int quantidade, bool crescente){
    ArvoreRN *arvore_rn = criar_arvore();
    ArvoreABB *arvore_abb = criar_arvore_abb();

    vector<int> sequencia_valores = valores(quantidade, crescente);

    for(const auto& i : sequencia_valores){
        inserir(arvore_rn, i);
        inserir_abb(arvore_abb, i);
    }

    string ordem = (crescente ? "crescente" : "decrescente");
    int altura_rn = altura(arvore_rn);
    int altura_abb_comum = altura_abb(arvore_abb);

    cout << "\nAltura das arvores em ordem " << ordem << "\n";
    cout << "Arvore Rubro-Negra: " << altura_rn << "\n";
    cout << "Arvore de Busca Binária: " << altura_abb_comum << "\n";

    salvar_csv(
        "resultados/dados/altura.csv",
        "quantidade,ordem,altura_rn,altura_abb",
        {
            to_string(quantidade),
            ordem,
            to_string(altura_rn),
            to_string(altura_abb_comum)
        }
    );

    liberar_arvore(arvore_rn);
    liberar_arvore_abb(arvore_abb);
}

int main(void){
    int tamanhos[] = {1000, 10000, 100000};
    
    for(int n : tamanhos){
        testar_altura(n, true);
        testar_altura(n, false);
    }

    return 0;
}