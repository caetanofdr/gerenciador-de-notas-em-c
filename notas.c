#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "tela.h"

#define TAMANHO_TEXTO_NOTA 201
#define TAMANHO_TEXTO_ETIQUETA 4
#define NOME_ARQUIVO_PADRAO_NOTAS "arquivoNotas.txt"
#define NOME_ARQUIVO_PADRAO_NOTAS_COM_PROBLEMA "arquivoNotasComProblema.txt"
#define ESTADO_PRINCIPAL 0
#define ESTADO_EDICAO_TEXTO 1
#define ESTADO_EDICAO_ETIQUETA 2
#define ESTADO_EDICAO_COR 3
#define ESTADO_EDICAO_BUSCA_TEXTO 4
#define ESTADO_EDICAO_BUSCA_ETIQUETA 5
#define ESTADO_SAIR -1
#define DESLOCAMENTO_NOTAS 6
#define COMPONENTE_VERMELHO 0
#define COMPONENTE_VERDE 1
#define COMPONENTE_AZUL 2
#define BRANCO 255, 255, 255
#define PRETO 0, 0, 0
#define AMARELO 255, 255, 0
#define VERMELHO 255, 0, 0
#define VERDE 0, 255, 0
#define AZUL 0, 0, 255

// Estruturas

typedef struct cor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Cor;

typedef struct ponto {
    int x;
    int y;
} Ponto;

typedef struct retangulo {
    Ponto ponto;
    int largura;
    int altura;
} Retangulo;

typedef struct nota {
    char textoNota[TAMANHO_TEXTO_NOTA];
    char etiqueta[TAMANHO_TEXTO_ETIQUETA];
    Cor cor;
    Retangulo retangulo;
} Nota;

typedef struct programa {
    Nota *notas;
    Nota ultimaNotaApagada;
    bool existeNotaApagada;
    bool ultimaTeclaFoiDigito;
    char textoEdicao[TAMANHO_TEXTO_NOTA];
    char etiquetaEdicao[TAMANHO_TEXTO_ETIQUETA];
    char textoBusca[TAMANHO_TEXTO_NOTA];
    char etiquetaBusca[TAMANHO_TEXTO_ETIQUETA];
    int cursorTextoEdicao;
    int cursorEtiquetaEdicao;
    Cor corEdicao;
    int cursorCor;
    int cursorTextoBusca;
    int cursorEtiquetaBusca;
    int notaCorrente;
    int estado;
    int quantidadeNotasCriadas;
    int tamanhoVetorNotas;
    int cursorTelaX;
    int cursorTelaY;
} Programa;

// Protótipos

// Validações

bool caractereValidoEtiqueta(char c);
bool caractereValidoTexto(char c);

// Inicialização, alocação e realocação

int alocarMemoriaNotas(Programa *programa, int tamanhoInicial);
int aumentarMemoriaNotas(Programa *programa, int quantidadeAdicionar);
int diminuirMemoriaNotas(Programa *programa);
void inicializarPrograma(Programa *programa);

// Funções dos arquivos

int gravarArquivo(Programa *programa, const char nomeArquivo[]);
void registrarLinhaComProblema(FILE *arquivoProblemas, const char linha[]);
int lerArquivo(Programa *programa, const char nomeArquivo[], const char nomeArquivoProblemas[]);

// Funções do modo principal

bool notaCorrenteValida(Programa *programa);
bool cursorEstaSobreNota(Programa *programa, Nota *nota);
void atualizarNotaCorrentePeloCursor(Programa *programa);
void moverCursorTelaEsquerda(Programa *programa);
void moverCursorTelaDireita(Programa *programa);
void moverCursorTelaCima(Programa *programa);
void moverCursorTelaBaixo(Programa *programa);
void posicionarCursorNaNotaCorrente(Programa *programa);
void desenhaCursorTela(Programa *programa);
void preencherLinha(int linha, int r, int g, int b);
void desenharCabecalhoPrincipal(Programa *programa);
void desenharAjudaPrincipal();
void desenharFiltrosPrincipal(Programa *programa);
void posicionarNotaNoCursor(Programa *programa, Nota *nota);
void moverRetanguloNotaCima(Programa *programa);
void moverRetanguloNotaBaixo(Programa *programa);
void moverRetanguloNotaEsquerda(Programa *programa);
void moverRetanguloNotaDireita(Programa *programa);
void aumentarRetanguloNotaEsquerda(Programa *programa);
void aumentarRetanguloNotaDireita(Programa *programa);
void aumentarRetanguloNotaCima(Programa *programa);
void aumentarRetanguloNotaBaixo(Programa *programa);
void diminuirRetanguloNotaEsquerda(Programa *programa);
void diminuirRetanguloNotaDireita(Programa *programa);
void diminuirRetanguloNotaCima(Programa *programa);
void diminuirRetanguloNotaBaixo(Programa *programa);
int moverFinalVetor(Programa *programa);
int moverInicioVetor(Programa *programa);
int apagarNota(Programa *programa);
int recuperarNotaApagada(Programa *programa);
int criarNotaPadrao(Programa *programa);
void aplicarCorTextoContraste(Cor cor);
void desenhaNota(Nota *nota, int deslocamentoY);
void desenhaIndicadorNotaCorrente(Programa *programa);
void desenharModoPrincipal(Programa *programa);
void modoPrincipal(Programa *programa);

// Funções do modo de edição do texto da nota

void prepararEdicaoTexto(Programa *programa);
void moverCursorTextoEsquerda(Programa *programa);
void moverCursorTextoDireita(Programa *programa);
void inserirCaractereTexto(Programa *programa, char caractere);
void apagaCaractereAnteriorTexto(Programa *programa);
void apagaCaractereAtualTexto(Programa *programa);
void desenharModoEdicaoTexto(Programa *programa);
void modoEdicaoTexto(Programa *programa);

// Funções do modo de edição da etiqueta

void prepararEdicaoEtiqueta(Programa *programa);
void moverCursorEtiquetaEsquerda(Programa *programa);
void moverCursorEtiquetaDireita(Programa *programa);
void inserirCaractereEtiqueta(Programa *programa, char caractere);
void apagaCaractereAnteriorEtiqueta(Programa *programa);
void apagaCaractereAtualEtiqueta(Programa *programa);
void aplicarEtiquetaNotasVisiveis(Programa *programa);
void desenharModoEdicaoEtiqueta(Programa *programa);
void modoEdicaoEtiqueta(Programa *programa);

// Funções do modo de edição da cor

void prepararEdicaoCor(Programa *programa);
void moverCursorCorEsquerda(Programa *programa);
void moverCursorCorDireita(Programa *programa);
void aumenta1Componente(Programa *programa);
void diminui1Componente(Programa *programa);
void aumenta10Componente(Programa *programa);
void diminui10Componente(Programa *programa);
int obterComponenteCorSelecionado(Programa *programa);
void definirComponenteCorSelecionado(Programa *programa, int valor);
void processarDigitoCor(Programa *programa, int tecla);
void processarBackSpace(Programa *programa);
void aplicarCorNotasVisiveis(Programa *programa);
void desenharModoEdicaoCor(Programa *programa);
void modoEdicaoCor(Programa *programa);

// Funções do modo de busca por texto

void moverCursorTextoBuscaEsquerda(Programa *programa);
void moverCursorTextoBuscaDireita(Programa *programa);
void inserirCaractereTextoBusca(Programa *programa, char caractere);
void apagaCaractereAnteriorTextoBusca(Programa *programa);
void apagaCaractereAtualTextoBusca(Programa *programa);
void desenharModoEdicaoBuscaTexto(Programa *programa);
void modoEdicaoBuscaTexto(Programa *programa);

// Funções do modo de busca por etiqueta

void moverCursorEtiquetaBuscaEsquerda(Programa *programa);
void moverCursorEtiquetaBuscaDireita(Programa *programa);
void inserirCaractereEtiquetaBusca(Programa *programa, char caractere);
void apagaCaractereAnteriorEtiquetaBusca(Programa *programa);
void apagaCaractereAtualEtiquetaBusca(Programa *programa);
void desenharModoEdicaoBuscaEtiqueta(Programa *programa);
void modoEdicaoBuscaEtiqueta(Programa *programa);

// Função geral de busca

bool notaCombinaBuscas(Programa *programa, Nota *nota);
int procurarUltimaNotaVisivel(Programa *programa);
int contarNotasVisiveis(Programa *programa);

// Validações

bool caractereValidoEtiqueta(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

bool caractereValidoTexto(char c) {
    return c >= 32 && c <= 126 && c != '"';
}

// Inicialização, alocação e realocação

int alocarMemoriaNotas(Programa *programa, int tamanhoInicial) {
    programa->notas = malloc(tamanhoInicial * sizeof(Nota));

    if (programa->notas == NULL) {
        return -1;
    }

    programa->tamanhoVetorNotas = tamanhoInicial;
    programa->quantidadeNotasCriadas = 0;

    return 0;
}

int aumentarMemoriaNotas(Programa *programa, int quantidadeAdicionar) {
    int novoTamanho = programa->tamanhoVetorNotas + quantidadeAdicionar;

    Nota *novoVetor = realloc(programa->notas, novoTamanho * sizeof(Nota));

    if (novoVetor == NULL) {
        return -1;
    }

    programa->notas = novoVetor;
    programa->tamanhoVetorNotas = novoTamanho;

    return 0;
}

int diminuirMemoriaNotas(Programa *programa) {
    int espacoSobrando = programa->tamanhoVetorNotas - programa->quantidadeNotasCriadas;

    if (espacoSobrando <= 20) {
        return -2;
    }

    int novoTamanho = programa->quantidadeNotasCriadas + 10;

    if (novoTamanho < 10) {
        novoTamanho = 10;
    }

    Nota *novoVetor = realloc(programa->notas, novoTamanho * sizeof(Nota));

    if (novoVetor == NULL) {
        return -1;
    }

    programa->notas = novoVetor;
    programa->tamanhoVetorNotas = novoTamanho;

    return 0;
}

void inicializarPrograma(Programa *programa) {
    programa->notas = NULL;
    programa->ultimaNotaApagada = (Nota){0};
    programa->existeNotaApagada = false;
    programa->ultimaTeclaFoiDigito = false;
    programa->notaCorrente = 0;
    programa->estado = ESTADO_PRINCIPAL;
    programa->quantidadeNotasCriadas = 0;
    programa->tamanhoVetorNotas = 0;
    programa->textoEdicao[0] = '\0';
    programa->etiquetaEdicao[0] = '\0';
    programa->corEdicao.r = 0;
    programa->corEdicao.g = 0;
    programa->corEdicao.b = 0;
    programa->textoBusca[0] = '\0';
    programa->etiquetaBusca[0] = '\0';
    programa->cursorTextoEdicao = 0;
    programa->cursorEtiquetaEdicao = 0;
    programa->cursorCor = 0;
    programa->cursorTextoBusca = 0;
    programa->cursorEtiquetaBusca = 0;
    programa->cursorTelaX = 2;
    programa->cursorTelaY = DESLOCAMENTO_NOTAS + 1;
}

// Funções dos arquivos

int gravarArquivo(Programa *programa, const char nomeArquivo[]) {
    FILE *arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL) {
        return -1;
    }

    for (int i = 0; i < programa->quantidadeNotasCriadas; i++) {
        fprintf(arquivo, 
            "%s   %d   %d   %d   %d   %d   %d   %d   \"%s\"\n",
            programa->notas[i].etiqueta,
            programa->notas[i].cor.r, 
            programa->notas[i].cor.g, 
            programa->notas[i].cor.b, 
            programa->notas[i].retangulo.ponto.x, 
            programa->notas[i].retangulo.ponto.y, 
            programa->notas[i].retangulo.largura, 
            programa->notas[i].retangulo.altura, 
            programa->notas[i].textoNota
        );
    }
    
    fclose(arquivo);

    return 0;
}

void registrarLinhaComProblema(FILE *arquivoProblemas, const char linha[]) {
    fprintf(arquivoProblemas, "%s", linha);

    int tamanho = strlen(linha);

    if (tamanho > 0 && linha[tamanho - 1] != '\n') {
        fprintf(arquivoProblemas, "\n");
    }
}

int lerArquivo(Programa *programa, const char nomeArquivo[], const char nomeArquivoProblemas[]) {
    FILE *arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        return -1;
    }

    FILE *arquivoProblemas = fopen(nomeArquivoProblemas, "a");

    if (arquivoProblemas == NULL) {
        fclose(arquivo);
        return -1;
    }

    programa->quantidadeNotasCriadas = 0;

    char linha[4096];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        Nota nota = {0};
        int r;
        int g;
        int b;
        char etiquetaTemporaria[100];

        int camposLidos = sscanf(linha,
            "%99s %d %d %d %d %d %d %d",
            etiquetaTemporaria,
            &r,
            &g,
            &b,
            &nota.retangulo.ponto.x,
            &nota.retangulo.ponto.y,
            &nota.retangulo.largura,
            &nota.retangulo.altura
        );

        if (camposLidos != 8) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        if (strlen(etiquetaTemporaria) != 3) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        if (!caractereValidoEtiqueta(etiquetaTemporaria[0]) ||
            !caractereValidoEtiqueta(etiquetaTemporaria[1]) ||
            !caractereValidoEtiqueta(etiquetaTemporaria[2])) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        strcpy(nota.etiqueta, etiquetaTemporaria);

        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        nota.cor.r = r;
        nota.cor.g = g;
        nota.cor.b = b;

        if (nota.retangulo.largura <= 0 || nota.retangulo.altura <= 0) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        char *inicioTexto = strchr(linha, '"');

        if (inicioTexto == NULL) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        inicioTexto++;

        char *fimTexto = strchr(inicioTexto, '"');

        if (fimTexto == NULL) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        int tamanhoTextoFinal = 0;
        bool textoLongo = false;
        bool textoComProblema = false;

        for (char *p = inicioTexto; p < fimTexto; p++) {
            unsigned char caractereAtual = (unsigned char)*p;

            if (caractereAtual > 126) {
                continue;
            }

            if (!caractereValidoTexto(*p)) {
                textoComProblema = true;
                break;
            }

            if (tamanhoTextoFinal < TAMANHO_TEXTO_NOTA - 1) {
                nota.textoNota[tamanhoTextoFinal] = *p;
                tamanhoTextoFinal++;
            } else {
                textoLongo = true;
            }
        }

        if (textoComProblema) {
            registrarLinhaComProblema(arquivoProblemas, linha);
            continue;
        }

        nota.textoNota[tamanhoTextoFinal] = '\0';

        if (textoLongo) {
            registrarLinhaComProblema(arquivoProblemas, linha);
        }

        if (programa->quantidadeNotasCriadas >= programa->tamanhoVetorNotas) {
            if (aumentarMemoriaNotas(programa, 10) == -1) {
                fclose(arquivo);
                fclose(arquivoProblemas);
                return -1;
            }
        }

        programa->notas[programa->quantidadeNotasCriadas] = nota;
        programa->quantidadeNotasCriadas++;
    }

    fclose(arquivo);
    fclose(arquivoProblemas);

    return 0;
}

// Funções do modo principal

bool notaCorrenteValida(Programa *programa) {
    return programa->notaCorrente >= 0 &&
           programa->notaCorrente < programa->quantidadeNotasCriadas;
}

bool cursorEstaSobreNota(Programa *programa, Nota *nota) {
    int xInicio = nota->retangulo.ponto.x;
    int yInicio = nota->retangulo.ponto.y + DESLOCAMENTO_NOTAS;
    int xFim = xInicio + nota->retangulo.largura - 1;
    int yFim = yInicio + nota->retangulo.altura - 1;

    return programa->cursorTelaX >= xInicio &&
           programa->cursorTelaX <= xFim &&
           programa->cursorTelaY >= yInicio &&
           programa->cursorTelaY <= yFim;
}

void atualizarNotaCorrentePeloCursor(Programa *programa) {
    programa->notaCorrente = -1;

    for (int i = programa->quantidadeNotasCriadas - 1; i >= 0; i--) {
        if (notaCombinaBuscas(programa, &programa->notas[i]) &&
            cursorEstaSobreNota(programa, &programa->notas[i])) {
            programa->notaCorrente = i;
            return;
        }
    }
}

void moverCursorTelaEsquerda(Programa *programa) {
    if (programa->cursorTelaX <= 1) {
        return;
    }

    programa->cursorTelaX--;
    atualizarNotaCorrentePeloCursor(programa);
}

void moverCursorTelaDireita(Programa *programa) {
    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (programa->cursorTelaX >= larguraTela) {
        return;
    }

    programa->cursorTelaX++;
    atualizarNotaCorrentePeloCursor(programa);
}

void moverCursorTelaCima(Programa *programa) {
    if (programa->cursorTelaY <= DESLOCAMENTO_NOTAS + 1) {
        return;
    }

    programa->cursorTelaY--;
    atualizarNotaCorrentePeloCursor(programa);
}

void moverCursorTelaBaixo(Programa *programa) {
    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (programa->cursorTelaY >= alturaTela) {
        return;
    }

    programa->cursorTelaY++;
    atualizarNotaCorrentePeloCursor(programa);
}

void posicionarCursorNaNotaCorrente(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    programa->cursorTelaX = nota->retangulo.ponto.x;
    programa->cursorTelaY = nota->retangulo.ponto.y + DESLOCAMENTO_NOTAS;

    atualizarNotaCorrentePeloCursor(programa);
}

void desenhaCursorTela(Programa *programa) {
    t_cornormal();
    t_cortexto(BRANCO);

    t_lincol(programa->cursorTelaY, programa->cursorTelaX);
    printf("+");
    t_lincol(programa->cursorTelaY, programa->cursorTelaX);

    t_cornormal();
}

void preencherLinha(int linha, int r, int g, int b) {
    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    t_corfundo(r, g, b);
    t_lincol(linha, 1);
    printf("%*s", larguraTela, "");
    t_cornormal();
}

void desenharCabecalhoPrincipal(Programa *programa) {
    int quantidadeNotasVisiveis = contarNotasVisiveis(programa);

    preencherLinha(1, 30, 30, 30);
    t_lincol(1, 2);
    t_corfundo(30, 30, 30);
    t_cortexto(BRANCO);
    printf("MURAL DE NOTAS");

    preencherLinha(2, 45, 45, 45);
    t_lincol(2, 2);
    t_corfundo(45, 45, 45);
    t_cortexto(BRANCO);

    printf("Total: %d | Visiveis: %d | Cursor: (%d, %d)",
        programa->quantidadeNotasCriadas,
        quantidadeNotasVisiveis,
        programa->cursorTelaX,
        programa->cursorTelaY
    );

    if (notaCorrenteValida(programa)) {
        Nota *nota = &programa->notas[programa->notaCorrente];

        printf(" | Nota atual: %d | Etiqueta: %s | Tam: %dx%d",
            programa->notaCorrente,
            nota->etiqueta,
            nota->retangulo.largura,
            nota->retangulo.altura
        );
    } else {
        printf(" | Nenhuma nota selecionada");
    }

    t_cornormal();
}

void desenharFiltrosPrincipal(Programa *programa) {
    preencherLinha(3, 35, 35, 35);

    t_lincol(3, 2);
    t_corfundo(35, 35, 35);
    t_cortexto(BRANCO);

    printf("Filtros: ");

    if (programa->textoBusca[0] == '\0' && programa->etiquetaBusca[0] == '\0') {
        printf("nenhum filtro ativo");
    } else {
        if (programa->textoBusca[0] != '\0') {
            printf("texto=\"%s\" ", programa->textoBusca);
        }

        if (programa->etiquetaBusca[0] != '\0') {
            printf("etiqueta=%s", programa->etiquetaBusca);
        }
    }

    t_cornormal();
}

void desenharAjudaPrincipal() {
    preencherLinha(4, 20, 20, 20);
    t_lincol(4, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("h/j/k/l ou setas: cursor | H/J/K/L ou Shift+setas: mover nota | Ctrl+h/j/k/l: aumentar | Ctrl+y/u/i/o: diminuir");

    preencherLinha(5, 20, 20, 20);
    t_lincol(5, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("i inicio | f final | d/del apagar | I/ins recuperar | n nova | e texto | t etiqueta | c cor | b busca | B busca etiqueta | g gravar | q sair");

    t_cornormal();
}

void posicionarNotaNoCursor(Programa *programa, Nota *nota) {
    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    int alturaAreaNotas = alturaTela - DESLOCAMENTO_NOTAS;

    if (alturaAreaNotas < 1) {
        alturaAreaNotas = 1;
    }

    if (nota->retangulo.largura < 3) {
        nota->retangulo.largura = 3;
    }

    if (nota->retangulo.altura < 2) {
        nota->retangulo.altura = 2;
    }

    if (nota->retangulo.largura > larguraTela) {
        nota->retangulo.largura = larguraTela;
    }

    if (nota->retangulo.altura > alturaAreaNotas) {
        nota->retangulo.altura = alturaAreaNotas;
    }

    nota->retangulo.ponto.x = programa->cursorTelaX;
    nota->retangulo.ponto.y = programa->cursorTelaY - DESLOCAMENTO_NOTAS;

    if (nota->retangulo.ponto.x < 1) {
        nota->retangulo.ponto.x = 1;
    }

    if (nota->retangulo.ponto.y < 1) {
        nota->retangulo.ponto.y = 1;
    }

    if (nota->retangulo.ponto.x + nota->retangulo.largura - 1 > larguraTela) {
        nota->retangulo.ponto.x = larguraTela - nota->retangulo.largura + 1;
    }

    if (nota->retangulo.ponto.y + nota->retangulo.altura - 1 > alturaAreaNotas) {
        nota->retangulo.ponto.y = alturaAreaNotas - nota->retangulo.altura + 1;
    }

    if (nota->retangulo.ponto.x < 1) {
        nota->retangulo.ponto.x = 1;
    }

    if (nota->retangulo.ponto.y < 1) {
        nota->retangulo.ponto.y = 1;
    }
}

void moverRetanguloNotaEsquerda(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.ponto.x <= 1) {
        return;
    }

    nota->retangulo.ponto.x--;
    moverCursorTelaEsquerda(programa);
}

void moverRetanguloNotaDireita(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (nota->retangulo.ponto.x + nota->retangulo.largura - 1 >= larguraTela) {
        return;
    }

    nota->retangulo.ponto.x++;
    moverCursorTelaDireita(programa);
}

void moverRetanguloNotaCima(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.ponto.y <= 1) {
        return;
    }

    nota->retangulo.ponto.y--;
    moverCursorTelaCima(programa);
}

void moverRetanguloNotaBaixo(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (nota->retangulo.ponto.y + DESLOCAMENTO_NOTAS + nota->retangulo.altura - 1 >= alturaTela) {
        return;
    }

    nota->retangulo.ponto.y++;
    moverCursorTelaBaixo(programa);
}

void aumentarRetanguloNotaEsquerda(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.ponto.x <= 1) {
        return;
    }

    nota->retangulo.ponto.x--;
    nota->retangulo.largura++;

    atualizarNotaCorrentePeloCursor(programa);
}

void aumentarRetanguloNotaDireita(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (nota->retangulo.ponto.x + nota->retangulo.largura - 1 >= larguraTela) {
        return;
    }

    nota->retangulo.largura++;

    atualizarNotaCorrentePeloCursor(programa);
}

void aumentarRetanguloNotaCima(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.ponto.y <= 1) {
        return;
    }

    nota->retangulo.ponto.y--;
    nota->retangulo.altura++;

    atualizarNotaCorrentePeloCursor(programa);
}

void aumentarRetanguloNotaBaixo(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (nota->retangulo.ponto.y + DESLOCAMENTO_NOTAS + nota->retangulo.altura - 1 >= alturaTela) {
        return;
    }

    nota->retangulo.altura++;

    atualizarNotaCorrentePeloCursor(programa);
}

void diminuirRetanguloNotaEsquerda(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.largura <= 3) {
        return;
    }

    nota->retangulo.ponto.x++;
    nota->retangulo.largura--;

    atualizarNotaCorrentePeloCursor(programa);
}

void diminuirRetanguloNotaDireita(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.largura <= 3) {
        return;
    }

    nota->retangulo.largura--;

    atualizarNotaCorrentePeloCursor(programa);
}

void diminuirRetanguloNotaCima(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.altura <= 2) {
        return;
    }

    nota->retangulo.ponto.y++;
    nota->retangulo.altura--;

    atualizarNotaCorrentePeloCursor(programa);
}

void diminuirRetanguloNotaBaixo(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    if (nota->retangulo.altura <= 2) {
        return;
    }

    nota->retangulo.altura--;

    atualizarNotaCorrentePeloCursor(programa);
}

int moverFinalVetor(Programa *programa) {
    if (programa->notaCorrente < 0 || programa->notaCorrente >= programa->quantidadeNotasCriadas) {
        return -1;
    }
    
    Nota tmp = programa->notas[programa->notaCorrente];

    for (int i = programa->notaCorrente; i < programa->quantidadeNotasCriadas - 1; i++) {
        programa->notas[i] = programa->notas[i + 1];
    }

    programa->notas[programa->quantidadeNotasCriadas - 1] = tmp;

    return 0;
}

int moverInicioVetor(Programa *programa) {
    if (programa->notaCorrente < 0 || programa->notaCorrente >= programa->quantidadeNotasCriadas) {
        return -1;
    }
    
    Nota tmp = programa->notas[programa->notaCorrente];

    for (int i = programa->notaCorrente; i > 0; i--) {
        programa->notas[i] = programa->notas[i - 1];
    }
    
    programa->notas[0] = tmp;

    return 0;
}

int apagarNota(Programa *programa) {
    if (programa->notaCorrente < 0 || programa->notaCorrente >= programa->quantidadeNotasCriadas) {
        return -1;
    }
    
    programa->ultimaNotaApagada = programa->notas[programa->notaCorrente];

    moverFinalVetor(programa);

    programa->quantidadeNotasCriadas--;

    programa->existeNotaApagada = true;

    diminuirMemoriaNotas(programa);

    return 0;
}

int recuperarNotaApagada(Programa *programa) {
    if (programa->existeNotaApagada == false) {
        return -1;
    }

    if (programa->quantidadeNotasCriadas >= programa->tamanhoVetorNotas) {
        if (aumentarMemoriaNotas(programa, 10) == -1) {
            return -1;
        }
    }

    Nota notaRecuperada = programa->ultimaNotaApagada;

    posicionarNotaNoCursor(programa, &notaRecuperada);

    programa->notas[programa->quantidadeNotasCriadas] = notaRecuperada;
    programa->quantidadeNotasCriadas++;

    programa->existeNotaApagada = false;

    return 0;
}

int criarNotaPadrao(Programa *programa) {
    if (programa->quantidadeNotasCriadas >= programa->tamanhoVetorNotas) {
        if (aumentarMemoriaNotas(programa, 10) == -1) {
            return -1;
        }
    }

    Nota novaNota = {0};

    strcpy(novaNota.etiqueta, "AAA");
    strcpy(novaNota.textoNota, "Nova nota");

    novaNota.cor.r = 0;
    novaNota.cor.g = 0;
    novaNota.cor.b = 0;

    novaNota.retangulo.largura = 20;
    novaNota.retangulo.altura = 10;

    posicionarNotaNoCursor(programa, &novaNota);

    programa->notas[programa->quantidadeNotasCriadas] = novaNota;
    programa->quantidadeNotasCriadas++;

    return 0;
}

void aplicarCorTextoContraste(Cor cor) {
    float mediaCorFundo = (cor.r + cor.g + cor.b) / 3.0;

    if (mediaCorFundo < 120.0) {
        t_cortexto(BRANCO);
    } else {
        t_cortexto(PRETO);
    }
}

void desenhaNota(Nota *nota, int deslocamentoY) {
    int x = nota->retangulo.ponto.x;
    int y = nota->retangulo.ponto.y + deslocamentoY;
    int largura = nota->retangulo.largura;
    int altura = nota->retangulo.altura;

    if (largura <= 0 || altura <= 0) {
        return;
    }

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (x < 1) {
        x = 1;
    }

    if (y < 1) {
        y = 1;
    }

    if (x > larguraTela || y > alturaTela) {
        return;
    }

    if (x + largura - 1 > larguraTela) {
        largura = larguraTela - x + 1;
    }

    if (y + altura - 1 > alturaTela) {
        altura = alturaTela - y + 1;
    }

    t_corfundo(nota->cor.r, nota->cor.g, nota->cor.b);

    aplicarCorTextoContraste(nota->cor);

    for (int linha = 0; linha < altura; linha++) {
        t_lincol(y + linha, x);
        printf("%*s", largura, "");
    }

    t_lincol(y, x);
    printf("%.3s", nota->etiqueta);

    int posicaoTexto = 0;
    int linhaTexto = 1;

    while (nota->textoNota[posicaoTexto] != '\0' && linhaTexto < altura) {
        t_lincol(y + linhaTexto, x);

        for (int coluna = 0; coluna < largura && nota->textoNota[posicaoTexto] != '\0'; coluna++) {
            printf("%c", nota->textoNota[posicaoTexto]);
            posicaoTexto++;
        }

        linhaTexto++;
    }

    t_cornormal();
}

void desenhaIndicadorNotaCorrente(Programa *programa) {
    if (!notaCorrenteValida(programa)) {
        return;
    }

    Nota *nota = &programa->notas[programa->notaCorrente];

    int x = nota->retangulo.ponto.x;
    int y = nota->retangulo.ponto.y + DESLOCAMENTO_NOTAS;
    int largura = nota->retangulo.largura;
    int altura = nota->retangulo.altura;

    int xBorda = x - 1;
    int yBorda = y - 1;

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (xBorda < 1 || yBorda < 1) {
        return;
    }

    if (x + largura > larguraTela || y + altura > alturaTela) {
        return;
    }

    t_cornormal();
    t_cortexto(AMARELO);

    t_lincol(yBorda, xBorda);
    printf("┌");
    for (int coluna = 0; coluna < largura; coluna++) {
        printf("─");
    }
    printf("┐");

    for (int linha = 0; linha < altura; linha++) {
        t_lincol(y + linha, xBorda);
        printf("│");

        t_lincol(y + linha, x + largura);
        printf("│");
    }

    t_lincol(y + altura, xBorda);
    printf("└");
    for (int coluna = 0; coluna < largura; coluna++) {
        printf("─");
    }
    printf("┘");

    t_cornormal();
}

void desenharModoPrincipal(Programa *programa) {
    t_limpa();
    t_cornormal();

    int quantidadeNotasVisiveis = contarNotasVisiveis(programa);

    desenharCabecalhoPrincipal(programa);
    desenharFiltrosPrincipal(programa);
    desenharAjudaPrincipal();

    if (programa->quantidadeNotasCriadas == 0) {
        t_lincol(7, 2);
        t_cortexto(AMARELO);
        printf("Nenhuma nota criada. Pressione 'n' para criar uma nova nota.");
    } else if (quantidadeNotasVisiveis == 0) {
        t_lincol(7, 2);
        t_cortexto(AMARELO);
        printf("Nenhuma nota corresponde aos filtros atuais.");

        t_lincol(8, 2);
        t_cortexto(BRANCO);
        printf("Use 'b' para alterar a busca por texto ou 'B' para alterar a busca por etiqueta.");
    } else {
        for (int i = 0; i < programa->quantidadeNotasCriadas; i++) {
            if (notaCombinaBuscas(programa, &programa->notas[i])) {
                desenhaNota(&programa->notas[i], DESLOCAMENTO_NOTAS);
            }
        }

        if (notaCorrenteValida(programa) &&
            notaCombinaBuscas(programa, &programa->notas[programa->notaCorrente])) {
            desenhaIndicadorNotaCorrente(programa);
        }
    }

    desenhaCursorTela(programa);

    t_cornormal();
}

void modoPrincipal(Programa *programa) {
    int tecla;

    do {
        desenharModoPrincipal(programa);

        tecla = t_tecla();

        switch (tecla) {
        case 'i':
            if (moverInicioVetor(programa) == 0) {
                atualizarNotaCorrentePeloCursor(programa);
            }
            break;

        case 'f':
            if (moverFinalVetor(programa) == 0) {
                atualizarNotaCorrentePeloCursor(programa);
            }
            break;

        case 'd':
        case T_DEL:
            if (apagarNota(programa) == 0) {
                atualizarNotaCorrentePeloCursor(programa);
            }
            break;

        case 'I':
        case T_INS:
            if (recuperarNotaApagada(programa) == 0) {
                atualizarNotaCorrentePeloCursor(programa);
            }
            break;

        case 'n':
            if (criarNotaPadrao(programa) == 0) {
                atualizarNotaCorrentePeloCursor(programa);
            }
            break;

        case 'g':
            gravarArquivo(programa, NOME_ARQUIVO_PADRAO_NOTAS);
            break;

        case 'h':
        case T_ESQUERDA:
            moverCursorTelaEsquerda(programa);
            break;

        case 'l':
        case T_DIREITA:
            moverCursorTelaDireita(programa);
            break;

        case 'k':
        case T_CIMA:
            moverCursorTelaCima(programa);
            break;

        case 'j':
        case T_BAIXO:
            moverCursorTelaBaixo(programa);
            break;

        case 'H':
        case T_S_ESQUERDA:
            moverRetanguloNotaEsquerda(programa);
            break;

        case 'L':
        case T_S_DIREITA:
            moverRetanguloNotaDireita(programa);
            break;

        case 'K':
        case T_S_CIMA:
            moverRetanguloNotaCima(programa);
            break;

        case 'J':
        case T_S_BAIXO:
            moverRetanguloNotaBaixo(programa);
            break;

        case T_CTRL_H:
        case T_C_ESQUERDA:
            aumentarRetanguloNotaEsquerda(programa);
            break;

        case T_CTRL_L:
        case T_C_DIREITA:
            aumentarRetanguloNotaDireita(programa);
            break;

        case T_CTRL_K:
        case T_C_CIMA:
            aumentarRetanguloNotaCima(programa);
            break;

        case T_CTRL_J:
        case T_C_BAIXO:
            aumentarRetanguloNotaBaixo(programa);
            break;

        case T_CTRL_Y:
        case T_A_ESQUERDA:
            diminuirRetanguloNotaEsquerda(programa);
            break;

        case T_CTRL_O:
        case T_A_DIREITA:
            diminuirRetanguloNotaDireita(programa);
            break;

        case T_CTRL_I:
        case T_A_CIMA:
            diminuirRetanguloNotaCima(programa);
            break;

        case T_CTRL_U:
        case T_A_BAIXO:
            diminuirRetanguloNotaBaixo(programa);
            break;

        case 'e':
            if (notaCorrenteValida(programa) &&
                notaCombinaBuscas(programa, &programa->notas[programa->notaCorrente])) {
                programa->estado = ESTADO_EDICAO_TEXTO;
            }
            break;

        case 't':
            if (notaCorrenteValida(programa) &&
                notaCombinaBuscas(programa, &programa->notas[programa->notaCorrente])) {
                programa->estado = ESTADO_EDICAO_ETIQUETA;
            }
            break;

        case 'c':
            if (notaCorrenteValida(programa) &&
                notaCombinaBuscas(programa, &programa->notas[programa->notaCorrente])) {
                programa->estado = ESTADO_EDICAO_COR;
            }
            break;

        case 'b':
            programa->estado = ESTADO_EDICAO_BUSCA_TEXTO;
            break;

        case 'B':
            programa->estado = ESTADO_EDICAO_BUSCA_ETIQUETA;
            break;

        case 'p':
            if (procurarUltimaNotaVisivel(programa) == 0) {
                posicionarCursorNaNotaCorrente(programa);
            }
            break;

        case 'q':
        case T_ESC:
            programa->estado = ESTADO_SAIR;
            break;

        default:
            break;
        }

    } while (programa->estado == ESTADO_PRINCIPAL);
}

// Funções do modo de edição do texto da nota

void prepararEdicaoTexto(Programa *programa) {
    strcpy(programa->textoEdicao, programa->notas[programa->notaCorrente].textoNota);
    programa->cursorTextoEdicao = strlen(programa->textoEdicao);
}

void moverCursorTextoEsquerda(Programa *programa) {
    if (programa->cursorTextoEdicao > 0) {
        programa->cursorTextoEdicao--;
    }
}

void moverCursorTextoDireita(Programa *programa) {
    int tamanho = strlen(programa->textoEdicao);

    if (programa->cursorTextoEdicao < tamanho) {
        programa->cursorTextoEdicao++;
    }
} 

void inserirCaractereTexto(Programa *programa, char caractere) {
    int tamanho = strlen(programa->textoEdicao);

    if (programa->cursorTextoEdicao < 0 || programa->cursorTextoEdicao > tamanho) {
        return;
    }

    if (tamanho >= TAMANHO_TEXTO_NOTA - 1) {
        return;
    }

    if (!caractereValidoTexto(caractere)) {
        return;
    }

    for (int i = tamanho; i >= programa->cursorTextoEdicao; i--) {
        programa->textoEdicao[i + 1] = programa->textoEdicao[i];
    }

    programa->textoEdicao[programa->cursorTextoEdicao] = caractere;
    programa->cursorTextoEdicao++;
}

void apagaCaractereAnteriorTexto(Programa *programa) {
    int tamanho = strlen(programa->textoEdicao);

    if (programa->cursorTextoEdicao <= 0) {
        return;
    }

    for (int i = programa->cursorTextoEdicao -1; i < tamanho; i++) {
        programa->textoEdicao[i] = programa->textoEdicao[i + 1];
    }

    programa->cursorTextoEdicao--;
}

void apagaCaractereAtualTexto(Programa *programa) {
    int tamanho = strlen(programa->textoEdicao);

    if (programa->cursorTextoEdicao < 0 || programa->cursorTextoEdicao >= tamanho) {
        return;
    }
    
    for (int i = programa->cursorTextoEdicao; i < tamanho; i++) {
        programa->textoEdicao[i] = programa->textoEdicao[i + 1];
    }
}

void desenharModoEdicaoTexto(Programa *programa) {
    t_limpa();
    t_cornormal();

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    int tamanhoTexto = strlen(programa->textoEdicao);
    int larguraInterna = larguraTela - 4;

    if (larguraInterna < 10) {
        larguraInterna = 10;
    }

    int inicioTexto = 0;

    if (programa->cursorTextoEdicao >= larguraInterna) {
        inicioTexto = programa->cursorTextoEdicao - larguraInterna + 1;
    }

    preencherLinha(1, 30, 30, 30);
    t_lincol(1, 2);
    t_corfundo(30, 30, 30);
    t_cortexto(BRANCO);
    printf("EDICAO DO TEXTO DA NOTA");

    preencherLinha(2, 45, 45, 45);
    t_lincol(2, 2);
    t_corfundo(45, 45, 45);
    t_cortexto(BRANCO);
    printf("Nota atual: %d | Etiqueta: %s | Caracteres: %d/%d",
        programa->notaCorrente,
        programa->notas[programa->notaCorrente].etiqueta,
        tamanhoTexto,
        TAMANHO_TEXTO_NOTA - 1
    );

    preencherLinha(3, 20, 20, 20);
    t_lincol(3, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("Enter: confirmar | Esc: cancelar | Setas: mover cursor | Backspace: apagar anterior | Del: apagar atual");

    t_cornormal();

    t_lincol(5, 2);
    t_cortexto(BRANCO);
    printf("Texto da nota:");

    t_cortexto(AMARELO);
    t_lincol(6, 2);
    printf("┌");
    for (int i = 0; i < larguraInterna; i++) {
        printf("─");
    }
    printf("┐");

    t_lincol(7, 2);
    printf("│");

    t_corfundo(
        programa->notas[programa->notaCorrente].cor.r,
        programa->notas[programa->notaCorrente].cor.g,
        programa->notas[programa->notaCorrente].cor.b
    );

    aplicarCorTextoContraste(programa->notas[programa->notaCorrente].cor);

    t_lincol(7, 3);

    for (int i = 0; i < larguraInterna; i++) {
        int indiceTexto = inicioTexto + i;

        if (indiceTexto < tamanhoTexto) {
            printf("%c", programa->textoEdicao[indiceTexto]);
        } else {
            printf(" ");
        }
    }

    t_cornormal();
    t_cortexto(AMARELO);
    t_lincol(7, larguraInterna + 3);
    printf("│");

    t_lincol(8, 2);
    printf("└");
    for (int i = 0; i < larguraInterna; i++) {
        printf("─");
    }
    printf("┘");

    int posicaoCursorVisivel = programa->cursorTextoEdicao - inicioTexto;

    if (posicaoCursorVisivel >= 0 && posicaoCursorVisivel < larguraInterna) {
        t_lincol(9, 3 + posicaoCursorVisivel);
        t_cortexto(AMARELO);
        printf("^");
    }

    t_cornormal();

    if (inicioTexto > 0 || inicioTexto + larguraInterna < tamanhoTexto) {
        t_lincol(10, 2);
        t_cortexto(AMARELO);
        printf("O texto e maior que a caixa. Use as setas para navegar.");
        t_cornormal();
    }

    t_lincol(12, 2);
    t_cortexto(BRANCO);
    printf("Previa da nota:");

    Nota notaPreview = programa->notas[programa->notaCorrente];

    strcpy(notaPreview.textoNota, programa->textoEdicao);

    notaPreview.retangulo.ponto.x = 2;
    notaPreview.retangulo.ponto.y = 14;

    if (notaPreview.retangulo.largura > larguraTela - 4) {
        notaPreview.retangulo.largura = larguraTela - 4;
    }

    if (notaPreview.retangulo.largura > 50) {
        notaPreview.retangulo.largura = 50;
    }

    if (notaPreview.retangulo.altura > 8) {
        notaPreview.retangulo.altura = 8;
    }

    desenhaNota(&notaPreview, 0);

    t_cornormal();
}

void modoEdicaoTexto(Programa *programa) {
    tecla_t tecla;

    if (programa->quantidadeNotasCriadas == 0 ||
        programa->notaCorrente < 0 ||
        programa->notaCorrente >= programa->quantidadeNotasCriadas) {
        programa->estado = ESTADO_PRINCIPAL;
        return;
    }

    prepararEdicaoTexto(programa);

    do {
        desenharModoEdicaoTexto(programa);

        tecla = t_tecla();

        switch (tecla) {
        case T_CTRL_H:
        case T_ESQUERDA:
            moverCursorTextoEsquerda(programa);
            break;

        case T_CTRL_L:
        case T_DIREITA:
            moverCursorTextoDireita(programa);
            break;

        case T_CTRL_K:
        case T_HOME:
            programa->cursorTextoEdicao = 0;
            break;

        case T_CTRL_J:
        case T_END:
            programa->cursorTextoEdicao = strlen(programa->textoEdicao);
            break;

        case T_CTRL_B:
        case T_BACKSPACE:
            apagaCaractereAnteriorTexto(programa);
            break;

        case T_CTRL_D:
        case T_DEL:
            apagaCaractereAtualTexto(programa);
            break;

        case T_ENTER:
            strcpy(programa->notas[programa->notaCorrente].textoNota, programa->textoEdicao);
            programa->estado = ESTADO_PRINCIPAL;
            break;

        case T_CTRL_C:
        case T_ESC:
            programa->estado = ESTADO_PRINCIPAL;
            break;

        default:
            if (tecla >= 32 && tecla <= 126) {
                inserirCaractereTexto(programa, tecla);
            }
            break;
        }

    } while (programa->estado == ESTADO_EDICAO_TEXTO);
}

// Funções do modo de edição de etiquetas

void prepararEdicaoEtiqueta(Programa *programa) {
    strcpy(programa->etiquetaEdicao, programa->notas[programa->notaCorrente].etiqueta);
    programa->cursorEtiquetaEdicao = strlen(programa->etiquetaEdicao);
}

void moverCursorEtiquetaEsquerda(Programa *programa) {
    if (programa->cursorEtiquetaEdicao > 0) {
        programa->cursorEtiquetaEdicao--;
    }
}

void moverCursorEtiquetaDireita(Programa *programa) {
    int tamanho = strlen(programa->etiquetaEdicao);

    if (programa->cursorEtiquetaEdicao < tamanho) {
        programa->cursorEtiquetaEdicao++;
    }
}

void inserirCaractereEtiqueta(Programa *programa, char caractere) {
    int tamanho = strlen(programa->etiquetaEdicao);

    if (programa->cursorEtiquetaEdicao < 0 || programa->cursorEtiquetaEdicao > tamanho) {
        return;
    }

    if (tamanho >= TAMANHO_TEXTO_ETIQUETA - 1) {
        return;
    }

    if (!caractereValidoEtiqueta(caractere)) {
        return;
    }

    for (int i = tamanho; i >= programa->cursorEtiquetaEdicao; i--) {
        programa->etiquetaEdicao[i + 1] = programa->etiquetaEdicao[i];
    }

    programa->etiquetaEdicao[programa->cursorEtiquetaEdicao] = caractere;
    programa->cursorEtiquetaEdicao++;
}

void apagaCaractereAnteriorEtiqueta(Programa *programa) {
    int tamanho = strlen(programa->etiquetaEdicao);

    if (programa->cursorEtiquetaEdicao <= 0) {
        return;
    }

    for (int i = programa->cursorEtiquetaEdicao -1; i < tamanho; i++) {
        programa->etiquetaEdicao[i] = programa->etiquetaEdicao[i + 1];
    }

    programa->cursorEtiquetaEdicao--;
}

void apagaCaractereAtualEtiqueta(Programa *programa) {
    int tamanho = strlen(programa->etiquetaEdicao);

    if (programa->cursorEtiquetaEdicao < 0 || programa->cursorEtiquetaEdicao >= tamanho) {
        return;
    }
    
    for (int i = programa->cursorEtiquetaEdicao; i < tamanho; i++) {
        programa->etiquetaEdicao[i] = programa->etiquetaEdicao[i + 1];
    }
}

void aplicarEtiquetaNotasVisiveis(Programa *programa) {
    for (int i = 0; i < programa->quantidadeNotasCriadas; i++) {
        if (notaCombinaBuscas(programa, &programa->notas[i])) {
            strcpy(programa->notas[i].etiqueta, programa->etiquetaEdicao);
        }
    }
}

void desenharModoEdicaoEtiqueta(Programa *programa) {
    t_limpa();
    t_cornormal();

    int tamanhoEtiqueta = strlen(programa->etiquetaEdicao);

    preencherLinha(1, 30, 30, 30);
    t_lincol(1, 2);
    t_corfundo(30, 30, 30);
    t_cortexto(BRANCO);
    printf("EDICAO DA ETIQUETA DA NOTA");

    preencherLinha(2, 45, 45, 45);
    t_lincol(2, 2);
    t_corfundo(45, 45, 45);
    t_cortexto(BRANCO);
    printf("Nota atual: %d | Etiqueta atual: %s | Caracteres: %d/3",
        programa->notaCorrente,
        programa->notas[programa->notaCorrente].etiqueta,
        tamanhoEtiqueta
    );

    preencherLinha(3, 20, 20, 20);
    t_lincol(3, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("Enter: nota atual | Ctrl+T/Alt+Enter: notas visiveis | Ctrl+C/Esc: cancelar | Setas: cursor | Backspace: apagar | Del: apagar atual");
    t_cornormal();

    t_lincol(5, 2);
    t_cortexto(BRANCO);
    printf("Nova etiqueta:");

    t_cortexto(AMARELO);

    t_lincol(6, 2);
    printf("┌───┬───┬───┐");

    t_lincol(7, 2);
    printf("│");

    for (int i = 0; i < 3; i++) {
        t_cornormal();

        if (i < tamanhoEtiqueta) {
            t_corfundo(
                programa->notas[programa->notaCorrente].cor.r,
                programa->notas[programa->notaCorrente].cor.g,
                programa->notas[programa->notaCorrente].cor.b
            );

            aplicarCorTextoContraste(programa->notas[programa->notaCorrente].cor);

            printf(" %c ", programa->etiquetaEdicao[i]);
        } else {
            t_corfundo(60, 60, 60);
            t_cortexto(BRANCO);
            printf(" _ ");
        }

        t_cornormal();
        t_cortexto(AMARELO);
        printf("│");
    }

    t_lincol(8, 2);
    printf("└───┴───┴───┘");

    int colunaCursor = 4 + programa->cursorEtiquetaEdicao * 4;

    if (programa->cursorEtiquetaEdicao >= 0 &&
        programa->cursorEtiquetaEdicao <= 3) {
        t_lincol(9, colunaCursor);
        t_cortexto(AMARELO);
        printf("^");
    }

    t_cornormal();

    t_lincol(11, 2);
    if (tamanhoEtiqueta == 3) {
        t_cortexto(VERDE);
        printf("Etiqueta valida. Enter aplica na nota atual. Ctrl+T/Alt+Enter aplica em todas as notas visiveis.");
    } else {
        t_cortexto(AMARELO);
        printf("A etiqueta deve ter exatamente 3 caracteres: letras maiusculas ou digitos.");
    }

    t_lincol(13, 2);
    t_cortexto(BRANCO);
    printf("Previa da nota:");

    Nota notaPreview = programa->notas[programa->notaCorrente];

    if (tamanhoEtiqueta == 3) {
        strcpy(notaPreview.etiqueta, programa->etiquetaEdicao);
    } else {
        strcpy(notaPreview.etiqueta, programa->notas[programa->notaCorrente].etiqueta);
    }

    notaPreview.retangulo.ponto.x = 2;
    notaPreview.retangulo.ponto.y = 15;

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    if (notaPreview.retangulo.largura > larguraTela - 4) {
        notaPreview.retangulo.largura = larguraTela - 4;
    }

    if (notaPreview.retangulo.largura > 50) {
        notaPreview.retangulo.largura = 50;
    }

    if (notaPreview.retangulo.altura > 8) {
        notaPreview.retangulo.altura = 8;
    }

    desenhaNota(&notaPreview, 0);

    t_cornormal();
}

void modoEdicaoEtiqueta(Programa *programa) {
    tecla_t tecla;

    if (programa->quantidadeNotasCriadas == 0 ||
        programa->notaCorrente < 0 ||
        programa->notaCorrente >= programa->quantidadeNotasCriadas) {
        programa->estado = ESTADO_PRINCIPAL;
        return;
    }

    prepararEdicaoEtiqueta(programa);

    do {
        desenharModoEdicaoEtiqueta(programa);

        tecla = t_tecla();

        switch (tecla) {
        case T_CTRL_H:
        case T_ESQUERDA:
            moverCursorEtiquetaEsquerda(programa);
            break;

        case T_CTRL_L:
        case T_DIREITA:
            moverCursorEtiquetaDireita(programa);
            break;

        case T_CTRL_B:
        case T_BACKSPACE:
            apagaCaractereAnteriorEtiqueta(programa);
            break;

        case T_CTRL_D:
        case T_DEL:
            apagaCaractereAtualEtiqueta(programa);
            break;

        case T_ENTER:
            if (strlen(programa->etiquetaEdicao) == 3) {
                strcpy(programa->notas[programa->notaCorrente].etiqueta, programa->etiquetaEdicao);
                programa->estado = ESTADO_PRINCIPAL;
            }
            break;

        case T_CTRL_T:
        case T_ALT_ENTER:
            if (strlen(programa->etiquetaEdicao) == 3) {
                aplicarEtiquetaNotasVisiveis(programa);
                atualizarNotaCorrentePeloCursor(programa);
                programa->estado = ESTADO_PRINCIPAL;
            }
            break;

        case T_CTRL_C:
        case T_ESC:
            programa->estado = ESTADO_PRINCIPAL;
            break;

        default:
            if (tecla >= 32 && tecla <= 126) {
                inserirCaractereEtiqueta(programa, tecla);
            }
            break;
        }

    } while (programa->estado == ESTADO_EDICAO_ETIQUETA);
}

// Funções do modo de edição de cores

void prepararEdicaoCor(Programa *programa) {
    programa->corEdicao.r = programa->notas[programa->notaCorrente].cor.r;
    programa->corEdicao.g = programa->notas[programa->notaCorrente].cor.g;
    programa->corEdicao.b = programa->notas[programa->notaCorrente].cor.b;
    programa->cursorCor = COMPONENTE_VERMELHO;
    programa->ultimaTeclaFoiDigito = false;
}

void moverCursorCorEsquerda(Programa *programa) {
    if (programa->cursorCor <= COMPONENTE_VERMELHO) {
        return;
    }
    
    programa->cursorCor--;
}

void moverCursorCorDireita(Programa *programa) {
    if (programa->cursorCor >= COMPONENTE_AZUL) {
        return;
    }
    
    programa->cursorCor++;
}

void aumenta1Componente(Programa *programa) {
    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        if (programa->corEdicao.r >= 255) {
            return;
        }
        
        programa->corEdicao.r++;

        break;
    
    case COMPONENTE_VERDE:
        if (programa->corEdicao.g >= 255) {
            return;
        }
        
        programa->corEdicao.g++;

        break;

    case COMPONENTE_AZUL:
        if (programa->corEdicao.b >= 255) {
            return;
        }
        
        programa->corEdicao.b++;

        break;

    default:
        return;
        break;
    }
}

void diminui1Componente(Programa *programa) {
    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        if (programa->corEdicao.r <= 0) {
            return;
        }
        
        programa->corEdicao.r--;

        break;
    
    case COMPONENTE_VERDE:
        if (programa->corEdicao.g <= 0) {
            return;
        }
        
        programa->corEdicao.g--;

        break;

    case COMPONENTE_AZUL:
        if (programa->corEdicao.b <= 0) {
            return;
        }
        
        programa->corEdicao.b--;

        break;

    default:
        return;
        break;
    }
}

void aumenta10Componente(Programa *programa) {
    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        if (programa->corEdicao.r > 245) {
            programa->corEdicao.r = 255;
        } else {
            programa->corEdicao.r = programa->corEdicao.r + 10;
        }
        break;
    
    case COMPONENTE_VERDE:
        if (programa->corEdicao.g > 245) {
            programa->corEdicao.g = 255;
        } else {
            programa->corEdicao.g = programa->corEdicao.g + 10;
        }
        break;

    case COMPONENTE_AZUL:
        if (programa->corEdicao.b > 245) {
            programa->corEdicao.b = 255;
        } else {
            programa->corEdicao.b = programa->corEdicao.b + 10;
        }
        break;

    default:
        return;
        break;
    }
}

void diminui10Componente(Programa *programa) {
    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        if (programa->corEdicao.r < 10) {
            programa->corEdicao.r = 0;
        } else {
            programa->corEdicao.r = programa->corEdicao.r - 10;
        }
        break;
    
    case COMPONENTE_VERDE:
        if (programa->corEdicao.g < 10) {
            programa->corEdicao.g = 0;
        } else {
            programa->corEdicao.g = programa->corEdicao.g - 10;
        }
        break;

    case COMPONENTE_AZUL:
        if (programa->corEdicao.b < 10) {
            programa->corEdicao.b = 0;
        } else {
            programa->corEdicao.b = programa->corEdicao.b - 10;
        }
        break;

    default:
        return;
        break;
    }
}

int obterComponenteCorSelecionado(Programa *programa) {
    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        return programa->corEdicao.r;

    case COMPONENTE_VERDE:
        return programa->corEdicao.g;

    case COMPONENTE_AZUL:
        return programa->corEdicao.b;

    default:
        return 0;
    }
}

void definirComponenteCorSelecionado(Programa *programa, int valor) {
    if (valor < 0) {
        valor = 0;
    }

    if (valor > 255) {
        valor = 255;
    }

    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        programa->corEdicao.r = valor;
        break;

    case COMPONENTE_VERDE:
        programa->corEdicao.g = valor;
        break;

    case COMPONENTE_AZUL:
        programa->corEdicao.b = valor;
        break;

    default:
        break;
    }
}

void processarDigitoCor(Programa *programa, int tecla) {
    if (tecla < '0' || tecla > '9') {
        programa->ultimaTeclaFoiDigito = false;
        return;
    }

    int digito = tecla - '0';
    int valorAtual = obterComponenteCorSelecionado(programa);
    int novoValor;

    if (programa->ultimaTeclaFoiDigito) {
        novoValor = valorAtual * 10 + digito;

        if (novoValor > 255) {
            novoValor = valorAtual;
        }
    } else {
        novoValor = digito;
    }

    definirComponenteCorSelecionado(programa, novoValor);
    programa->ultimaTeclaFoiDigito = true;
}

void processarBackSpace(Programa *programa) {
    int valorAtual = obterComponenteCorSelecionado(programa);

    valorAtual = valorAtual / 10;

    definirComponenteCorSelecionado(programa, valorAtual);

    if (valorAtual == 0) {
        programa->ultimaTeclaFoiDigito = false;
    } else {
        programa->ultimaTeclaFoiDigito = true;
    }
}

void aplicarCorNotasVisiveis(Programa *programa) {
    for (int i = 0; i < programa->quantidadeNotasCriadas; i++) {
        if (notaCombinaBuscas(programa, &programa->notas[i])) {
            programa->notas[i].cor = programa->corEdicao;
        }
    }
}

void desenharModoEdicaoCor(Programa *programa) {
    t_limpa();
    t_cornormal();

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    const char *nomeComponente;

    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        nomeComponente = "vermelho";
        break;

    case COMPONENTE_VERDE:
        nomeComponente = "verde";
        break;

    case COMPONENTE_AZUL:
        nomeComponente = "azul";
        break;

    default:
        nomeComponente = "desconhecido";
        break;
    }

    preencherLinha(1, 30, 30, 30);
    t_lincol(1, 2);
    t_corfundo(30, 30, 30);
    t_cortexto(BRANCO);
    printf("EDICAO DA COR DA NOTA");

    preencherLinha(2, 45, 45, 45);
    t_lincol(2, 2);
    t_corfundo(45, 45, 45);
    t_cortexto(BRANCO);
    printf("Nota atual: %d | Componente: %s | RGB(%d, %d, %d)",
        programa->notaCorrente,
        nomeComponente,
        programa->corEdicao.r,
        programa->corEdicao.g,
        programa->corEdicao.b
    );

    preencherLinha(3, 20, 20, 20);
    t_lincol(3, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("e/r: vermelho | v/g: verde | a/b: azul | Cima/Baixo: +/-1 | Shift+Cima/Baixo: +/-10 | Enter: atual | Ctrl+T/Alt+Enter: visiveis");

    preencherLinha(4, 20, 20, 20);
    t_lincol(4, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("Esquerda/Direita: componente | Digitos: valor | Backspace: apagar digito | Ctrl+B/Esc: cancelar");

    t_cornormal();

    t_lincol(6, 2);
    t_cortexto(BRANCO);
    printf("Componentes da cor:");

    int colunas[3] = {2, 14, 26};
    int valores[3] = {
        programa->corEdicao.r,
        programa->corEdicao.g,
        programa->corEdicao.b
    };
    const char *nomes[3] = {"R", "G", "B"};

    for (int i = 0; i < 3; i++) {
        int coluna = colunas[i];

        if (i == COMPONENTE_VERMELHO) {
            t_cortexto(VERMELHO);
        } else if (i == COMPONENTE_VERDE) {
            t_cortexto(VERDE);
        } else {
            t_cortexto(AZUL);
        }

        t_lincol(8, coluna);
        printf("┌─────────┐");

        t_lincol(9, coluna);
        printf("│");

        t_cornormal();
        t_corfundo(40, 40, 40);
        t_cortexto(BRANCO);
        printf(" %s = %3d ", nomes[i], valores[i]);

        t_cornormal();

        if (i == COMPONENTE_VERMELHO) {
            t_cortexto(VERMELHO);
        } else if (i == COMPONENTE_VERDE) {
            t_cortexto(VERDE);
        } else {
            t_cortexto(AZUL);
        }

        printf("│");

        t_lincol(10, coluna);
        printf("└─────────┘");
    }

    t_cortexto(AMARELO);

    switch (programa->cursorCor) {
    case COMPONENTE_VERMELHO:
        t_lincol(11, colunas[0]);
        printf("^^^^^^^^^^^");
        break;

    case COMPONENTE_VERDE:
        t_lincol(11, colunas[1]);
        printf("^^^^^^^^^^^");
        break;

    case COMPONENTE_AZUL:
        t_lincol(11, colunas[2]);
        printf("^^^^^^^^^^^");
        break;

    default:
        break;
    }

    t_cornormal();

    t_lincol(13, 2);
    t_cortexto(BRANCO);
    printf("Previa da cor:");

    t_corfundo(
        programa->corEdicao.r,
        programa->corEdicao.g,
        programa->corEdicao.b
    );

    aplicarCorTextoContraste(programa->corEdicao);

    for (int linha = 0; linha < 3; linha++) {
        t_lincol(14 + linha, 2);
        printf("%*s", 36, "");
    }

    t_lincol(15, 4);
    printf("RGB(%d, %d, %d)",
        programa->corEdicao.r,
        programa->corEdicao.g,
        programa->corEdicao.b
    );

    t_cornormal();

    t_lincol(18, 2);
    t_cortexto(BRANCO);
    printf("Previa da nota:");

    Nota notaPreview = programa->notas[programa->notaCorrente];

    notaPreview.cor = programa->corEdicao;
    notaPreview.retangulo.ponto.x = 2;
    notaPreview.retangulo.ponto.y = 20;

    if (notaPreview.retangulo.largura > larguraTela - 4) {
        notaPreview.retangulo.largura = larguraTela - 4;
    }

    if (notaPreview.retangulo.largura > 50) {
        notaPreview.retangulo.largura = 50;
    }

    if (notaPreview.retangulo.altura > 8) {
        notaPreview.retangulo.altura = 8;
    }

    desenhaNota(&notaPreview, 0);

    t_cornormal();
}

void modoEdicaoCor(Programa *programa) {
    int tecla;

    if (programa->quantidadeNotasCriadas == 0 ||
        programa->notaCorrente < 0 ||
        programa->notaCorrente >= programa->quantidadeNotasCriadas) {
        programa->estado = ESTADO_PRINCIPAL;
        return;
    }

    prepararEdicaoCor(programa);

    do {
        desenharModoEdicaoCor(programa);

        tecla = t_tecla();

        if (tecla == T_NADA) {
            continue;
        }

        if (tecla >= '0' && tecla <= '9') {
            processarDigitoCor(programa, tecla);
        } else {
            programa->ultimaTeclaFoiDigito = false;

            switch (tecla) {
            case T_BACKSPACE:
                processarBackSpace(programa);
                break;

            case 'e':
            case 'r':
                programa->cursorCor = COMPONENTE_VERMELHO;
                break;

            case 'v':
            case 'g':
                programa->cursorCor = COMPONENTE_VERDE;
                break;

            case 'a':
            case 'b':
                programa->cursorCor = COMPONENTE_AZUL;
                break;

            case 'h':
            case T_ESQUERDA:
                moverCursorCorEsquerda(programa);
                break;

            case 'l':
            case T_DIREITA:
                moverCursorCorDireita(programa);
                break;

            case 'k':
            case T_CIMA:
                aumenta1Componente(programa);
                break;

            case 'j':
            case T_BAIXO:
                diminui1Componente(programa);
                break;

            case 'K':
            case T_S_CIMA:
                aumenta10Componente(programa);
                break;

            case 'J':
            case T_S_BAIXO:
                diminui10Componente(programa);
                break;

            case T_ENTER:
                programa->notas[programa->notaCorrente].cor = programa->corEdicao;
                programa->estado = ESTADO_PRINCIPAL;
                break;

            case T_CTRL_T:
            case T_ALT_ENTER:
                aplicarCorNotasVisiveis(programa);
                programa->estado = ESTADO_PRINCIPAL;
                break;

            case T_CTRL_B:
            case T_ESC:
                programa->estado = ESTADO_PRINCIPAL;
                break;

            default:
                break;
            }
        }

    } while (programa->estado == ESTADO_EDICAO_COR);
}

// Funções do modo de busca de notas pelo texto da nota

void moverCursorTextoBuscaEsquerda(Programa *programa) {
    if (programa->cursorTextoBusca > 0) {
        programa->cursorTextoBusca--;
    }
}

void moverCursorTextoBuscaDireita(Programa *programa) {
    int tamanho = strlen(programa->textoBusca);

    if (programa->cursorTextoBusca < tamanho) {
        programa->cursorTextoBusca++;
    }
}

void inserirCaractereTextoBusca(Programa *programa, char caractere) {
    int tamanho = strlen(programa->textoBusca);

    if (programa->cursorTextoBusca < 0 || programa->cursorTextoBusca > tamanho) {
        return;
    }

    if (tamanho >= TAMANHO_TEXTO_NOTA - 1) {
        return;
    }

    if (!caractereValidoTexto(caractere)) {
        return;
    }

    for (int i = tamanho; i >= programa->cursorTextoBusca; i--) {
        programa->textoBusca[i + 1] = programa->textoBusca[i];
    }

    programa->textoBusca[programa->cursorTextoBusca] = caractere;
    programa->cursorTextoBusca++;
}

void apagaCaractereAnteriorTextoBusca(Programa *programa) {
    int tamanho = strlen(programa->textoBusca);

    if (programa->cursorTextoBusca <= 0) {
        return;
    }

    for (int i = programa->cursorTextoBusca - 1; i < tamanho; i++) {
        programa->textoBusca[i] = programa->textoBusca[i + 1];
    }

    programa->cursorTextoBusca--;
}

void apagaCaractereAtualTextoBusca(Programa *programa) {
    int tamanho = strlen(programa->textoBusca);

    if (programa->cursorTextoBusca < 0 || programa->cursorTextoBusca >= tamanho) {
        return;
    }

    for (int i = programa->cursorTextoBusca; i < tamanho; i++) {
        programa->textoBusca[i] = programa->textoBusca[i + 1];
    }
}

void desenharModoEdicaoBuscaTexto(Programa *programa) {
    t_limpa();
    t_cornormal();

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    int tamanhoTextoBusca = strlen(programa->textoBusca);
    int larguraInterna = larguraTela - 4;

    if (larguraInterna < 10) {
        larguraInterna = 10;
    }

    int inicioTexto = 0;

    if (programa->cursorTextoBusca >= larguraInterna) {
        inicioTexto = programa->cursorTextoBusca - larguraInterna + 1;
    }

    preencherLinha(1, 30, 30, 30);
    t_lincol(1, 2);
    t_corfundo(30, 30, 30);
    t_cortexto(BRANCO);
    printf("BUSCA DE NOTAS POR TEXTO");

    preencherLinha(2, 45, 45, 45);
    t_lincol(2, 2);
    t_corfundo(45, 45, 45);
    t_cortexto(BRANCO);
    printf("Total: %d | Visiveis agora: %d | Caracteres da busca: %d/%d",
        programa->quantidadeNotasCriadas,
        contarNotasVisiveis(programa),
        tamanhoTextoBusca,
        TAMANHO_TEXTO_NOTA - 1
    );

    preencherLinha(3, 20, 20, 20);
    t_lincol(3, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("Enter: confirmar | Esc: cancelar | Setas: mover cursor | Backspace: apagar anterior | Del: apagar atual");

    t_cornormal();

    t_lincol(5, 2);
    t_cortexto(BRANCO);
    printf("Texto de busca:");

    t_cortexto(AMARELO);
    t_lincol(6, 2);
    printf("┌");
    for (int i = 0; i < larguraInterna; i++) {
        printf("─");
    }
    printf("┐");

    t_lincol(7, 2);
    printf("│");

    t_cornormal();
    t_corfundo(40, 40, 40);
    t_cortexto(BRANCO);

    t_lincol(7, 3);

    for (int i = 0; i < larguraInterna; i++) {
        int indiceTexto = inicioTexto + i;

        if (indiceTexto < tamanhoTextoBusca) {
            printf("%c", programa->textoBusca[indiceTexto]);
        } else {
            printf(" ");
        }
    }

    t_cornormal();
    t_cortexto(AMARELO);
    t_lincol(7, larguraInterna + 3);
    printf("│");

    t_lincol(8, 2);
    printf("└");
    for (int i = 0; i < larguraInterna; i++) {
        printf("─");
    }
    printf("┘");

    int posicaoCursorVisivel = programa->cursorTextoBusca - inicioTexto;

    if (posicaoCursorVisivel >= 0 && posicaoCursorVisivel < larguraInterna) {
        t_lincol(9, 3 + posicaoCursorVisivel);
        t_cortexto(AMARELO);
        printf("^");
    }

    t_cornormal();

    t_lincol(11, 2);

    if (programa->textoBusca[0] == '\0') {
        t_cortexto(AMARELO);
        printf("Busca vazia: todas as notas passam pelo filtro de texto.");
    } else {
        t_cortexto(BRANCO);
        printf("Filtro atual: notas cujo texto contenha \"%s\".", programa->textoBusca);
    }

    if (programa->etiquetaBusca[0] != '\0') {
        t_lincol(12, 2);
        t_cortexto(AMARELO);
        printf("Filtro de etiqueta tambem ativo: %s", programa->etiquetaBusca);
    }

    if (programa->quantidadeNotasCriadas > 0) {
        int notaEncontrada = -1;

        for (int i = programa->quantidadeNotasCriadas - 1; i >= 0; i--) {
            if (notaCombinaBuscas(programa, &programa->notas[i])) {
                notaEncontrada = i;
                break;
            }
        }

        if (notaEncontrada != -1) {
            t_lincol(14, 2);
            t_cortexto(VERDE);
            printf("Ultima nota visivel encontrada: %d", notaEncontrada);

            t_lincol(16, 2);
            t_cortexto(BRANCO);
            printf("Previa da nota encontrada:");

            Nota notaPreview = programa->notas[notaEncontrada];

            notaPreview.retangulo.ponto.x = 2;
            notaPreview.retangulo.ponto.y = 18;

            if (notaPreview.retangulo.largura > larguraTela - 4) {
                notaPreview.retangulo.largura = larguraTela - 4;
            }

            if (notaPreview.retangulo.largura > 50) {
                notaPreview.retangulo.largura = 50;
            }

            if (notaPreview.retangulo.altura > 8) {
                notaPreview.retangulo.altura = 8;
            }

            desenhaNota(&notaPreview, 0);
        } else {
            t_lincol(14, 2);
            t_cortexto(AMARELO);
            printf("Nenhuma nota encontrada para essa busca.");
        }
    } else {
        t_lincol(14, 2);
        t_cortexto(AMARELO);
        printf("Nenhuma nota criada.");
    }

    t_cornormal();
}

void modoEdicaoBuscaTexto(Programa *programa) {
    tecla_t tecla;

    programa->cursorTextoBusca = strlen(programa->textoBusca);

    do {
        desenharModoEdicaoBuscaTexto(programa);

        tecla = t_tecla();

        switch (tecla) {
        case T_CTRL_H:
        case T_ESQUERDA:
            moverCursorTextoBuscaEsquerda(programa);
            break;

        case T_CTRL_L:
        case T_DIREITA:
            moverCursorTextoBuscaDireita(programa);
            break;

        case T_CTRL_K:
        case T_HOME:
            programa->cursorTextoBusca = 0;
            break;

        case T_CTRL_J:
        case T_END:
            programa->cursorTextoBusca = strlen(programa->textoBusca);
            break;

        case T_CTRL_B:
        case T_BACKSPACE:
            apagaCaractereAnteriorTextoBusca(programa);
            break;

        case T_CTRL_D:
        case T_DEL:
            apagaCaractereAtualTextoBusca(programa);
            break;

        case T_ENTER:
            if (programa->quantidadeNotasCriadas > 0) {
                if (procurarUltimaNotaVisivel(programa) == 0) {
                    posicionarCursorNaNotaCorrente(programa);
                } else {
                    programa->notaCorrente = -1;
                }
            } else {
                programa->notaCorrente = -1;
            }

            programa->estado = ESTADO_PRINCIPAL;
            break;

        case T_CTRL_C:
        case T_ESC:
            programa->textoBusca[0] = '\0';
            programa->cursorTextoBusca = 0;

            if (programa->quantidadeNotasCriadas > 0) {
                if (procurarUltimaNotaVisivel(programa) == 0) {
                    posicionarCursorNaNotaCorrente(programa);
                } else {
                    programa->notaCorrente = -1;
                }
            } else {
                programa->notaCorrente = -1;
            }

            programa->estado = ESTADO_PRINCIPAL;
            break;

        default:
            if (tecla >= 32 && tecla <= 126) {
                inserirCaractereTextoBusca(programa, tecla);
            }
            break;
        }

    } while (programa->estado == ESTADO_EDICAO_BUSCA_TEXTO);
}

// Funções do modo de busca de notas pela etiqueta da nota

void moverCursorEtiquetaBuscaEsquerda(Programa *programa) {
    if (programa->cursorEtiquetaBusca > 0) {
        programa->cursorEtiquetaBusca--;
    }
}

void moverCursorEtiquetaBuscaDireita(Programa *programa) {
    int tamanho = strlen(programa->etiquetaBusca);

    if (programa->cursorEtiquetaBusca < tamanho) {
        programa->cursorEtiquetaBusca++;
    }
}

void inserirCaractereEtiquetaBusca(Programa *programa, char caractere) {
    int tamanho = strlen(programa->etiquetaBusca);

    if (programa->cursorEtiquetaBusca < 0 || programa->cursorEtiquetaBusca > tamanho) {
        return;
    }

    if (tamanho >= TAMANHO_TEXTO_ETIQUETA - 1) {
        return;
    }

    if (!caractereValidoEtiqueta(caractere)) {
        return;
    }

    for (int i = tamanho; i >= programa->cursorEtiquetaBusca; i--) {
        programa->etiquetaBusca[i + 1] = programa->etiquetaBusca[i];
    }

    programa->etiquetaBusca[programa->cursorEtiquetaBusca] = caractere;
    programa->cursorEtiquetaBusca++;
}

void apagaCaractereAnteriorEtiquetaBusca(Programa *programa) {
    int tamanho = strlen(programa->etiquetaBusca);

    if (programa->cursorEtiquetaBusca <= 0) {
        return;
    }

    for (int i = programa->cursorEtiquetaBusca - 1; i < tamanho; i++) {
        programa->etiquetaBusca[i] = programa->etiquetaBusca[i + 1];
    }

    programa->cursorEtiquetaBusca--;
}

void apagaCaractereAtualEtiquetaBusca(Programa *programa) {
    int tamanho = strlen(programa->etiquetaBusca);

    if (programa->cursorEtiquetaBusca < 0 || programa->cursorEtiquetaBusca >= tamanho) {
        return;
    }

    for (int i = programa->cursorEtiquetaBusca; i < tamanho; i++) {
        programa->etiquetaBusca[i] = programa->etiquetaBusca[i + 1];
    }
}

void desenharModoEdicaoBuscaEtiqueta(Programa *programa) {
    t_limpa();
    t_cornormal();

    int larguraTela;
    int alturaTela;

    t_tamanho(&larguraTela, &alturaTela);

    int tamanhoEtiquetaBusca = strlen(programa->etiquetaBusca);

    preencherLinha(1, 30, 30, 30);
    t_lincol(1, 2);
    t_corfundo(30, 30, 30);
    t_cortexto(BRANCO);
    printf("BUSCA DE NOTAS POR ETIQUETA");

    preencherLinha(2, 45, 45, 45);
    t_lincol(2, 2);
    t_corfundo(45, 45, 45);
    t_cortexto(BRANCO);
    printf("Total: %d | Visiveis agora: %d | Caracteres da busca: %d/3",
        programa->quantidadeNotasCriadas,
        contarNotasVisiveis(programa),
        tamanhoEtiquetaBusca
    );

    preencherLinha(3, 20, 20, 20);
    t_lincol(3, 2);
    t_corfundo(20, 20, 20);
    t_cortexto(BRANCO);
    printf("Enter: confirmar | Esc: limpar busca | Setas: mover cursor | Backspace: apagar anterior | Del: apagar atual");

    t_cornormal();

    t_lincol(5, 2);
    t_cortexto(BRANCO);
    printf("Etiqueta de busca:");

    t_cortexto(AMARELO);

    t_lincol(6, 2);
    printf("┌───┬───┬───┐");

    t_lincol(7, 2);
    printf("│");

    for (int i = 0; i < 3; i++) {
        t_cornormal();

        if (i < tamanhoEtiquetaBusca) {
            t_corfundo(40, 40, 40);
            t_cortexto(BRANCO);
            printf(" %c ", programa->etiquetaBusca[i]);
        } else {
            t_corfundo(60, 60, 60);
            t_cortexto(BRANCO);
            printf(" _ ");
        }

        t_cornormal();
        t_cortexto(AMARELO);
        printf("│");
    }

    t_lincol(8, 2);
    printf("└───┴───┴───┘");

    int colunaCursor = 4 + programa->cursorEtiquetaBusca * 4;

    if (programa->cursorEtiquetaBusca >= 0 &&
        programa->cursorEtiquetaBusca <= 3) {
        t_lincol(9, colunaCursor);
        t_cortexto(AMARELO);
        printf("^");
    }

    t_cornormal();

    t_lincol(11, 2);

    if (programa->etiquetaBusca[0] == '\0') {
        t_cortexto(AMARELO);
        printf("Busca vazia: todas as notas passam pelo filtro de etiqueta.");
    } else {
        t_cortexto(BRANCO);
        printf("Filtro atual: notas cuja etiqueta comece com \"%s\".", programa->etiquetaBusca);
    }

    if (programa->textoBusca[0] != '\0') {
        t_lincol(12, 2);
        t_cortexto(AMARELO);
        printf("Filtro de texto tambem ativo: \"%s\"", programa->textoBusca);
    }

    if (programa->quantidadeNotasCriadas > 0) {
        int notaEncontrada = -1;

        for (int i = programa->quantidadeNotasCriadas - 1; i >= 0; i--) {
            if (notaCombinaBuscas(programa, &programa->notas[i])) {
                notaEncontrada = i;
                break;
            }
        }

        if (notaEncontrada != -1) {
            t_lincol(14, 2);
            t_cortexto(VERDE);
            printf("Ultima nota visivel encontrada: %d", notaEncontrada);

            t_lincol(16, 2);
            t_cortexto(BRANCO);
            printf("Previa da nota encontrada:");

            Nota notaPreview = programa->notas[notaEncontrada];

            notaPreview.retangulo.ponto.x = 2;
            notaPreview.retangulo.ponto.y = 18;

            if (notaPreview.retangulo.largura > larguraTela - 4) {
                notaPreview.retangulo.largura = larguraTela - 4;
            }

            if (notaPreview.retangulo.largura > 50) {
                notaPreview.retangulo.largura = 50;
            }

            if (notaPreview.retangulo.altura > 8) {
                notaPreview.retangulo.altura = 8;
            }

            desenhaNota(&notaPreview, 0);
        } else {
            t_lincol(14, 2);
            t_cortexto(AMARELO);
            printf("Nenhuma nota encontrada para essa etiqueta.");
        }
    } else {
        t_lincol(14, 2);
        t_cortexto(AMARELO);
        printf("Nenhuma nota criada.");
    }

    t_cornormal();
}

void modoEdicaoBuscaEtiqueta(Programa *programa) {
    tecla_t tecla;

    programa->cursorEtiquetaBusca = strlen(programa->etiquetaBusca);

    do {
        desenharModoEdicaoBuscaEtiqueta(programa);

        tecla = t_tecla();

        switch (tecla) {
        case T_CTRL_H:
        case T_ESQUERDA:
            moverCursorEtiquetaBuscaEsquerda(programa);
            break;

        case T_CTRL_L:
        case T_DIREITA:
            moverCursorEtiquetaBuscaDireita(programa);
            break;

        case T_CTRL_B:
        case T_BACKSPACE:
            apagaCaractereAnteriorEtiquetaBusca(programa);
            break;

        case T_CTRL_D:
        case T_DEL:
            apagaCaractereAtualEtiquetaBusca(programa);
            break;

        case T_ENTER:
            if (programa->quantidadeNotasCriadas > 0) {
                if (procurarUltimaNotaVisivel(programa) == 0) {
                    posicionarCursorNaNotaCorrente(programa);
                } else {
                    programa->notaCorrente = -1;
                }
            } else {
                programa->notaCorrente = -1;
            }

            programa->estado = ESTADO_PRINCIPAL;
            break;

        case T_CTRL_C:
        case T_ESC:
            programa->etiquetaBusca[0] = '\0';
            programa->cursorEtiquetaBusca = 0;

            if (programa->quantidadeNotasCriadas > 0) {
                if (procurarUltimaNotaVisivel(programa) == 0) {
                    posicionarCursorNaNotaCorrente(programa);
                } else {
                    programa->notaCorrente = -1;
                }
            } else {
                programa->notaCorrente = -1;
            }

            programa->estado = ESTADO_PRINCIPAL;
            break;

        default:
            if (tecla >= 32 && tecla <= 126) {
                inserirCaractereEtiquetaBusca(programa, tecla);
            }
            break;
        }

    } while (programa->estado == ESTADO_EDICAO_BUSCA_ETIQUETA);
}

// Função geral de busca

bool notaCombinaBuscas(Programa *programa, Nota *nota) {
    if (programa->textoBusca[0] != '\0' &&
        strstr(nota->textoNota, programa->textoBusca) == NULL) {
        return false;
    }

    if (programa->etiquetaBusca[0] != '\0' &&
        strncmp(nota->etiqueta, programa->etiquetaBusca, strlen(programa->etiquetaBusca)) != 0) {
        return false;
    }

    return true;
}

int procurarUltimaNotaVisivel(Programa *programa) {
    for (int i = programa->quantidadeNotasCriadas - 1; i >= 0; i--) {
        if (notaCombinaBuscas(programa, &programa->notas[i])) {
            programa->notaCorrente = i;
            return 0;
        }
    }

    programa->notaCorrente = -1;
    return -1;
}

int contarNotasVisiveis(Programa *programa) {
    int quantidade = 0;

    for (int i = 0; i < programa->quantidadeNotasCriadas; i++) {
        if (notaCombinaBuscas(programa, &programa->notas[i])) {
            quantidade++;
        }
    }

    return quantidade;
}

int main() {
    Programa programa;
    int erroLeituraArquivo = 0;
    int erroGravacaoArquivo = 0;

    inicializarPrograma(&programa);

    if (alocarMemoriaNotas(&programa, 10) == -1) {
        printf("Erro ao alocar memória.\n");
        return 1;
    }

    if (lerArquivo(&programa, NOME_ARQUIVO_PADRAO_NOTAS, NOME_ARQUIVO_PADRAO_NOTAS_COM_PROBLEMA) == -1) {
        erroLeituraArquivo = 1;
    }

    if (programa.quantidadeNotasCriadas == 0) {
        programa.notaCorrente = 0;
    } else if (programa.notaCorrente >= programa.quantidadeNotasCriadas) {
        programa.notaCorrente = programa.quantidadeNotasCriadas - 1;
    }

    t_inicia();

    if (procurarUltimaNotaVisivel(&programa) == 0) {
        posicionarCursorNaNotaCorrente(&programa);
    } else {
        atualizarNotaCorrentePeloCursor(&programa);
    }

    while (programa.estado != ESTADO_SAIR) {
        switch (programa.estado) {
        case ESTADO_PRINCIPAL:
            modoPrincipal(&programa);
            break;

        case ESTADO_EDICAO_TEXTO:
            modoEdicaoTexto(&programa);
            break;

        case ESTADO_EDICAO_ETIQUETA:
            modoEdicaoEtiqueta(&programa);
            break;

        case ESTADO_EDICAO_COR:
            modoEdicaoCor(&programa);
            break;

        case ESTADO_EDICAO_BUSCA_TEXTO:
            modoEdicaoBuscaTexto(&programa);
            break;

        case ESTADO_EDICAO_BUSCA_ETIQUETA:
            modoEdicaoBuscaEtiqueta(&programa);
            break;

        default:
            programa.estado = ESTADO_SAIR;
            break;
        }
    }

    t_fim();

    if (gravarArquivo(&programa, NOME_ARQUIVO_PADRAO_NOTAS) == -1) {
        erroGravacaoArquivo = 1;
    }

    if (erroLeituraArquivo) {
        printf("Arquivo de notas não encontrado. O programa iniciou com vetor vazio.\n");
    }

    if (erroGravacaoArquivo) {
        printf("Erro ao gravar arquivo.\n");
    }

    free(programa.notas);

    return 0;
}