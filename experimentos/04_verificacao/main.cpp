#include <iostream>
#include <vector>
#include <string>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/remocao.hpp"
#include "../../include/arvore_rn/verificacao.hpp"

#include "../comum/gerador_dados.hpp"
#include "../comum/csv.hpp"

using namespace std;

// Verifica individualmente as 5 propriedades e registra o resultado
void avaliar_e_registrar(ArvoreRN *arvore, int quantidade, string ordem, string etapa){
    bool p1 = verificar_propriedade1(arvore);
    bool p2 = verificar_propriedade2(arvore);
    bool p3 = verificar_propriedade3(arvore);
    bool p4 = verificar_propriedade4(arvore);
    bool p5 = (verificar_propriedade5(arvore) != -1);
    bool valida = verificar_arvore(arvore);

    cout << "N = " << quantidade << " (" << ordem << ") [" << etapa << "] -> "
         << (valida ? "VALIDA" : "INVALIDA") << "\n";

    salvar_csv(
        "resultados/dados/verificacao.csv",
        "quantidade,ordem,etapa,prop1,prop2,prop3,prop4,prop5,valida",
        {
            to_string(quantidade),
            ordem,
            etapa,
            to_string(p1),
            to_string(p2),
            to_string(p3),
            to_string(p4),
            to_string(p5),
            to_string(valida)
        }
    );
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

    // 2. Remove metade dos nos e verifica novamente
    for(int i = 0; i < quantidade; i += 2){
        NoFLA *no = buscar(arvore, dados[i]);

        if(no != arvore->NIL){
            remover(arvore, no);
        }
    }

    avaliar_e_registrar(arvore, quantidade, ordem, "apos_remocao");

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