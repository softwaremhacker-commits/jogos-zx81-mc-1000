# Keno — ZX81 → CCE MC-1000

Sequência 130 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era o **Cootie** (jogo de montar inseto
com dado), mas ele não tem edição ZX81/TS1000
confirmada: as buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) só encontram o
jogo físico de montar o inseto e o parente britânico
Beetle, também sem edição ZX81. Substituto: **Keno**,
do pacote *Casino* da Zemog Scientific para TS1000
(Slot Machine, Keno, Craps, Roulette e Baccarat, pelas
regras de Las Vegas, na lista do Timex/Sinclair
Computers); também constam o *Casino Keno* da Macshak
Software e o Keno do *Casino/Stockmarket* da Infinity
Research, ambos para TS1000. Slug `keno` conferido
livre no catálogo, no `repo/` e na sequência 130 antes
de fixar o substituto e de novo antes de escrever.
Mecânica clássica recriada de descrições públicas;
código, tabela de prêmios e arte próprios, sem ROM,
listagem ou arte copiados. Textos em pt-BR sem acentos.

## Como jogar

Marque números na cartela de 1 a 80 e sorteie: saem
20 números, um a um, e o prêmio depende de quantos
dos seus números saíram. Banca inicial de 100; a meta
é chegar a 500 antes de zerar. Depois do sorteio dá
para repetir com a mesma cartela, mudar a aposta ou
marcar uma cartela nova.

Tabela de prêmios (retorno total, em vezes a aposta),
desenho desta conversão:

- 1 número: 1 acerto paga 3x.
- 3 números: 2 acertos pagam 2x, 3 pagam 16x.
- 5 números: 3 acertos pagam 3x, 4 pagam 12x,
  5 pagam 100x.
- 10 números: 5 acertos pagam 2x, 6 pagam 5x,
  7 pagam 25x, 8 pagam 100x, 9 pagam 500x e
  10 pagam 2500x (prêmio limitado a 9000).

- Teclado: **O/P** e **A/Z** movem o cursor na
  cartela, **M** marca/desmarca, **ENTER** sorteia
  (com a cartela completa), **2** limpa a cartela,
  **T** pausa (ENTER volta, T no pause vai ao título),
  **H** ajuda no título. No resultado: **M** mesma
  cartela, **Z** muda a aposta, **2** cartela nova,
  **T** título.
- Joystick 1: **Y/1** e **I/Q** movem o cursor (Q é o
  baixo só do joystick e é inerte no teclado), **fogo**
  marca/desmarca e, com a cartela cheia, sorteia; no
  resultado, fogo repete com a mesma cartela. Não
  misture teclado e joystick na mesma partida — quem
  começa define o modo.
- Opções no título: **A** números na cartela
  (1/3/5/10), **Z** aposta (1/5/10/25), **2** sorteio
  rápido sim/não.

## Adaptações declaradas

As descrições públicas confirmam o Keno de cassino
nos pacotes TS1000 citados e a mecânica clássica
(marcar números de 1 a 80, sorteio de 20, prêmio
pelos acertos); o resto é desenho desta conversão:
cartela de 1/3/5/10 números, apostas de 1/5/10/25,
banca de 100 com meta de 500, tabela de prêmios
própria com teto, sorteio animado número a número e
repetição com a mesma cartela. Na SG6 a grade é 8x10
em blocos (célula 8x3 alinhada aos bytes do modo,
dígitos próprios 3x3, estado pelo fundo da célula:
azul marcado, vermelho sorteado, verde acerto,
amarelo cursor); nas outras versões a grade é 10x8.
Nenhum dado dos programas originais foi usado.

## Versões e fitas

3 versões × 2 cargas = 6 builds, 12 fitas WAV/CAS:

- CG6 colorida (fundo azul, números amarelos, marcado
  verde, sorteado vermelho, acerto amarelo):
  `keno` (gaming/`TLOAD`) e `keno-basic` (reserva
  BASIC `LOAD`+`RUN`).
- RG6 fiel monocromática (preta sobre branco; marcado
  sublinhado, sorteado invertido, acerto emoldurado):
  `keno-mono` e `keno-mono-basic`.
- SG6 em blocos (tela toda em blocos, placar em letras
  de bloco): `keno-sg6` e `keno-sg6-basic`.

Cada build tem `.bin`/`.map` ao lado das fitas. BSS_END
abaixo de $4000 (cabe em 16 KB) nos 6: CG6 $28DA,
CG6-basic $2AB8, RG6 $2A66, RG6-basic $2C44, SG6
$2B0D, SG6-basic $2CEB. `./build.sh` recompila tudo e
confere.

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
`tests/smoke_z80.py <binário>` — **51/51 na CG6,
51/51 na RG6 e 51/51 na SG6**. O roteiro confere
título/opções/ajuda, início por teclado e joystick,
Q inerte no teclado e O inerte no joystick, cursor
nos dois eixos, sorteio incompleto e sexto número
recusados, pausa, sorteio completo de 20 números com
débito da aposta, prêmio conferido contra a tabela,
banca e recorde coerentes, rodada seguinte mantendo a
cartela, limpar a cartela, segundo sorteio e, no
joystick, fogo marcando e sorteando com a cartela
cheia, além de AY sem violação de direção. Os 6
previews (`preview*.png`) saem do próprio smoke e
foram conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid real são
teste de Marcelo. A SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6.

## Arquivos

- `src/keno.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `keno*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
