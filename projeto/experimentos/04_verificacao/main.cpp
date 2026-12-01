#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/remocao.hpp"
#include "../../include/arvore_rn/verificacao.hpp"
#include "../comum/gerador_dados.hpp"

using namespace std;

// Salva o status de cada uma das 5 propriedades no CSV
void salvar_verificacao_csv(int quantidade, string ordem, string etapa,
                            bool p1, bool p2, bool p3, bool p4, bool p5, bool valida){
    string caminho = "resultados/dados/verificacao.csv";

    ifstream teste(caminho);
    bool existe = teste.good();
    teste.close();

    ofstream arquivo(caminho, ios::app);
    if(!arquivo.is_open()){
        cout << "Erro ao abrir o arquivo " << caminho << "\n";
        return;
    }

    if(!existe){
        arquivo << "quantidade,ordem,etapa,prop1,prop2,prop3,prop4,prop5,valida\n";
    }

    arquivo << quantidade << ","
            << ordem << ","
            << etapa << ","
            << (p1 ? 1 : 0) << ","
            << (p2 ? 1 : 0) << ","
            << (p3 ? 1 : 0) << ","
            << (p4 ? 1 : 0) << ","
            << (p5 ? 1 : 0) << ","
            << (valida ? 1 : 0) << "\n";

    arquivo.close();
}

// Verifica individualmente as 5 propriedades e registra o resultado
void avaliar_e_registrar(ArvoreRN *arvore, int quantidade, string ordem, string etapa){
    bool p1 = verificar_propriedade1(arvore);
    bool p2 = verificar_propriedade2(arvore);
    bool p3 = verificar_propriedade3(arvore);
    bool p4 = verificar_propriedade4(arvore);
    bool p5 = (verificar_propriedade5(arvore) != -1);
    bool valida = verificar_arvore(arvore);

    cout << "N = " << quantidade << " (" << ordem << ") [" << etapa << "] -> "
         << (valida ? "VALIDA (100%)" : "INVALIDA") << "\n";

    salvar_verificacao_csv(quantidade, ordem, etapa, p1, p2, p3, p4, p5, valida);
}

// Testa a integridade da arvore apos insercoes e apos remocoes
void testar_verificacao(int quantidade, bool crescente){
    ArvoreRN *arvore = criar_arvore();
    vector<int> dados = valores(quantidade, crescente);
    string ordem = (crescente ? "crescente" : "decrescente");

    // 1. Verifica apos inserir todos os nos
    for(int v : dados){
        inserir(arvore, v);
    }
    avaliar_e_registrar(arvore, quantidade, ordem, "apos_insercao");

    // 2. Remove metade dos nos (indices pares) e verifica novamente
    for(int i = 0; i < quantidade; i += 2){
        NoFLA *no = buscar(arvore, dados[i]);
        if(no != arvore->NIL){
            remover(arvore, no);
        }
    }
    avaliar_e_registrar(arvore, quantidade, ordem, "apos_remocao_50pct");

    liberar_arvore(arvore);
}

int main(){
    int tamanhos[] = {1000, 10000, 100000};

    for(int n : tamanhos){
        testar_verificacao(n, true);
        testar_verificacao(n, false);
    }

    return 0;
}