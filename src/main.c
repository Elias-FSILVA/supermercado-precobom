#include <conio.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "caixa.h"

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

    inicializarCaixas(caixas);

    printf("Simulacao iniciada. Pressione Q para encerrar.\n");

    while (!encerramentoSolicitado()) {
        Sleep(1000);
        tempo++;

        atualizarCaixas(caixas, tempo);

        if (tempo % INTERVALO_EXIBICAO_STATUS == 0) {
            exibirStatusCaixas(stdout, caixas, tempo);
            printf("\nPressione Q para encerrar.\n");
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
