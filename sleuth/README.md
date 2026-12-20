# Sleuth — ZX81 → CCE MC-1000

Sequência 129 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era o **KerPlunk** (jogo de varetas e
bolinhas), mas ele não tem edição ZX81/TS1000
confirmada: as buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) só encontram o
jogo de tabuleiro físico, sem versão para o ZX81.
Substituto: **Sleuth**, da JRS Software, na fita
*Games V (Family Games)* para ZX81 16K, junto de
Roulette — 1 a 6 detetives, 15 suspeitos, 16
perguntas-pista, cada suspeito só responde a certas
perguntas e mente em certas circunstâncias, uma só
acusação por jogador, para identificar o assassino do
clube Roxy. Slug `sleuth` conferido livre no catálogo,
no `repo/` e na sequência 129 antes de escrever e de
novo antes de fixar. Mecânica recriada dessa descrição
pública; código, nomes, traços e arte próprios, sem
ROM, listagem, perguntas ou arte copiados. Textos em
pt-BR sem acentos.

## Como jogar

Um dos 15 suspeitos é o culpado. Interrogue: escolha
um suspeito e uma das 16 perguntas sobre os traços do
culpado (é homem, usa óculos, manca...). Cada suspeito
só sabe responder a parte das perguntas — "NAO SEI"
não gasta pergunta. Quem responde diz a verdade,
**exceto o culpado, que mente sempre** (inclusive
sobre si mesmo). Repetir a mesma pergunta ao mesmo
suspeito é recusado. Quando souber, escolha "ACUSAR!"
na lista de perguntas e aponte o culpado: **uma só
acusação por jogador**. Acertar resolve o caso; errar
elimina o jogador. Se as perguntas acabarem, a
acusação é forçada. Pontos pela vitória e pelas
perguntas que sobrarem, com recorde na sessão.

- Teclado: **O/P** escolhe o suspeito, **A/Z** escolhe
  a pergunta, **M** pergunta/confirma a acusação,
  **ENTER** pausa (ENTER volta, T no pause vai ao
  título), **H** ajuda.
- Joystick 1: **Y/1** suspeito, **I/Q** pergunta
  (Q é o baixo só do joystick e é inerte no teclado),
  **fogo** pergunta/confirma. Não misture teclado e
  joystick na mesma partida — quem começa define o
  modo.
- Opções no título: **A** nível (fácil 36 / normal 28 /
  difícil 20 / mestre 14 perguntas), **Z** jogadores
  (1 ou 2, em turnos no mesmo teclado/joystick; quem
  erra a acusação sai e o outro continua), **2** dica
  (mostra quantos suspeitos ainda são possíveis diante
  das respostas, contando que o culpado mente).

## Adaptações declaradas

A descrição pública dá o esqueleto (15 suspeitos, 16
perguntas, respostas parciais, mentiras, uma acusação);
o resto é desenho desta conversão: os traços de cada
suspeito e as 16 perguntas são inventados aqui, a
regra de mentira foi fixada em "o culpado mente
sempre, os demais nunca", o limite de perguntas por
nível, 1–2 jogadores em vez de até 6, a contagem de
possíveis como dica opcional e a pontuação. Nenhum
dado do programa original foi usado.

## Versões e fitas

3 versões × 2 cargas = 6 builds, 12 fitas WAV/CAS:

- CG6 colorida (fundo azul-noite, nomes amarelos,
  seleção vermelha): `sleuth` (gaming/`TLOAD`) e
  `sleuth-basic` (reserva BASIC `LOAD`+`RUN`).
- RG6 fiel monocromática (preta sobre branco):
  `sleuth-mono` e `sleuth-mono-basic`.
- SG6 em blocos (tela toda em blocos, placar em letras
  de bloco): `sleuth-sg6` e `sleuth-sg6-basic`.

Cada build tem `.bin`/`.map` ao lado das fitas. BSS_END
abaixo de $4000 (cabe em 16 KB) nos 6: CG6 $2859,
CG6-basic $2A37, RG6 $2870, RG6-basic $2A4E, SG6 $29A3,
SG6-basic $2B81. `./build.sh` recompila tudo e confere.

Carga: copie o WAV para a pasta das ROMs, inicie no
BASIC, monte e rebobine a fita, digite `TLOAD` e dê
Play. Na reserva `-basic`: `LOAD`, Play, depois `RUN`
(rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker, teclado direto da matriz AY (reg7 reescrito a
cada varredura). Na SG6 a tela toda é em blocos (A/S
global na porta $80, sem mistura texto+blocos célula a
célula); placar e mensagens vão em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas 3 versões, com o venv
`~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **47/47 na CG6,
47/47 na RG6 e 47/47 na SG6**. O roteiro confere
título/opções/ajuda, início por teclado e joystick,
Q inerte no teclado e O inerte no joystick, cursor de
suspeito e de pergunta, pergunta respondida com
contagem de possíveis coerente, repetição recusada,
pausa, acusação certa com vitória e recorde, partida
de 2 jogadores com alternância de vez, acusação errada
eliminando e passando a vez, segundo jogador acusando
certo e AY sem violação de direção. Os 6 previews
(`preview*.png`) saem do próprio smoke e foram
conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid real são
teste de Marcelo. A SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6.

## Arquivos

- `src/sleuth.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `sleuth*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
