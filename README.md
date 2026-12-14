# Gerenciador de notas em C

Mural de notas adesivas que roda no terminal. Cada nota tem um texto, uma etiqueta, uma cor e um retângulo com posição e tamanho na tela. Dá para criar, editar, mover, redimensionar, colorir, buscar e apagar notas, e tudo é salvo em um arquivo de texto.

Trabalho 3 da disciplina **ELC1065 – Laboratório de Programação I** da Universidade Federal de Santa Maria (UFSM), semestre 2026/1, ministrada pelo prof. Benhur Stein.

## Sobre o trabalho

A proposta, descrita no [enunciado do professor](https://github.com/BenhurUFSM/l126a/blob/main/Trabalhos/t3.md), era implementar, individualmente, um programa de gerenciamento de notas com estas regras:

- cada nota é um registro (`struct`), e o conjunto de notas fica em um vetor **alocado dinamicamente**, realocado conforme notas são criadas ou apagadas;
- a ordem das notas no vetor importa e pode ser alterada pelo usuário;
- as notas são lidas de um arquivo no início e gravadas de volta no fim, e linhas mal formatadas vão para um arquivo separado, sem interromper a leitura;
- o programa é **modal**: a cada momento ele está em um modo (navegação, edição de texto, de etiqueta, de cor ou busca), e o teclado faz coisas diferentes em cada um.

## Como usar

Ao abrir, o programa mostra o mural com as notas de `arquivoNotas.txt`. O cabeçalho mostra o total de notas, quantas estão visíveis com os filtros atuais, a posição do cursor e os dados da nota selecionada. A nota selecionada é a que está sob o cursor.

### Modo principal

| Tecla | Ação |
| ----- | ---- |
| `h` `j` `k` `l` ou setas | Move o cursor pela tela |
| `H` `J` `K` `L` ou `Shift`+setas | Move a nota selecionada |
| `Ctrl`+`h` `j` `k` `l` | Aumenta a nota para a esquerda, para baixo, para cima ou para a direita |
| `Ctrl`+`y` `u` `i` `o` | Diminui a nota |
| `n` | Cria uma nota nova na posição do cursor |
| `e` | Edita o texto da nota |
| `t` | Edita a etiqueta da nota |
| `c` | Edita a cor da nota |
| `i` / `f` | Leva a nota para o início ou o final do vetor, mudando a ordem em que as notas são desenhadas |
| `d` ou `Del` | Apaga a nota |
| `I` ou `Ins` | Recupera a última nota apagada |
| `b` / `B` | Filtra as notas por texto ou por etiqueta |
| `g` | Grava o arquivo sem sair |
| `q` | Sai e grava o arquivo |

### Modos de edição

- **Texto e etiqueta:** setas movem o cursor, `Backspace` e `Del` apagam, `Enter` confirma e `Esc` cancela. Na etiqueta, `Ctrl`+`T` aplica a mesma etiqueta a todas as notas visíveis.
- **Cor:** as setas para os lados escolhem o componente (vermelho, verde ou azul), as setas para cima e para baixo mudam o valor de 1 em 1 (com `Shift`, de 10 em 10), e também dá para digitar o valor direto. `Enter` aplica à nota e `Ctrl`+`T` aplica a todas as notas visíveis. O texto da nota muda entre claro e escuro automaticamente para manter o contraste.
- **Busca:** o filtro é aplicado enquanto se digita. Só as notas que combinam com a busca aparecem no mural.

## Formato do arquivo

Cada linha de `arquivoNotas.txt` é uma nota, com a etiqueta (3 letras maiúsculas ou dígitos), a cor RGB, o retângulo (x, y, largura e altura) e o texto entre aspas:

```
MER   140   230   140   74   1   26   9   "arroz feijao cafe leite pao"
```

O repositório já vem com algumas notas de exemplo. Linhas com erro de formatação, ou com texto maior que 200 caracteres, são copiadas para `arquivoNotasComProblema.txt`.

## Como compilar e executar

Requisitos: compilador C (`cc`, `gcc` ou `clang`), `make` e um terminal com suporte a cores de 24 bits (*true color*), como o terminal do VS Code, o iTerm2 ou a maioria dos terminais do Linux.

```sh
make          # compila e gera o executável notas
make run      # compila e executa
make debug    # compila com AddressSanitizer e UndefinedBehaviorSanitizer
make clean    # apaga o executável
```

> [!NOTE]
> Execute o programa de dentro da pasta do repositório. O arquivo de notas é lido e gravado na pasta atual.

## Estrutura do repositório

```
.
├── notas.c             # o programa: registros, arquivo, modos e desenho
├── tela.c / tela.h     # acesso ao terminal: modo cru, cores, cursor e teclas
├── arquivoNotas.txt    # notas de exemplo
└── Makefile
```

## Créditos

- Os arquivos `tela.c` e `tela.h`, que controlam o terminal, foram fornecidos pelo professor e estão no [repositório da disciplina](https://github.com/BenhurUFSM/l126a).
- O programa `notas.c` foi escrito por mim.

## Autor

Caetano Facco da Rosa
