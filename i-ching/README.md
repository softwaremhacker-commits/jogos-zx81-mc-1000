# I Ching — CCE MC-1000

**Edição ZX81 confirmada, sem troca.** Anúncios
contemporâneos das fitas de Michael Orwin (*Sinclair
User* e *Sinclair Programs*, setembro a novembro de
1982, textos públicos no archive.org) listam *I Ching*
entre os programas BASIC de 1K da *Cassette One* para
ZX81. As regras são as tradicionais do método das três
moedas, confirmadas em descrições públicas do método.
Não havia pasta `i-ching` entre os jogos já convertidos
(sequências 01–35), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho, som ou texto de tradução foi
copiado: os nomes dos hexagramas são os tradicionais em
pinyin e as palavras-chave e os conselhos curtos foram
escritos para esta conversão.

Preparado por Marcelo Coelho Silva.

Sequência 36 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## A consulta

Pense numa pergunta. No título, **H** abre a ajuda,
**M**/espaço/ENTER começam pelo teclado e o **fogo** do
joystick começa no modo joystick — quem começa escolhe
o controle, sem misturar no meio (o **Q** é o baixo do
joystick 1).

São seis lançamentos de três moedas, um por linha do
hexagrama, **de baixo para cima**. **M** ou o fogo
lançam as moedas na tela (cara vale 3, coroa vale 2);
no teclado, as teclas **6**, **7**, **8** e **9** também
registram a soma de moedas reais jogadas por você. A
soma define a linha:

- **6** — yin velho, linha partida **móvel** (vermelha);
- **7** — yang jovem, linha inteira estável;
- **8** — yin jovem, linha partida estável;
- **9** — yang velho, linha inteira **móvel** (vermelha).

Completadas as seis linhas, a leitura mostra o
hexagrama principal (número na ordem do Rei Wen, nome,
palavra-chave e um conselho curto), as linhas móveis e,
havendo linhas móveis, o hexagrama transformado — elas
se invertem e indicam para onde a situação tende. Sem
linhas móveis, a leitura é única e mostra os dois
trigramas. Na leitura, as **setas** (teclado 5/6/7/8 ou
direções do joystick) consultam livremente os 64
hexagramas (±1 e ±8, com volta nas pontas), **ENTER**
retorna à leitura, **M**/fogo fazem nova consulta e
**X** volta ao título. **ENTER** pausa durante o
lançamento. O total de consultas da sessão fica
espelhado nas variáveis de placar do modo de jogo.

Adaptações declaradas desta conversão: o original era
um programa BASIC de 1K de uma fita de coletânea, do
qual só o título e o tema constam das descrições
públicas; esta versão recria o método tradicional
completo das três moedas (probabilidades 1/8, 3/8, 3/8,
1/8), com os 64 hexagramas, linhas móveis, hexagrama
transformado, consulta livre aos 64 e entrada manual
das somas. Não há textos clássicos de julgamento ou de
linhas: cada hexagrama traz só nome, palavra-chave e um
conselho curto original, para reflexão — não é
previsão nem orientação médica, financeira ou jurídica.

## Versões e fitas

Três versões do mesmo fonte (`src/i-ching.c`, z88dk
`+mc1000`, modo de jogo, IRQ própria, matriz de teclado
direta pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a alternativa
BASIC (**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `i-ching` — 12.538 bytes, BSS `$31FA` | `i-ching-basic` — 12.291 bytes, BSS `$33D8` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `i-ching-mono` — 12.560 bytes, BSS `$3210` | `i-ching-mono-basic` — 12.313 bytes, BSS `$33EE` |
| blocos | SG6 64×48 (`$80=$60`) | `i-ching-sg6` — 12.767 bytes, BSS `$32DF` | `i-ching-sg6-basic` — 12.520 bytes, BSS `$34BD` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
SG6 o pino A/S é global — não há mistura de texto com
blocos, então os textos vão em letras de bloco (conselho
truncado em 15 caracteres e um aviso a menos na tela de
leitura); o EMU1000 não renderiza SG6. Para carregar:
monte o WAV da versão escolhida, rebobine, digite
`TLOAD` (ou `LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título, ajuda,
início pelo teclado, pausa com ENTER, somas digitadas
9-7-7-8-8-8 gerando o hexagrama 11 (Tai) com a linha 1
móvel tendendo ao 46 (Sheng), consulta aos 64 com as
setas (±1/±8) e retorno com ENTER, nova consulta
lançando as moedas com M, X para o título e, em
seguida, o modo joystick (fogo começa e lança as seis
linhas, direções consultam, Q desce −8). Resultado:
**28/28 verificações nas três versões**, sem violação
de direção do AY. Os previews (`preview*.png`, título e
leitura das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
