# Sudoku — CCE MC-1000

**Edição ZX81 confirmada, sem troca.** Descrições
públicas registram *Super Sudoku '81* (2006, Simon
Holdsworth, ZX81 de 16K), programa completo de Sudoku
com as variantes 9×9 (blocos 3×3) e 6×6 (blocos 3×2),
geração de quebra-cabeças em vários níveis, conferência
da solução, dicas e instruções. As regras são as do
Sudoku: preencher a grade sem repetir dígito em nenhuma
linha, coluna ou bloco. Não havia pasta `sudoku` entre
os 144 jogos já convertidos (sequências 01–36),
conferido em `jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou texto original foi copiado.

Preparado por Marcelo Coelho Silva.

Sequência 37 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **S** alterna o tamanho (9×9 ou 6×6), **D**
alterna o nível (fácil, médio, difícil), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1). A grade mostrada no
título é a que será jogada. Pistas iniciais: 9×9 com
42/34/28 e 6×6 com 20/16/13, conforme o nível.

As **setas** do teclado (5/6/7/8, com volta nas pontas)
ou as direções do joystick movem o cursor. No teclado,
**ENTER** abre o modo de digitar (cursor muda de cor):
**1–9** preenchem a casa, **0** apaga e ENTER/M fecham
o modo. **M** (teclado) ou o **fogo** (joystick) giram
o dígito da casa, de vazio até o máximo da grade e de
volta a vazio. Pistas iniciais e casas de dica são
fixas. Dígito em conflito com linha, coluna ou bloco
aparece em vermelho (ponto vermelho na versão SG6).

**C** confere a grade e aponta quantas casas faltam ou
quantos conflitos há, **H** dá a dica da casa do cursor
(preenche o dígito certo e trava a casa), **N** gera um
novo quebra-cabeça do mesmo tamanho e nível, **espaço**
pausa e **X** volta ao título. Completar a grade sem
conflito vence automaticamente; na tela de vitória,
**M**/fogo geram outro quebra-cabeça e **X** volta ao
título. Movimentos, erros de conferência e dicas ficam
no placar da tela, e o total de vitórias da sessão é
espelhado nas variáveis de placar do modo de jogo.

Adaptações declaradas desta conversão: a geração parte
de uma grade-solução válida permutada (dígitos, faixas
e linhas/colunas dentro das faixas) e remove casas até
o número de pistas do nível, sem garantia de solução
única — por isso a conferência e a vitória são pelas
regras (grade cheia e sem conflito), e a dica revela o
dígito da solução gerada. Não há entrada manual de
quebra-cabeça de revista nem as mensagens de dica
lógica da edição ZX81. No joystick não há conferir,
dica nem novo jogo no meio da partida (só girar o
dígito e, na vitória, gerar outro), e tamanho/nível só
mudam pelo teclado no título.

## Versões e fitas

Três versões do mesmo fonte (`src/sudoku.c`, z88dk
`+mc1000`, modo de jogo, IRQ própria, matriz de teclado
direta pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a alternativa
BASIC (**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `sudoku` — 11.356 bytes, BSS `$2D5C` | `sudoku-basic` — 11.109 bytes, BSS `$2F3A` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `sudoku-mono` — 11.415 bytes, BSS `$2D97` | `sudoku-mono-basic` — 11.168 bytes, BSS `$2F75` |
| blocos | SG6 64×48 (`$80=$60`) | `sudoku-sg6` — 11.609 bytes, BSS `$2E59` | `sudoku-sg6-basic` — 11.362 bytes, BSS `$3037` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
fiel as pistas são sublinhadas e o cursor é a casa em
negativo. Na versão SG6 o pino A/S é global — não há
mistura de texto com blocos, então os textos vão em
letras de bloco e o HUD é reduzido (sem a linha de
movimentos/erros/dicas); os dígitos são amarelos em
glifo 3×4, com ponto verde nas casas do jogador, ponto
vermelho em conflito, barra azul no cursor (vermelha
digitando) e barras azuis separando os blocos de
colunas; o EMU1000 não renderiza SG6. Para carregar:
monte o WAV da versão escolhida, rebobine, digite
`TLOAD` (ou `LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título 9×9
médio com 34 pistas e solução gerada válida (linhas,
colunas e blocos conferidos), ajuda, **S** para 6×6 e
**D** para difícil e volta a 9×9 médio, pistas como
subconjunto da solução, início pelo teclado, pausa com
espaço, cursor até casa vazia, ENTER+dígito certo,
dígito errado, apagar com 0, **M** girando o dígito,
pista fixa protegida, dica com **H**, conferência
incompleta com **C**, vitória completando a grade,
novo quebra-cabeça com **M**, **X** para o título e, em
seguida, o modo joystick (fogo começa e gira o dígito,
direções movem o cursor, Q desce). Resultado:
**30/30 verificações nas três versões**, sem violação
de direção do AY. Os previews (`preview*.png`, título e
jogo das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
