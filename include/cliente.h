#ifndef CLIENTE_H
#define CLIENTE_H

#include "pilha_carrinhos.h"

typedef struct Produto {
    int id_produto;
    struct Produto* proximo;
} Produto;

typedef struct {
    int id;
    int total_itens;
    int tempo_atendimento;
    Carrinho carrinho_usado;
    Produto* compras;      
} Cliente;

Cliente criarClienteVazio(int id);
void liberarComprasCliente(Cliente* cliente);

#endif