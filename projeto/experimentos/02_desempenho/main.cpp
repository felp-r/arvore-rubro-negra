#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/remocao.hpp"
#include "../../include/arvore_abb/abb.hpp"

#include "../comum/medicao_tempo.hpp"
#include "../comum/gerador_dados.hpp"

using namespace std;

// Registra os tempos de execucao no arquivo CSV
void salvar_tempo_csv(int quantidade, string ordem, string operacao,
                      double total_rn_ms, double media_rn_ms,
                      double total_abb_ms, double media_abb_ms){
    string caminho = "resultados/dados/tempos.csv";

    // Verifica se o arquivo ja existe
    ifstream teste(caminho);
    bool existe = teste.good();
    teste.close();

    // Abre o arquivo em modo append
    ofstream arquivo(caminho, ios::app);
    if(!arquivo.is_open()){
        cout << "Erro ao abrir o arquivo " << caminho << "\n";
        return;
    }

    // Escreve o cabecalho se for a primeira escrita
    if(!existe){
        arquivo << "quantidade,ordem,operacao,total_rn_ms,media_rn_ms,total_abb_ms,media_abb_ms\n";
    }

    arquivo << quantidade << ","
            << ordem << ","
            << operacao << ","
            << total_rn_ms << ","
            << media_rn_ms << ","
            << total_abb_ms << ","
            << media_abb_ms << "\n";

    arquivo.close();
}

// Executa o benchmark completo (insercao, busca e remocao) para uma instancia
void executar_desempenho(int quantidade, bool crescente){
    ArvoreRN *arvore_rn = criar_arvore();
    ArvoreABB *arvore_abb = criar_arvore_abb();

    vector<int> dados = valores(quantidade, crescente);
    string ordem = (crescente ? "crescente" : "decrescente");

    // 1. Medicao de Insercao
    auto ini = Relogio::now();
    for(int v : dados){
        inserir(arvore_rn, v);
    }
    auto fim = Relogio::now();
    double ins_rn = calcular_tempo_ms(ini, fim);

    ini = Relogio::now();
    for(int v : dados){
        inserir_abb(arvore_abb, v);
    }
    fim = Relogio::now();
    double ins_abb = calcular_tempo_ms(ini, fim);

    salvar_tempo_csv(quantidade, ordem, "insercao", ins_rn, ins_rn / quantidade, ins_abb, ins_abb / quantidade);

    // 2. Medicao de Busca
    ini = Relogio::now();
    for(int v : dados){
        buscar(arvore_rn, v);
    }
    fim = Relogio::now();
    double bus_rn = calcular_tempo_ms(ini, fim);

    ini = Relogio::now();
    for(int v : dados){
        busca_abb(arvore_abb, v);
    }
    fim = Relogio::now();
    double bus_abb = calcular_tempo_ms(ini, fim);

    salvar_tempo_csv(quantidade, ordem, "busca", bus_rn, bus_rn / quantidade, bus_abb, bus_abb / quantidade);

    // 3. Medicao de Remocao
    ini = Relogio::now();
    for(int v : dados){
        NoFLA *no = buscar(arvore_rn, v);
        if(no != arvore_rn->NIL){
            remover(arvore_rn, no);
        }
    }
    fim = Relogio::now();
    double rem_rn = calcular_tempo_ms(ini, fim);

    ini = Relogio::now();
    for(int v : dados){
        arvore_abb->Raiz = remover_abb(arvore_abb, arvore_abb->Raiz, v);
    }
    fim = Relogio::now();
    double rem_abb = calcular_tempo_ms(ini, fim);

    salvar_tempo_csv(quantidade, ordem, "remocao", rem_rn, rem_rn / quantidade, rem_abb, rem_abb / quantidade);

    cout << "\n[N = " << quantidade << " | " << ordem << "]\n";
    cout << "Insercao -> RN: " << ins_rn << " ms (" << ins_rn / quantidade << " ms/op) | ABB: " << ins_abb << " ms\n";
    cout << "Busca    -> RN: " << bus_rn << " ms (" << bus_rn / quantidade << " ms/op) | ABB: " << bus_abb << " ms\n";
    cout << "Remocao  -> RN: " << rem_rn << " ms (" << rem_rn / quantidade << " ms/op) | ABB: " << rem_abb << " ms\n";

    // Libera a memoria alocada
    liberar_arvore(arvore_rn);
    liberar_arvore_abb(arvore_abb);
}

int main(){
    int tamanhos[] = {1000, 10000, 100000};

    for(int n : tamanhos){
        executar_desempenho(n, true);
        executar_desempenho(n, false);
    }

    return 0;
}