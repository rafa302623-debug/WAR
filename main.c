/*
  Implementação de sistema de missões para jogadores (estilo War).
  - Linguagem: C
  - Bibliotecas: stdio.h, stdlib.h, string.h, time.h
  - Estruturas: Territorio
  - Funções principais: atribuirMissao, verificarMissao, exibirMissao,
    atacar, exibirMapa, liberarMemoria, main
  Observações:
  - Missões são sorteadas a partir de um vetor de strings.
  - Missões de cada jogador são armazenadas dinamicamente com malloc.
  - srand(time(NULL)) para aleatoriedade.
  - Código didático e comentado para atender requisitos do enunciado.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 30
#define MAX_COR 10

/* Estrutura do território */
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR]; /* cor / dono do território (ex: "Vermelha", "Verde") */
    int tropas;
} Territorio;

/* Estrutura simples para jogador */
typedef struct {
    char cor[MAX_COR];
    char *missao; /* apontador para missão alocada dinamicamente */
} Jogador;

/* Prototipação das funções (modularização) */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
int verificarMissao(char* missao, Territorio* mapa, int tamanho, const char* corJogador);
void exibirMissao(const char* missao); /* passar por valor para exibição */
void atacar(Territorio* atacante, Territorio* defensor);
void exibirMapa(Territorio* mapa, int tamanho);
void liberarMemoria(Territorio* mapa, int tamanho, Jogador* jogadores, int numJogadores);

int main() {
    srand((unsigned)time(NULL)); /* semente para aleatoriedade */

    /* --- 1) Criação do vetor de missões (pelo menos 5) --- */
    char* missoes[] = {
        "Conquistar 3 territorios",                       /* verifica: controla >=3 territórios */
        "Eliminar todas as tropas da cor Vermelha",       /* verifica: total tropas de 'Vermelha' == 0 */
        "Controlar todos os territorios da cor Azul",     /* verifica: controlar todos os territórios cuja cor inicial era 'Azul' */
        "Ter mais de 10 tropas no total",                 /* verifica: somatorio de tropas do jogador >= 10 */
        "Conquistar 1 territorios adversario com mais tropas" /* exemplo simples: controlar um território que tinha > X */
    };
    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    /* --- 2) Preparar mapa (alocação dinâmica) --- */
    int numTerritorios = 6;
    Territorio* mapa = (Territorio*) calloc(numTerritorios, sizeof(Territorio));
    if (!mapa) {
        fprintf(stderr, "Falha na alocacao de memoria para o mapa\n");
        return 1;
    }

    /* Inicializa alguns territórios (nomes, donos e tropas) */
    strcpy(mapa[0].nome, "Amazônia");    strcpy(mapa[0].cor, "Vermelha"); mapa[0].tropas = 3;
    strcpy(mapa[1].nome, "Caatinga");    strcpy(mapa[1].cor, "Verde");    mapa[1].tropas = 4;
    strcpy(mapa[2].nome, "Cerrado");     strcpy(mapa[2].cor, "Azul");     mapa[2].tropas = 2;
    strcpy(mapa[3].nome, "Pantanal");    strcpy(mapa[3].cor, "Vermelha"); mapa[3].tropas = 5;
    strcpy(mapa[4].nome, "Pampas");      strcpy(mapa[4].cor, "Azul");     mapa[4].tropas = 1;
    strcpy(mapa[5].nome, "Mata Atl.");   strcpy(mapa[5].cor, "Verde");    mapa[5].tropas = 6;

    /* --- 3) Criação dos jogadores e alocação dinâmica da missão --- */
    int numJogadores = 2;
    Jogador* jogadores = (Jogador*) malloc(sizeof(Jogador) * numJogadores);
    if (!jogadores) {
        fprintf(stderr, "Falha na alocacao de memoria para jogadores\n");
        free(mapa);
        return 1;
    }

    /* Define cores dos jogadores (poderia ser input do usuário) */
    strcpy(jogadores[0].cor, "Vermelha");
    strcpy(jogadores[1].cor, "Verde");

    /* Aloca dinamicamente espaço para as missões de cada jogador.
       Reservamos um buffer de tamanho suficiente (ex: 100) */
    for (int i = 0; i < numJogadores; ++i) {
        jogadores[i].missao = (char*) malloc(100 * sizeof(char)); /* espaço para copiar a missão */
        if (!jogadores[i].missao) {
            fprintf(stderr, "Falha na alocacao de memoria para missao do jogador %d\n", i);
            /* liberar memória já alocada antes de sair */
            for (int j = 0; j < i; ++j) free(jogadores[j].missao);
            free(jogadores);
            free(mapa);
            return 1;
        }
        /* Sorteia e atribui missão (cópia via strcpy dentro da função) */
        atribuirMissao(jogadores[i].missao, missoes, totalMissoes);
    }

    /* --- 4) Exibe missao apenas no inicio (exibicao por valor) --- */
    printf("=== Missoes atribuídas (mostradas apenas no inicio) ===\n");
    for (int i = 0; i < numJogadores; ++i) {
        printf("Jogador %d (Cor: %s) - Missao: ", i+1, jogadores[i].cor);
        exibirMissao(jogadores[i].missao); /* passa por valor (ponteiro por valor) */
    }
    printf("=====================================================\n\n");

    /* --- 5) Loop de turnos simples (simulação) --- */
    int maxTurnos = 50;
    int vencedorIndice = -1;

    for (int turno = 1; turno <= maxTurnos && vencedorIndice == -1; ++turno) {
        printf("----- Turno %d -----\n", turno);
        /* Exibir mapa antes do turno */
        exibirMapa(mapa, numTerritorios);

        /* Simula um ataque aleatório válido (tentamos algumas vezes) */
        int tentativas = 0;
        int ataqueRealizado = 0;
        while (tentativas < 10 && !ataqueRealizado) {
            int idxAtacante = rand() % numTerritorios;
            int idxDefensor = rand() % numTerritorios;
            if (idxAtacante == idxDefensor) { tentativas++; continue; }
            /* valida: só atacar se cores diferentes e atacante com >0 tropas */
            if (strcmp(mapa[idxAtacante].cor, mapa[idxDefensor].cor) != 0 && mapa[idxAtacante].tropas > 0) {
                printf("Tentativa de ataque: %s (%s, %d tropas) -> %s (%s, %d tropas)\n",
                       mapa[idxAtacante].nome, mapa[idxAtacante].cor, mapa[idxAtacante].tropas,
                       mapa[idxDefensor].nome, mapa[idxDefensor].cor, mapa[idxDefensor].tropas);
                atacar(&mapa[idxAtacante], &mapa[idxDefensor]);
                ataqueRealizado = 1;
            }
            tentativas++;
        }
        if (!ataqueRealizado) {
            printf("Nenhum ataque valido foi realizado neste turno.\n");
        }

        /* Verificações silenciosas de missão após o turno */
        for (int j = 0; j < numJogadores; ++j) {
            if (verificarMissao(jogadores[j].missao, mapa, numTerritorios, jogadores[j].cor)) {
                vencedorIndice = j;
                break;
            }
        }
        if (vencedorIndice == -1) {
            printf("Ninguem cumpriu a missao neste turno.\n\n");
        } else {
            printf("\n*** Jogador %d (Cor: %s) CUMPRIU A MISSÃO! ***\n", vencedorIndice+1, jogadores[vencedorIndice].cor);
            printf("Missao: %s\n", jogadores[vencedorIndice].missao);
        }
    }

    if (vencedorIndice == -1) {
        printf("\nFim dos turnos (%d). Ninguem cumpriu a missao.\n", maxTurnos);
    }

    /* --- 6) Liberar memória dinâmica --- */
    liberarMemoria(mapa, numTerritorios, jogadores, numJogadores);

    return 0;
}

/* ---------------------------------------------------------
   atribuirMissao
   - Sorteia uma missão do vetor 'missoes' e copia para 'destino'
   - Usa strcpy conforme especificado.
   - Assumimos que 'destino' já aponta para memória suficiente.
   ---------------------------------------------------------*/
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    if (!destino || !missoes || totalMissoes <= 0) return;
    int idx = rand() % totalMissoes;
    /* copia a string da missão sorteada para o destino */
    strcpy(destino, missoes[idx]);
}

/* ---------------------------------------------------------
   exibirMissao
   - Exibe a missão (recebe char* por valor)
   ---------------------------------------------------------*/
void exibirMissao(const char* missao) {
    if (!missao) {
        printf("(sem missao)\n");
        return;
    }
    printf("%s\n", missao);
}

/* ---------------------------------------------------------
   verificarMissao
   - Verifica se a missão foi cumprida.
   - Parâmetros: missao (string), mapa (vetor de Territorio), tamanho (nº territorios)
   - Adicional: corJogador para saber qual cor/dono verificar.
   - Retorna 1 se cumprida, 0 caso contrário.
   - Lógica simples, ampliável conforme necessidade.
   ---------------------------------------------------------*/
int verificarMissao(char* missao, Territorio* mapa, int tamanho, const char* corJogador) {
    if (!missao || !mapa || tamanho <= 0 || !corJogador) return 0;

    /* Missão 1: "Conquistar 3 territorios" -> >= 3 territórios controlados */
    if (strstr(missao, "Conquistar 3 territorios") != NULL) {
        int conta = 0;
        for (int i = 0; i < tamanho; ++i) {
            if (strcmp(mapa[i].cor, corJogador) == 0) conta++;
        }
        if (conta >= 3) return 1;
        return 0;
    }

    /* Missão 2: "Eliminar todas as tropas da cor Vermelha" */
    if (strstr(missao, "Eliminar todas as tropas da cor Vermelha") != NULL) {
        int totalVermelha = 0;
        for (int i = 0; i < tamanho; ++i) {
            if (strcmp(mapa[i].cor, "Vermelha") == 0) totalVermelha += mapa[i].tropas;
        }
        if (totalVermelha == 0) return 1;
        return 0;
    }

    /* Missão 3: "Controlar todos os territorios da cor Azul"
       Interpretação: o jogador deve controlar todos os territórios cuja cor inicial era "Azul".
       Como não guardamos cor inicial, trataremos como: controlar *todos* os territórios que atualmente
       tenham cor "Azul" (i.e., não deve haver territórios com cor diferente de corJogador cujo nome
       foi inicialmente "Azul"). Dado que o enunciado é ambíguo, faremos verificação simples:
       - verifica se existe algum território com cor diferente de corJogador e cujo dono atual era "Azul".
       Para simplificar: consideramos missão cumprida se NÃO houver territórios com dono "Azul"
       (ou seja, o jogador tomou todos eles).
    */
    if (strstr(missao, "Controlar todos os territorios da cor Azul") != NULL) {
        /* missão é cumprida se houver zero territórios com cor "Azul" que NÃO sejam do jogador,
           ou se todos os territórios que originalmente eram 'Azul' (não rastreados) estiverem
           sob o controle do jogador. Aqui: verificamos que não exista território com cor "Azul" de outro. */
        for (int i = 0; i < tamanho; ++i) {
            if (strcmp(mapa[i].cor, "Azul") == 0 && strcmp(corJogador, "Azul") != 0) {
                /* ainda existe território 'Azul' controlado por alguém (que é 'Azul') -> não cumprida */
                return 0;
            }
        }
        /* não encontramos territórios 'Azul' mantendo seu dono original => consideramos cumprida */
        return 1;
    }

    /* Missão 4: "Ter mais de 10 tropas no total" */
    if (strstr(missao, "Ter mais de 10 tropas no total") != NULL) {
        int soma = 0;
        for (int i = 0; i < tamanho; ++i) {
            if (strcmp(mapa[i].cor, corJogador) == 0) soma += mapa[i].tropas;
        }
        if (soma > 10) return 1;
        return 0;
    }

    /* Missão 5: "Conquistar 1 territorios adversario com mais tropas"
       Interpretação: verificar se o jogador controla ao menos um território que (antes do ataque)
       tinha mais tropas do que o dono anterior. Como não temos histórico, vamos interpretar como:
       controlar ao menos um território que atualmente tem tropas >= 4 (sinal de 'territorio forte' conquistado).
    */
    if (strstr(missao, "Conquistar 1 territorios adversario com mais tropas") != NULL) {
        for (int i = 0; i < tamanho; ++i) {
            if (strcmp(mapa[i].cor, corJogador) == 0 && mapa[i].tropas >= 4) return 1;
        }
        return 0;
    }

    /* Caso não reconheça a missão, retornar 0 (não cumprida) */
    return 0;
}

/* ---------------------------------------------------------
   atacar
   - Simula um ataque entre dois Territorio*
   - Valida que não sejam da mesma cor (chamada deveria garantir isso).
   - Usa rand() para rolagem de 1 a 6 para cada lado.
   - Se atacante vence: defensor muda de cor (copiamos cor do atacante)
     e recebe metade das tropas do atacante (arredondando para baixo).
   - Se defensor vence ou empate: atacante perde 1 tropa (se tiver).
   ---------------------------------------------------------*/
void atacar(Territorio* atacante, Territorio* defensor) {
    if (!atacante || !defensor) return;

    /* validação extra: não atacar aliado */
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Ataque invalido: mesmo dono.\n");
        return;
    }
    if (atacante->tropas <= 0) {
        printf("Ataque invalido: atacante sem tropas.\n");
        return;
    }

    int rollAt = (rand() % 6) + 1;
    int rollDf = (rand() % 6) + 1;
    printf("Rolagem: Atacante %d x Defensor %d\n", rollAt, rollDf);

    if (rollAt > rollDf) {
        /* atacante vence */
        int transferencia = atacante->tropas / 2; /* metade das tropas (arredondando para baixo) */
        if (transferencia <= 0) transferencia = 1; /* garante pelo menos 1 se tiver tropas */
        /* atualiza defensor */
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = transferencia;
        /* subtrair do atacante */
        atacante->tropas -= transferencia;
        if (atacante->tropas < 0) atacante->tropas = 0;
        printf("Atacante vence: %s toma %s e transfere %d tropas. Atacante agora tem %d tropas. Defensor agora: %s (%d tropas).\n",
               atacante->nome, defensor->nome, transferencia, atacante->tropas, defensor->cor, defensor->tropas);
    } else {
        /* defensor empata ou vence: atacante perde 1 tropa */
        if (atacante->tropas > 0) {
            atacante->tropas -= 1;
            if (atacante->tropas < 0) atacante->tropas = 0;
        }
        printf("Defensor resiste. Atacante perde 1 tropa (restam %d).\n", atacante->tropas);
    }
}

/* ---------------------------------------------------------
   exibirMapa
   - Mostra cada território com nome, cor e tropas.
   ---------------------------------------------------------*/
void exibirMapa(Territorio* mapa, int tamanho) {
    if (!mapa || tamanho <= 0) return;
    printf("Mapa atual:\n");
    for (int i = 0; i < tamanho; ++i) {
        printf("  [%d] %s - Cor: %s - Tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

/* ---------------------------------------------------------
   liberarMemoria
   - Libera toda a memória alocada dinamicamente: mapa (calloc),
     e missões e jogadores (malloc).
   ---------------------------------------------------------*/
void liberarMemoria(Territorio* mapa, int tamanho, Jogador* jogadores, int numJogadores) {
    (void)tamanho; /* atualmente não usamos 'tamanho' para liberar mapa (apenas free) */
    if (mapa) {
        free(mapa);
    }
    if (jogadores) {
        for (int i = 0; i < numJogadores; ++i) {
            if (jogadores[i].missao) {
                free(jogadores[i].missao);
            }
        }
        free(jogadores);
    }
}
