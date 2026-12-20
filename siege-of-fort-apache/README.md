# The Siege of Fort Apache — CCE MC-1000

**Troca declarada.** O jogo pedido era *Warcraft*,
mas não se confirmou edição ZX81 dele nas
descrições públicas: *Warcraft* é da Blizzard
(1994) e a edição Sinclair encontrada é um clone
ZX Spectrum 128K (1997), sem ZX81. No lugar entrou
**The Siege of Fort Apache**, clássico com edição
ZX81 confirmada (Contrast Software, 1984, ZX81 de
16K; resenha na *Sinclair User* 23, fev/1984):
estratégia de sítio em que o general comanda
**300 homens** contra um forte, alocando a tropa
a cada dia e escolhendo o plano de ataque, no
mesmo tema de guerra/estratégia do pedido. Não
havia pasta `siege-of-fort-apache` entre os 240
jogos já convertidos (sequências 01–60) nem entre
os outros da sequência 61 no momento da reserva,
conferido em `jogos-zx81-mc1000-github/repo/` e na
pasta da sequência 61 antes de codar — a pasta foi
reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou desenho
original foi copiado (o original tinha
apresentação simples, sem gráficos).

Preparado por Marcelo Coelho Silva.

Sequência 61 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

A cada **dia** você aloca os 300 homens, de 10 em
10, em seis tarefas — **construir** rampas,
escadas e aríetes (engenhos), guarnecer
**canhões**, recolher **munição**, buscar
**rações**, guardar o **acampamento** e
**ataque** — e escolhe o **plano**: derrubar o
**portão**, escalar/derrubar o **muro** ou cavar
um **túnel** por baixo. Executar o dia dispara os
canhões contra o muro, resolve o ataque e traz o
relatório de **baixas** e de **rações roubadas**:
acampamento com menos de 40 homens convida uma
sortida dos defensores, e tropa mal alimentada
**deserta**. Suprimentos acumulam de um dia para
o outro. Tomar o forte (portão ou muro a zero, ou
túnel completo) vence; perder mais da metade dos
homens (restar 150 ou menos) perde. São **4
dificuldades** (**D** no título; força dos
defensores e baixas). Placar espelhado nas
variáveis de placar do modo de jogo.

Controles: **6/7** sobe/desce a seleção,
**5/8** tira/devolve 10 homens (ou troca o plano
na linha do plano), **M**/espaço executa o dia,
**P** pausa, **H** ajuda no título, **X** volta
ao título. No título, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no
modo joystick — quem começa escolhe o controle,
sem misturar no meio (o **Q** é o baixo do
joystick 1). No joystick, direções alocam,
**fogo** executa o dia e **fogo+baixo** pausa.

Adaptações declaradas desta conversão: alocação
em 6 tarefas de 10 em 10 homens mais a linha do
plano, números de dano/baixas/roubo/deserção,
muro 100, portão 80, túnel 100, rações e munição
iniciais e 4 dificuldades são próprios; o tema,
os 300 homens, as tarefas diárias, os três
planos, o relatório de baixas e rações roubadas,
a sortida contra acampamento fraco, a deserção
por fome e a derrota ao perder mais da metade da
tropa são do original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/siege-of-fort-apache.c`, z88dk `+mc1000`,
modo de jogo, IRQ própria, matriz de teclado
direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental — só o que
muda), cada uma com a fita principal de modo de
jogo (**TLOAD**) e a alternativa BASIC (**LOAD**
+ **RUN**), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem o
`--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `siege-of-fort-apache` — 10.103 bytes, BSS `$2877` | `siege-of-fort-apache-basic` — 9.856 bytes, BSS `$2A55` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `siege-of-fort-apache-mono` — 10.137 bytes, BSS `$2899` | `siege-of-fort-apache-mono-basic` — 9.890 bytes, BSS `$2A77` |
| blocos | SG6 64×48 (`$80=$60`) | `siege-of-fort-apache-sg6` — 9.569 bytes, BSS `$2661` | `siege-of-fort-apache-sg6-basic` — 9.322 bytes, BSS `$283F` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o forte é vermelho
com portão amarelo sobre céu azul e chão verde,
com tendas amarelas no acampamento; na fiel tudo
é preto sobre branco, no espírito do ZX81. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em
letras de bloco (tarefas abreviadas em duas
colunas) e a cena vai azul/amarela/vermelha sobre
preto. O EMU1000 não renderiza SG6. Para carregar:
monte o WAV da versão escolhida, rebobine, digite
`TLOAD` (ou `LOAD` e depois `RUN`, na fita BASIC)
e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título animado com 300 homens e alocação somando
300, ajuda, **D** girando as dificuldades 1–4,
início pelo teclado no dia 1, **5/8** tirando e
devolvendo homens sem passar do teto, **6/7**
movendo a seleção, plano girando
portão→muro→túnel, **M** executando o dia
(canhões derrubam o muro, ataque derruba o
portão, relatório de baixas, engenhos
construídos), sortida roubando rações do
acampamento sem guarda, deserção por fome, plano
túnel cavando, **P** pausa/retoma, derrubar o
portão tomando o forte, perder metade da tropa
perdendo o jogo, volta ao título e, em seguida, o
modo joystick (fogo começa e executa o dia,
direções alocam, fogo+baixo pausa/retoma).
Resultado: **41/41 verificações nas três
versões**, sem violação de direção do AY. Os
previews (`preview*.png`, título e jogo das três
versões) foram gerados pelo próprio smoke e
conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
