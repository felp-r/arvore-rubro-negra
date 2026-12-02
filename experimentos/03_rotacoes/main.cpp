#include <iostream>
#include <vector>
#include <string>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/rotacao.hpp"

#include "../comum/gerador_dados.hpp"
#include "../comum/csv.hpp"

using namespace std;

// Insere os elementos e contabiliza as rotacoes realizadas
void testar_rotacoes(int quantidade, bool crescente){
    ArvoreRN *arvore = criar_arvore();
    vector<int> dados = valores(quantidade, crescente);
    string ordem = (crescente ? "crescente" : "decrescente");

    // Zera o contador global antes de iniciar as insercoes
    total_rotacoes = 0;

    for(int v : dados){
        inserir(arvore, v);
    }

    double media = (double)total_rotacoes / quantidade;

    cout << "N = " << quantidade << " (" << ordem << ") -> "
         << "Total de rotacoes: " << total_rotacoes
         << " | Media por insercao: " << media << "\n";

    salvar_csv(
        "resultados/dados/rotacoes.csv",
        "quantidade,ordem,total_rotacoes,media_por_insercao",
        {
            to_string(quantidade),
            ordem,
            to_string(total_rotacoes),
            to_string(media)
        }
    );

    liberar_arvore(arvore);
}

int main(){
    int tamanhos[] = {1000, 10000, 100000};

    for(int n : tamanhos){
        testar_rotacoes(n, true);
        testar_rotacoes(n, false);
    }

    return 0;
}