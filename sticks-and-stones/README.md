# Sticks and Stones — ZX 81 para MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Pick-Up Sticks** (jogo de varetas). Não foi encontrada
edição ZX81/TS1000 confirmada nas listas consultadas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff): é o jogo de mesa, sem
edição ZX81 confirmada. O substituto é **Sticks and Stones**, programa
ZX81 de 1K de Timothy Taylor publicado na *Sinclair Programs* de
novembro/dezembro de 1982 (também consta na Sinclair Library como
ZX81 16K). O slug `sticks-and-stones` estava livre no catálogo, no
repositório e na sequência 131, conferido antes de fixar o substituto
e de novo antes de escrever. A pasta reservada `pick-up-sticks/` foi
renomeada para `sticks-and-stones/`.

## Mecânica

Recriada da descrição pública da revista, sem código, arte ou texto
copiados: três varetas horizontais no meio da tela, cada uma com um
furo em posição própria. A pedra cai de uma coluna sorteada e só passa
por uma vareta se o furo estiver alinhado com ela; batendo na vareta,
a tentativa acaba. São 10 tentativas no padrão original (opção de 15
ou 20 no título) e placar ao fim: +10 por furo atravessado, +100 por
pedra que passa pelas três varetas. Passar em pelo menos metade das
pedras é vitória ("MAO FIRME!").

Adaptações declaradas: nível de velocidade da queda (A no título,
1–3, acelerando a cada três acertos), opção de 15/20 pedras (Z), som
ligável (2), ajuda (H), pausa (`:`), desistência (D) e modo joystick
1. As teclas originais do teclado foram mantidas: `1`/`0` movem a
vareta de cima, `Q`/`P` a do meio e `A`/`ENTER` a de baixo. No
joystick 1, cima/baixo escolhe a vareta (a escolhida fica amarela) e
esquerda/direita move; esquerda+direita juntas pausam. Não misture
teclado e joystick: quem começa com M/ENTER joga no teclado (aí o Q é
a vareta do meio) e quem começa com o fogo joga no joystick (aí o Q é
o "baixo" do joystick 1).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`) e
a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

- CG6 colorida: `sticks-and-stones` / `sticks-and-stones-basic`
- RG6 fiel monocromática (preto sobre branco, conferido nos previews):
  `sticks-and-stones-mono` / `sticks-and-stones-mono-basic`
- SG6 em blocos (tela toda em blocos; no MC-1000 o SG4/SG6 é global
  pela porta $80, sem mistura texto+blocos célula a célula; placar em
  blocos): `sticks-and-stones-sg6` / `sticks-and-stones-sg6-basic`

Cada build acompanha `.bin` e `.map`. BSS_END abaixo de $4000 (cabe
em 16 KB) nos seis: CG6 $2199, CG6-basic $2377, RG6 $21BD,
RG6-basic $239B, SG6 $2423, SG6-basic $2601.

`./build.sh` recompila tudo com o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere o limite de BSS.

## Teste

Smoke Z80 sem pokes (`tests/smoke_z80.py`, mesmo roteiro nas três
versões: opções do título, ajuda, as três varetas nos dois sentidos
com 1/0, Q/P e A/ENTER, alinhar os furos e a pedra passar pontuando,
pausa, desistência, fim das pedras e joystick com escolha de vareta e
pausa): **38/38 na CG6, 38/38 na RG6 e 38/38 na SG6**. Os 6 previews
PNG (jogo e título das três versões) foram conferidos visualmente.

O smoke não prova carga de fita, cores exatas, ritmo nem leitura de
teclado/joystick no MAME4droid real — isso é teste de Marcelo no
aparelho. A versão SG6 não foi testada em hardware e o EMU1000 não
renderiza SG6.

Nada foi publicado no GitHub; conversão local da sequência 131.
