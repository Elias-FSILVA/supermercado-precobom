#include <conio.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "caixa.h"
#include "pilha_carrinhos.h" 

static int encerramentoSolicitado(void) {
    if (!_kbhit()) {
        return 0;
    }

    int tecla = _getch();
    return tecla == 'q' || tecla == 'Q';
}

static FILE *abrirRelatorio(char caminho[], size_t tamanho) {
    time_t agora = time(NULL);
    struct tm horario;

    localtime_s(&horario, &agora);
    _mkdir("relatorios");

    strftime(caminho, tamanho,
             "relatorios/simulacao_%Y%m%d_%H%M%S.txt",
             &horario);

    return fopen(caminho, "w");
}

int main(void) {
    char caminho_relatorio[128];
    srand((unsigned int) time(NULL));

    Caixa caixas[NUM_CAIXAS];
    int tempo = 0;

    // NOVO: Declaracao e Inicializacao da Pilha de Carrinhos
    PilhaCarrinhos pilha;
    int qtd_carrinhos_inicial = MIN_CARRINHOS_INICIAIS + rand() % (MAX_CARRINHOS_INICIAIS - MIN_CARRINHOS_INICIAIS + 1);
    inicializarPilha(&pilha, qtd_carrinhos_inicial);

    inicializarCaixas(caixas);

    printf("Simulacao iniciada. Pressione Q para encerrar.\n");
    // NOVO: Mostra quantos carrinhos gerou aleatoriamente
    printf("Foram disponibilizados %d carrinhos no supermercado hoje.\n\n", qtd_carrinhos_inicial); 

    while (!encerramentoSolicitado()) {
        Sleep(1000);
        tempo++;

        atualizarCaixas(caixas, tempo);

        if (tempo % INTERVALO_EXIBICAO_STATUS == 0) {
            exibirStatusCaixas(stdout, caixas, tempo);
            exibirStatusPilha(&pilha); // NOVO: Mostra o status da pilha na tela
            printf("----------------------------------------\n"); // Separador visual
        }
    }

    printf("\nEncerramento solicitado.\n");
    exibirRelatorioCaixas(stdout, caixas, tempo);

    FILE *relatorio = abrirRelatorio(caminho_relatorio,
                                     sizeof(caminho_relatorio));

    if (relatorio == NULL) {
        fprintf(stderr, "Nao foi possivel criar o arquivo de relatorio.\n");
        return EXIT_FAILURE;
    }

    exibirRelatorioCaixas(relatorio, caixas, tempo);
    fclose(relatorio);

    printf("Relatorio final salvo em: %s\n", caminho_relatorio);

    return EXIT_SUCCESS;
}