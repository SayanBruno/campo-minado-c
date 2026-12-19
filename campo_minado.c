// Discentes:
// Ferdinando Felix da Silva Segundo
// Sayan Bruno da Silva Soares

#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#define GREEN  "\x1b[1;32m"
#define RED    "\x1b[1;31m"
#define PURPLE "\x1b[1;35m"
#define WHITE  "\x1b[1;37m"
#define RESET  "\x1b[0m"

typedef struct {
    int bombas;        // 0 caso não exista bomba ou 1 caso exista
    int foiAberto;     // 0 caso esteja fechada ou 1 caso tenha sido aberta
    int adjacentes;    // Quantidade de bombas ao redor (0 a 8)
    int bandeiras;     // 0 sem bandeira ou 1 com bandeira
    int foiVerificado; // Controle para expansão de células com 0 adjacentes
} Celula;

typedef struct {
    int modoFacil[5];
    int modoMedio[5];
    int modoDificil[5];
} Time;

void configurarTerminal(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int lerInteiro(void) {
    int valor;
    int status = scanf("%d", &valor);
    limparBuffer();
    if (status != 1) {
        return -1;
    }
    return valor;
}

void lerRanking(Time *tempos) {
    FILE *arquivo;
    memset(tempos, 0, sizeof(Time));

    arquivo = fopen("tempos.bin", "rb");
    if (arquivo == NULL) {
        return;
    }

    if (fread(tempos, sizeof(Time), 1, arquivo) != 1) {
        memset(tempos, 0, sizeof(Time));
    }
    fclose(arquivo);
}

void salvarRanking(const Time *tempos) {
    FILE *arquivo = fopen("tempos.bin", "wb");
    if (arquivo == NULL) {
        printf(RED "Erro: não foi possível salvar o ranking.\n" RESET);
        return;
    }
    fwrite(tempos, sizeof(Time), 1, arquivo);
    fclose(arquivo);
}

void atualizarRanking(Time *tempos, int segundosDecorridos, int dificuldade) {
    int i, j;
    int *ranking = NULL;

    lerRanking(tempos);

    if (segundosDecorridos < 1) {
        segundosDecorridos = 1;
    }

    if (dificuldade == 1) {
        ranking = tempos->modoFacil;
    } else if (dificuldade == 2) {
        ranking = tempos->modoMedio;
    } else if (dificuldade == 3) {
        ranking = tempos->modoDificil;
    } else {
        return;
    }

    for (i = 0; i < 5; i++) {
        if (segundosDecorridos < ranking[i] || ranking[i] == 0) {
            break;
        }
    }

    if (i < 5) {
        for (j = 4; j > i; j--) {
            ranking[j] = ranking[j - 1];
        }
        ranking[i] = segundosDecorridos;
        salvarRanking(tempos);
    }
}

void imprimirTempoFormatado(int segundosTotais) {
    if (segundosTotais <= 0) {
        printf("Sem registro");
        return;
    }
    int minutos = segundosTotais / 60;
    int segundos = segundosTotais % 60;
    printf("%d min e %d s", minutos, segundos);
}

void mostrarMelhoresTempos(void) {
    Time tempos = {0};
    int i;

    lerRanking(&tempos);

    printf(WHITE "=== Ranking Modo Fácil ===\n");
    for (i = 0; i < 5; i++) {
        printf("%d - ", i + 1);
        imprimirTempoFormatado(tempos.modoFacil[i]);
        printf("\n");
    }

    printf("\n=== Ranking Modo Médio ===\n");
    for (i = 0; i < 5; i++) {
        printf("%d - ", i + 1);
        imprimirTempoFormatado(tempos.modoMedio[i]);
        printf("\n");
    }

    printf("\n=== Ranking Modo Difícil ===\n");
    for (i = 0; i < 5; i++) {
        printf("%d - ", i + 1);
        imprimirTempoFormatado(tempos.modoDificil[i]);
        printf("\n");
    }

    printf("================================\n");
    printf("Aperte ENTER para continuar" RESET);
    limparBuffer();
}

void iniciarTabuleiro(Celula **z, int x, int y) {
    int i, j;
    for (i = 0; i < x; i++) {
        for (j = 0; j < y; j++) {
            z[i][j].bombas = 0;
            z[i][j].foiAberto = 0;
            z[i][j].adjacentes = 0;
            z[i][j].bandeiras = 0;
            z[i][j].foiVerificado = 0;
        }
    }
}

int jogoAcabou(Celula **z, int x, int y) {
    int i, j;
    for (i = 0; i < x; i++) {
        for (j = 0; j < y; j++) {
            if (z[i][j].bombas == 0 &&
                (z[i][j].foiAberto == 0 || z[i][j].bandeiras == 1)) {
                return 0;
            }
        }
    }
    return 1;
}

int acheiBomba(Celula **z, int l, int c) {
    if (z[l][c].bombas == 1 && z[l][c].bandeiras == 0 && z[l][c].foiAberto == 1) {
        return 1;
    }
    return 0;
}

void plantarBombas(Celula **z, int x, int y, int n) {
    int i, l, c;
    if (x <= 0 || y <= 0 || n >= x * y) {
        return;
    }

    for (i = 0; i < n; i++) {
        l = rand() % x;
        c = rand() % y;
        if (z[l][c].bombas == 0) {
            z[l][c].bombas = 1;
        } else {
            i--;
        }
    }
}

int verificarCelula(int x, int y, int l, int c) {
    if ((x >= 0 && x < l) && (y >= 0 && y < c)) {
        return 1;
    }
    return 0;
}

int verificarJogada(Celula **z, int l, int c, int b) {
    if (z[l][c].foiAberto == 1 && z[l][c].bandeiras == 1 && b == 1) {
        // Retira a bandeira e fecha a célula novamente
        z[l][c].foiAberto = 0;
        z[l][c].bandeiras = 0;
        return 1;
    } else if (z[l][c].foiAberto == 0 && z[l][c].bandeiras == 0 && b == 1) {
        // Coloca bandeira
        z[l][c].foiAberto = 1;
        z[l][c].bandeiras = 1;
        return 1;
    } else if (z[l][c].foiAberto == 0 && z[l][c].bandeiras == 0 && b == 0) {
        // Abre a célula
        z[l][c].foiAberto = 1;
        return 1;
    }
    return 0;
}

int contarBombas(Celula **z, int x, int y, int l, int c) {
    int cont = 0;
    int di, dj;

    if (z[x][y].bombas == 0) {
        for (di = -1; di <= 1; di++) {
            for (dj = -1; dj <= 1; dj++) {
                if (di == 0 && dj == 0) {
                    continue;
                }
                if (verificarCelula(x + di, y + dj, l, c) &&
                    z[x + di][y + dj].bombas == 1) {
                    cont++;
                }
            }
        }
    } else {
        cont = -1;
    }

    return cont;
}

void imprimirTabuleiro(Celula **z, int x, int y) {
    int i, j;

    printf("   ");
    for (i = 0; i < y; i++) {
        printf(WHITE "|%2d|" RESET, i);
    }
    printf("\n   ");
    for (i = 0; i < y; i++) {
        printf(WHITE "----" RESET);
    }
    printf("\n");

    for (i = 0; i < x; i++) {
        printf(WHITE "%2d " RESET, i);
        for (j = 0; j < y; j++) {
            if (z[i][j].foiAberto == 0) {
                printf(WHITE "|  |" RESET);
            } else if (z[i][j].bandeiras == 1) {
                printf(GREEN "||>|" RESET);
            } else if (z[i][j].bombas == 0) {
                printf(PURPLE "|%2d|" RESET, z[i][j].adjacentes);
            } else {
                printf(RED "|BB|" RESET);
            }
        }
        printf("\n");
    }
}

void verificarAdjacentes(Celula **z, int l, int c) {
    int i, j, di, dj;

    for (i = 0; i < l; i++) {
        for (j = 0; j < c; j++) {
            if (z[i][j].foiAberto == 1 && z[i][j].adjacentes == 0 &&
                z[i][j].bandeiras == 0 && z[i][j].foiVerificado == 0) {
                z[i][j].foiVerificado = 1;
                for (di = -1; di <= 1; di++) {
                    for (dj = -1; dj <= 1; dj++) {
                        if (di == 0 && dj == 0) {
                            continue;
                        }
                        if (verificarCelula(i + di, j + dj, l, c) &&
                            z[i + di][j + dj].bandeiras == 0) {
                            z[i + di][j + dj].foiAberto = 1;
                        }
                    }
                }
                i = -1; // Reinicia a varredura para abrir em cascata
                break;
            }
        }
    }
}

void imprimirLetreiro(void) {
    printf(WHITE "==============================================================\n\n");
    printf("   ###  ##  #   # ###   ##    #   # ### #   #  ##  ###   ## \n");
    printf("  #    #  # ## ## #  # #  #   ## ##  #  ##  # #  # #  # #  #\n");
    printf("  #    #### # # # ###  #  #   # # #  #  # # # #### #  # #  #\n");
    printf("  #    #  # #   # #    #  #   #   #  #  #  ## #  # #  # #  #\n");
    printf("   ### #  # #   # #     ##    #   # ### #   # #  # ###   ## \n\n");
    printf("==============================================================\n" RESET);
    printf("    1 - JOGAR   2 - COMO JOGAR   3 - RANK   4 - SAIR\n");
}

void mostrarRegras(void) {
    printf(WHITE "                           Objetivo: Abrir todas as células que não têm bomba\n\n");
    printf("Revelar células: escolha uma linha e uma coluna válidas, depois decida se quer colocar uma bandeira ou abrir.\n");
    printf("Células abertas não podem ser fechadas, mas bandeiras podem ser retiradas. Se abrir uma bomba, fim de jogo!\n");
    printf("O número nas células indica quantas bombas existem nas 8 casas adjacentes, variando de 0 a 8.\n\n");
    printf("                                        Aperte ENTER para continuar" RESET);
    limparBuffer();
}

int main(void) {
    int dificuldade, jogar;
    int linha = 0, coluna = 0, bomba = 0;
    int i, j;
    int jogadaLinha, jogadaColuna, jogadaBandeira;
    bool timerIniciado;
    time_t inicioTempo;
    Time tempos = {0};

    configurarTerminal();
#ifdef _WIN32
    setlocale(LC_ALL, ".UTF8");
#else
    setlocale(LC_ALL, "");
#endif
    srand((unsigned int)time(NULL));
    limparTela();

    do {
        do {
            imprimirLetreiro();
            jogar = lerInteiro();

            if (jogar == 2) {
                limparTela();
                mostrarRegras();
                jogar = -1;
            } else if (jogar == 3) {
                limparTela();
                mostrarMelhoresTempos();
                jogar = -1;
            } else if (jogar == 4) {
                limparTela();
                printf("Obrigado por jogar!\n");
                return 0;
            }

            limparTela();
        } while (jogar != 1);

        do {
            limparTela();
            printf("Escolha a dificuldade:\n");
            printf("1 - Fácil (10 BOMBAS)\n");
            printf("2 - Médio (40 BOMBAS)\n");
            printf("3 - Difícil (99 BOMBAS)\n");
            printf("4 - Voltar\n");
            printf("Digite um inteiro (1, 2, 3 ou 4): ");
            dificuldade = lerInteiro();
        } while (dificuldade < 1 || dificuldade > 4);

        if (dificuldade == 4) {
            limparTela();
            continue;
        }

        switch (dificuldade) {
            case 1:
                linha = 8;
                coluna = 10;
                bomba = 10;
                break;
            case 2:
                linha = 14;
                coluna = 18;
                bomba = 40;
                break;
            case 3:
                linha = 20;
                coluna = 24;
                bomba = 99;
                break;
        }

        limparTela();

        Celula **tabuleiro = (Celula **)malloc((size_t)linha * sizeof(Celula *));
        if (tabuleiro == NULL) {
            printf(RED "Erro ao alocar memória para o tabuleiro.\n" RESET);
            return 1;
        }
        for (i = 0; i < linha; i++) {
            tabuleiro[i] = (Celula *)malloc((size_t)coluna * sizeof(Celula));
            if (tabuleiro[i] == NULL) {
                for (j = 0; j < i; j++) {
                    free(tabuleiro[j]);
                }
                free(tabuleiro);
                printf(RED "Erro ao alocar memória para o tabuleiro.\n" RESET);
                return 1;
            }
        }

        iniciarTabuleiro(tabuleiro, linha, coluna);
        plantarBombas(tabuleiro, linha, coluna, bomba);
        for (i = 0; i < linha; i++) {
            for (j = 0; j < coluna; j++) {
                tabuleiro[i][j].adjacentes = contarBombas(tabuleiro, i, j, linha, coluna);
            }
        }

        timerIniciado = false;
        inicioTempo = 0;

        while (jogar == 1) {
            imprimirTabuleiro(tabuleiro, linha, coluna);

            printf(WHITE "\nDigite um inteiro válido para a linha (0 a %d): ", linha - 1);
            jogadaLinha = lerInteiro();

            printf("Digite um inteiro válido para a coluna (0 a %d): ", coluna - 1);
            jogadaColuna = lerInteiro();

            printf("Digite 0 para abrir ou 1 para colocar/retirar bandeira: " RESET);
            jogadaBandeira = lerInteiro();

            limparTela();

            if (verificarCelula(jogadaLinha, jogadaColuna, linha, coluna) == 1 &&
                verificarJogada(tabuleiro, jogadaLinha, jogadaColuna, jogadaBandeira) == 1) {

                if (!timerIniciado && jogadaBandeira == 0) {
                    inicioTempo = time(NULL);
                    timerIniciado = true;
                }

                verificarAdjacentes(tabuleiro, linha, coluna);

                if (acheiBomba(tabuleiro, jogadaLinha, jogadaColuna) == 1) {
                    printf(RED "Você perdeu, que pena! Aperte ENTER para continuar.\n\n" RESET);
                    break;
                }

                if (jogoAcabou(tabuleiro, linha, coluna) == 1) {
                    time_t fim = time(NULL);
                    int segundosDecorridos = 0;
                    if (timerIniciado) {
                        segundosDecorridos = (int)difftime(fim, inicioTempo);
                    }
                    printf(GREEN "VOCÊ GANHOUUUUUUU! Aperte ENTER para continuar.\n\n");
                    printf("Tempo: ");
                    imprimirTempoFormatado(segundosDecorridos);
                    printf("\n\n" RESET);
                    atualizarRanking(&tempos, segundosDecorridos, dificuldade);
                    break;
                }
            } else {
                printf(RED "Jogada inválida!\n\n" RESET);
            }
        }

        imprimirTabuleiro(tabuleiro, linha, coluna);
        limparBuffer();
        limparTela();

        for (i = 0; i < linha; i++) {
            free(tabuleiro[i]);
        }
        free(tabuleiro);
    } while (1);
}