#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <cmath>

#include "../../include/arvore_rn/arvore_rn.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/remocao.hpp"
#include "../../include/arvore_abb/abb.hpp"

#include "../comum/medicao_tempo.hpp"
#include "../comum/gerador_dados.hpp"
#include "../comum/csv.hpp"

using namespace std;

const int REPETICOES = 10;

struct ResultadoMedicao {
    double media_total;
    double media_operacao;
    double desvio_total;
    double desvio_operacao;
};

// Calcula a media e o desvio-padrao das medicoes
ResultadoMedicao calcular_estatisticas(
    const vector<double>& tempos,
    int quantidade
){
    double soma = 0.0;

    for(double tempo : tempos){
        soma += tempo;
    }

    double media = soma / tempos.size();

    double soma_quadrados = 0.0;

    for(double tempo : tempos){
        double diferenca = tempo - media;
        soma_quadrados += diferenca * diferenca;
    }

    double desvio = 0.0;

    if(tempos.size() > 1){
        desvio = sqrt(
            soma_quadrados / (tempos.size() - 1)
        );
    }

    return {
        media,
        media / quantidade,
        desvio,
        desvio / quantidade
    };
}

// Salva os resultados de uma operacao
void salvar_resultado(
    int quantidade,
    const string& ordem,
    const string& operacao,
    const ResultadoMedicao& rn,
    const ResultadoMedicao& abb
){
    salvar_csv(
        "resultados/dados/tempos.csv",
        "quantidade,ordem,operacao,repeticoes,"
        "media_total_rn_us,media_operacao_rn_us,"
        "desvio_total_rn_us,desvio_operacao_rn_us,"
        "media_total_abb_us,media_operacao_abb_us,"
        "desvio_total_abb_us,desvio_operacao_abb_us",
        {
            to_string(quantidade),
            ordem,
            operacao,
            to_string(REPETICOES),

            to_string(rn.media_total),
            to_string(rn.media_operacao),
            to_string(rn.desvio_total),
            to_string(rn.desvio_operacao),

            to_string(abb.media_total),
            to_string(abb.media_operacao),
            to_string(abb.desvio_total),
            to_string(abb.desvio_operacao)
        }
    );
}

// Executa o experimento de desempenho
void executar_desempenho(int quantidade, bool crescente){

    vector<int> dados = valores(quantidade, crescente);

    string ordem = crescente ? "crescente" : "decrescente";

    // A mesma sequencia de remocao sera usada em todas
    // as repeticoes e nas duas estruturas
    vector<int> dados_remocao = dados;

    mt19937 gerador(42);

    shuffle(
        dados_remocao.begin(),
        dados_remocao.end(),
        gerador
    );

    vector<double> tempos_ins_rn;
    vector<double> tempos_ins_abb;

    vector<double> tempos_bus_rn;
    vector<double> tempos_bus_abb;

    vector<double> tempos_rem_rn;
    vector<double> tempos_rem_abb;

    for(int repeticao = 0;
        repeticao < REPETICOES;
        repeticao++){

        ArvoreRN *arvore_rn = criar_arvore();
        ArvoreABB *arvore_abb = criar_arvore_abb();

        // 1. Insercao na ARN
        auto ini = Relogio::now();

        for(int v : dados){
            inserir(arvore_rn, v);
        }

        auto fim = Relogio::now();

        tempos_ins_rn.push_back(
            calcular_tempo_us(ini, fim)
        );

        // 2. Insercao na ABB
        ini = Relogio::now();

        for(int v : dados){
            inserir_abb(arvore_abb, v);
        }

        fim = Relogio::now();

        tempos_ins_abb.push_back(
            calcular_tempo_us(ini, fim)
        );

        // 3. Busca na ARN
        ini = Relogio::now();

        for(int v : dados){
            buscar(arvore_rn, v);
        }

        fim = Relogio::now();

        tempos_bus_rn.push_back(
            calcular_tempo_us(ini, fim)
        );

        // 4. Busca na ABB
        ini = Relogio::now();

        for(int v : dados){
            busca_abb(arvore_abb, v);
        }

        fim = Relogio::now();

        tempos_bus_abb.push_back(
            calcular_tempo_us(ini, fim)
        );

        // 5. Remocao na ARN
        ini = Relogio::now();

        for(int v : dados_remocao){
            NoFLA *no = buscar(arvore_rn, v);

            if(no != arvore_rn->NIL){
                remover(arvore_rn, no);
            }
        }

        fim = Relogio::now();

        tempos_rem_rn.push_back(
            calcular_tempo_us(ini, fim)
        );

        // 6. Remocao na ABB
        ini = Relogio::now();

        for(int v : dados_remocao){
            arvore_abb->Raiz = remover_abb(
                arvore_abb,
                arvore_abb->Raiz,
                v
            );
        }

        fim = Relogio::now();

        tempos_rem_abb.push_back(
            calcular_tempo_us(ini, fim)
        );

        // Libera as arvores desta repeticao
        liberar_arvore(arvore_rn);
        liberar_arvore_abb(arvore_abb);
    }

    // Calcula as estatisticas das medicoes
    ResultadoMedicao ins_rn =
        calcular_estatisticas(tempos_ins_rn, quantidade);

    ResultadoMedicao ins_abb =
        calcular_estatisticas(tempos_ins_abb, quantidade);

    ResultadoMedicao bus_rn =
        calcular_estatisticas(tempos_bus_rn, quantidade);

    ResultadoMedicao bus_abb =
        calcular_estatisticas(tempos_bus_abb, quantidade);

    ResultadoMedicao rem_rn =
        calcular_estatisticas(tempos_rem_rn, quantidade);

    ResultadoMedicao rem_abb =
        calcular_estatisticas(tempos_rem_abb, quantidade);

    // Salva os resultados no CSV
    salvar_resultado(
        quantidade, ordem, "insercao", ins_rn, ins_abb
    );

    salvar_resultado(
        quantidade, ordem, "busca", bus_rn, bus_abb
    );

    salvar_resultado(
        quantidade, ordem, "remocao", rem_rn, rem_abb
    );

    // Exibe os resultados
    cout << "\n[N = " << quantidade
         << " | " << ordem << "]\n";

    cout << "Repeticoes: " << REPETICOES << "\n";

    cout << "Insercao -> RN: "
         << ins_rn.media_total << " us ("
         << ins_rn.media_operacao << " us/op)"
         << " | ABB: "
         << ins_abb.media_total << " us ("
         << ins_abb.media_operacao << " us/op)\n";

    cout << "Busca    -> RN: "
         << bus_rn.media_total << " us ("
         << bus_rn.media_operacao << " us/op)"
         << " | ABB: "
         << bus_abb.media_total << " us ("
         << bus_abb.media_operacao << " us/op)\n";

    cout << "Remocao  -> RN: "
         << rem_rn.media_total << " us ("
         << rem_rn.media_operacao << " us/op)"
         << " | ABB: "
         << rem_abb.media_total << " us ("
         << rem_abb.media_operacao << " us/op)\n";

    cout << "Desvio-padrao da insercao -> RN: "
         << ins_rn.desvio_total
         << " us | ABB: "
         << ins_abb.desvio_total << " us\n";

    cout << "Desvio-padrao da busca -> RN: "
         << bus_rn.desvio_total
         << " us | ABB: "
         << bus_abb.desvio_total << " us\n";

    cout << "Desvio-padrao da remocao -> RN: "
         << rem_rn.desvio_total
         << " us | ABB: "
         << rem_abb.desvio_total << " us\n";
}

int main(){

    int tamanhos[] = {1000, 10000, 100000};

    for(int n : tamanhos){
        executar_desempenho(n, true);
        executar_desempenho(n, false);
    }

    return 0;
}
