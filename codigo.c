#include "codigo.h"
#include <stdlib.h>

boolean novo_codigo (Codigo* c /* por referência */)
{
    c->byte = (U8*)calloc(1, sizeof(U8));
    if (c->byte == NULL) return false;

    c->capacidade = 8;
    c->tamanho = 0;
    return true;
}

void free_codigo (Codigo* c /* por referência */)
{
    if (c->byte != NULL) free(c->byte);
    c->byte = NULL;
}

boolean adiciona_bit (Codigo* c /* por referência */,
                      U8 valor /* 0 ou 1 */)
{
    if (c->tamanho == c->capacidade)
    {
        U8* novo = (U8*)realloc(c->byte, (c->capacidade/8 + 1) * sizeof(U8));
        if (novo == NULL) return false;

        c->byte = novo;
        c->byte[c->capacidade/8] = 0; // Inicializa o novo byte com zero
        c->capacidade += 8;
    }

    int byte_index = c->tamanho / 8;
    int bit_index = c->tamanho % 8;

    // Armazena o bit da esquerda para a direita (MSB para LSB)
    // para manter consistência com a extração no compactador
    if (valor == 1)
        c->byte[byte_index] |= (1 << (7 - bit_index));

    c->tamanho++;
    return true;
}

boolean joga_fora_bit (Codigo* c /* por referência */)
{
    if (c->tamanho == 0) return false;

    c->tamanho--;
    int byte_index = c->tamanho / 8;
    int bit_index = c->tamanho % 8;
    
    // Limpa o bit que está sendo removido
    c->byte[byte_index] &= ~(1 << (7 - bit_index));

    if (c->capacidade > 8 && (c->capacidade - c->tamanho) == 8)
    {
        U8* novo = (U8*)malloc((c->capacidade/8 - 1) * sizeof(U8));
        if (novo == NULL) return false;

        for(int i = 0; i < c->tamanho/8; i++)
            novo[i] = c->byte[i];

        free(c->byte);
        c->byte = novo;
        c->capacidade -= 8;
    }
    return true;
}

boolean clone (Codigo original /* por valor */,
               Codigo* copia /* por referencia */)
{
    copia->byte = (U8*)malloc((original.capacidade/8) * sizeof(U8));
    if (copia->byte == NULL) return false;

    for(int i = 0; i < original.capacidade/8; i++)
        copia->byte[i] = original.byte[i];

    copia->capacidade = original.capacidade;
    copia->tamanho = original.tamanho;
    return true;
}
