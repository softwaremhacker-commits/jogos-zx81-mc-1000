# Fastlife — CCE MC-1000

**Troca declarada.** O jogo pedido era *Super
Mario Bros*, mas não se confirmou edição ZX81
dele nas descrições públicas: as edições Sinclair
encontradas são ZX Spectrum (*Mario Bros*, Ocean,
1987; *Super Mario Bros ZX*, Spectrum 128K, porte
de fã recente), sem ZX81. No lugar entrou
**Fastlife**, clássico com edição ZX81 confirmada
(Jeff Minter, 1981, na compilação DK'Tronics com
*Deflex* e *3D3D*; título perdido por décadas e
recuperado/descrito publicamente em 2025), a
versão rápida do *Life* de Conway. Não havia
pasta `fastlife` entre os 228 jogos já convertidos
(sequências 01–57) nem entre os outros da
sequência 58 no momento da reserva, conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 58 antes de codar — a pasta `fastlife`
foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — a grade, os
padrões e os sons são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 58 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

O *Life* de Conway: desenha-se uma colônia de
células e ela evolui geração a geração — célula
viva com **2 ou 3 vizinhos sobrevive**, célula
morta com **exatamente 3 vizinhos nasce**, as
demais morrem ou seguem mortas. O título já
mostra a colônia evoluindo sozinha. No editor,
o cursor pisca sobre a grade **32×16** (bordas
ligadas, como um toro: o que sai de um lado
entra do outro); dá para ligar/desligar células,
avançar **um passo** de cada vez ou deixar
evoluir sem parar, com contagem de **gerações,
população, nascimentos e mortes** e aviso de
colônia **extinta** ou **estável**. Quatro
padrões iniciais: planadores com piscador e
bloco, pulsar simplificado, sopa aleatória e
naves leves com planadores. Placar (gerações e
população) espelhado nas variáveis de placar do
modo de jogo.

Controles: **5/8** cursor esquerda/direita,
**6** desce, **7** sobe, **M**/espaço liga e
desliga a célula, **P** evolui/para, **B** um
passo, **A** limpa, **R** sopa nova, **D**
troca o padrão, **H** ajuda no título, **X**
volta ao título. No título, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick
começa no modo joystick — quem começa escolhe o
controle, sem misturar no meio (o **Q** é o
baixo do joystick 1). No joystick, direções
movem o cursor, **fogo** alterna a célula e
**fogo+baixo** evolui/para.

Adaptações declaradas desta conversão: grade
32×16 toroidal, editor com cursor, os quatro
padrões, passo manual, contadores e avisos de
extinção/estabilidade são próprios; as regras
de Conway e o tema são do original descrito.

## Versões e fitas

Três versões do mesmo fonte (`src/fastlife.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria,
matriz de teclado direta pelo AY com o
registrador 7 reescrito a cada varredura,
desenho incremental — só as células que mudam),
cada uma com a fita principal de modo de jogo
(**TLOAD**) e a alternativa BASIC (**LOAD** +
**RUN**), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem o
`--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `fastlife` — 10.461 bytes, BSS `$29DD` | `fastlife-basic` — 10.214 bytes, BSS `$2BBB` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `fastlife-mono` — 10.497 bytes, BSS `$2A01` | `fastlife-mono-basic` — 10.250 bytes, BSS `$2BDF` |
| blocos | SG6 64×48 (`$80=$60`) | `fastlife-sg6` — 10.109 bytes, BSS `$287D` | `fastlife-sg6-basic` — 9.862 bytes, BSS `$2A5B` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida as células são
verdes sobre azul, com textos amarelos e cursor
vermelho; na fiel tudo é preto sobre branco, no
espírito do ZX81. Na versão SG6 o pino A/S é
global — não há mistura de texto com blocos,
então os textos vão em letras de bloco e a
grade vai verde sobre preto. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da
versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play
na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com padrão 1 evoluindo sozinho, ajuda,
**D** girando os padrões 1–4, início pelo
teclado no editor (população 17), cursor com
**5/6/7/8**, **M** ligando e desligando célula,
**A** limpando, **B** passo com o piscador
girando (2 nascimentos, 2 mortes) e voltando,
bloco 2×2 detectado estável, célula sozinha
extinta, **R** sopa, **P** evoluindo com as
gerações avançando e parando, **D** trocando o
padrão no editor, **X** para o título e, em
seguida, o modo joystick (fogo começa e alterna
célula, direções movem o cursor, fogo+baixo
evolui e para). Resultado: **37/37 verificações
nas três versões**, sem violação de direção do
AY. Os previews (`preview*.png`, título e jogo
das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
