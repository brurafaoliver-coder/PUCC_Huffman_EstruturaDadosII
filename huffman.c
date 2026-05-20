#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

// Criar um novo nó da árvore de Huffman
NoHuffman *criar_no(U8 byte, U64 frequencia, NoHuffman *esquerda, NoHuffman *direita) {
    NoHuffman *no = (NoHuffman *)malloc(sizeof(NoHuffman));
    if (no == NULL) return NULL;
    
    no->byte = byte;
    no->frequencia = frequencia;
    no->esquerda = esquerda;
    no->direita = direita;
    
    return no;
}

// Liberar a memória da árvore de Huffman 
void liberar_arvore(NoHuffman *no) {
    if (no == NULL) return;
    
    liberar_arvore(no->esquerda);
    liberar_arvore(no->direita);
    free(no);
}

// Construir a árvore de Huffman a partir da tabela de frequências
void construir_arvore_huffman(Tabela_de_frequencias *tab, NoHuffman **raiz) {
    // Organiza os nós não nulos no início do vetor
    junte_nodos_no_inicio_do_vetor(tab);
    
    U16 n = tab->quantidade_de_posicoes_preenchidas;
    if (n == 0) {
        *raiz = NULL;
        return;
    }

    // Caso especial: apenas um byte diferente no arquivo
    if (n == 1) {
        Ptr_de_no_de_arvore_binaria no_tab = tab->vetor[0];
        // Cria um nó pai fictício para que o único byte tenha um código (bit '0')
        *raiz = criar_no(0, no_tab->informacao.frequencia, 
                         criar_no(no_tab->informacao.byte, no_tab->informacao.frequencia, NULL, NULL), 
                         NULL);
        return;
    }

    NoHuffman **nos = (NoHuffman **)malloc(n * sizeof(NoHuffman *));
    for (U16 i = 0; i < n; i++) {
        Ptr_de_no_de_arvore_binaria no_tab = tab->vetor[i];
        nos[i] = criar_no(no_tab->informacao.byte, no_tab->informacao.frequencia, NULL, NULL);
    }
    
    // Construção da árvore de Huffman
    while (n > 1) {
        // Encontra os dois nós com menores frequências
        U16 min1 = 0, min2 = 1;
        if (nos[min1]->frequencia > nos[min2]->frequencia) {
            U16 temp = min1;
            min1 = min2;
            min2 = temp;
        }
        
        for (U16 i = 2; i < n; i++) {
            if (nos[i]->frequencia < nos[min1]->frequencia) {// Novo menor encontrado
                min2 = min1; // O antigo min1 se torna min2
                min1 = i;// min1 é atualizado para o novo menor
            } else if (nos[i]->frequencia < nos[min2]->frequencia) {// Novo segundo menor encontrado
                min2 = i;// min1 permanece o mesmo
            }
        }
        
        // Cria novo nó combinando os dois menores
        NoHuffman *novo_no = criar_no(0, nos[min1]->frequencia + nos[min2]->frequencia, nos[min1], nos[min2]);
        
        // Atualização da lista de nós
        if (min1 < min2) { // Garante que o nó com menor frequência fique na posição min1 para manter a ordem
            nos[min1] = novo_no; // Substitui o nó min1 pelo novo nó
            nos[min2] = nos[n - 1];// Move o último nó para a posição min2
        } else {
            nos[min2] = novo_no;// Substitui o nó min2 pelo novo nó
            nos[min1] = nos[n - 1];// Move o último nó para a posição min1
        }
        n--;
    }
    
    *raiz = nos[0];
    free(nos);
}

// Gerar os códigos de Huffman para cada byte
void gerar_codigos(NoHuffman *no, Codigo *codigo_atual, Codigo *tabela_codigos[256]) {
    if (no == NULL) return;
    
    // Se for nó folha, armazena o código na tabela
    if (no->esquerda == NULL && no->direita == NULL) {
        Codigo *copia = (Codigo *)malloc(sizeof(Codigo));
        if (!clone(*codigo_atual, copia)) {
            printf("Erro ao clonar código\n");
            exit(1);
        }
        tabela_codigos[no->byte] = copia;
        return;
    }
    
    // Vai para esquerda (adiciona 0)
    if (no->esquerda != NULL) {
        adiciona_bit(codigo_atual, 0);
        gerar_codigos(no->esquerda, codigo_atual, tabela_codigos);
        joga_fora_bit(codigo_atual);
    }
    
    // Vai para direita (adiciona 1)
    if (no->direita != NULL) {
        adiciona_bit(codigo_atual, 1);
        gerar_codigos(no->direita, codigo_atual, tabela_codigos);
        joga_fora_bit(codigo_atual);
    }
}