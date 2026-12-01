#include <iostream>
#include <cassert>

#include "../include/arvore_rn/arvore_rn.hpp"
#include "../include/arvore_rn/insercao.hpp"
#include "../include/arvore_rn/busca.hpp"
#include "../include/arvore_rn/remocao.hpp"
#include "../include/arvore_rn/verificacao.hpp"
#include "../include/arvore_rn/persistencia.hpp"

using namespace std;

int main(){
    cout << "Iniciando testes unitarios da Arvore Rubro-Negra...\n";

    // 1. Teste de criacao
    ArvoreRN *arvore = criar_arvore();
    assert(arvore != nullptr);
    assert(arvore->Raiz == arvore->NIL);
    assert(verificar_arvore(arvore) == true);

    // 2. Teste de insercao e manutencao das 5 propriedades
    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    for(int c : chaves){
        inserir(arvore, c);
        assert(verificar_arvore(arvore) == true);
    }
    assert(nro_nos(arvore) == 11);

    // 3. Teste de busca, minimo e maximo
    assert(buscar(arvore, 40) != arvore->NIL);
    assert(buscar(arvore, 999) == arvore->NIL);
    assert(minimo(arvore)->chave == 10);
    assert(maximo(arvore)->chave == 80);

    // 4. Teste de persistencia binaria (salvar e carregar)
    salvar_arvore(arvore, "/teste_unitario.bin");
    ArvoreRN *arvore_lida = criar_arvore();
    carregar_arvore(arvore_lida, "/teste_unitario.bin");
    assert(nro_nos(arvore_lida) == 11);
    assert(altura(arvore_lida) == altura(arvore));
    assert(verificar_arvore(arvore_lida) == true);

    // 5. Teste de remocao (folha, no com 1 filho, no com 2 filhos e raiz)
    int remover_lista[] = {10, 20, 50, 30, 70};
    for(int r : remover_lista){
        NoFLA *no = buscar(arvore, r);
        assert(no != arvore->NIL);
        remover(arvore, no);
        assert(buscar(arvore, r) == arvore->NIL);
        assert(verificar_arvore(arvore) == true);
    }
    assert(nro_nos(arvore) == 6);

    // 6. Liberacao de memoria
    liberar_arvore(arvore);
    liberar_arvore(arvore_lida);

    cout << "Todos os testes unitarios passaram com sucesso!\n";
    return 0;
}