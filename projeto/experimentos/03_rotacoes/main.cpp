#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/rotacao.hpp"
#include "../comum/gerador_dados.hpp"

using namespace std;

// Registra o total e a media de rotacoes no CSV
void salvar_rotacoes_csv(int quantidade, string ordem, long long rotacoes, double media){
    string caminho = "resultados/dados/rotacoes.csv";

    // Verifica se o arquivo ja existe
    ifstream teste(caminho);
    bool existe = teste.good();
    teste.close();

    ofstream arquivo(caminho, ios::app);
    if(!arquivo.is_open()){
        cout << "Erro ao abrir o arquivo " << caminho << "\n";
        return;
    }

    // Escreve o cabecalho caso o arquivo seja novo
    if(!existe){
        arquivo << "quantidade,ordem,total_rotacoes,media_por_insercao\n";
    }

    arquivo << quantidade << ","
            << ordem << ","
            << rotacoes << ","
            << media << "\n";

    arquivo.close();
}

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

    salvar_rotacoes_csv(quantidade, ordem, total_rotacoes, media);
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