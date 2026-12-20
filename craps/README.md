# Craps — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 121 do conjunto **ZX 81 - MC 1000**.

## Confirmação da edição ZX81

**Craps** consta de **6 ZX81 Programs**, de
R. Howard, programa de 1K para ZX81/TS 1000,
conforme o arquivo Timex/Sinclair Computers
(a coletânea traz ainda Hangman, NIM, um
simulador de dados, prime generator e factor
extractor). Também há um Craps de Neil
Streeter no livro **Not Only 30 Programs for
the Sinclair ZX81 1K** (Melbourne House).
O slug `craps` não constava do
`CATALOGO-ZX81.md` nem do `repo/` do
conjunto (conferido antes da conversão).

Recriação original das regras clássicas do
craps de cassino a partir de descrições
públicas, sem ROM, código ou arte copiados.
Textos em pt-BR sem acentos (charset da
máquina).

## O jogo

Mesa de dados com aposta única **Pass** ou
**Don't Pass**, a dinheiro par:

- Lançamento de saída: **7 ou 11** — Pass
  ganha, Don't Pass perde; **2 ou 3** — Pass
  perde, Don't Pass ganha; **12** — Pass
  perde, Don't Pass **empata** (aposta
  devolvida).
- **4, 5, 6, 8, 9 ou 10** viram o **ponto**:
  role até repetir o ponto (Pass ganha) ou
  sair **7** (Pass perde); Don't Pass inverte.
- A aposta sai do saldo na saída e o prêmio
  devolve a aposta mais o valor par. Saldo
  abaixo de 5 encerra a sessão.

**Adaptações declaradas:** sem odds, sem
apostas laterais (field, hardways etc.) e
sem banca rotativa — uma aposta por rodada,
ajustável de 5 em 5 antes da saída, até o
saldo. No título: **A** escolhe o saldo
inicial (100/500/1000), **Z** a aposta base
(5/10/25), **2** alterna Pass/Don't Pass,
**H** abre a ajuda e **M** começa. **T**
pausa (ENTER volta, T de novo sai para o
título).

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado:** comece com **M** (ou espaço/
  ENTER). **O/P** reduz/aumenta a aposta
  (antes da saída), **M** rola os dados e
  avança após a rodada, **T** pausa. A tecla
  **Q** não é usada no teclado: ela é o
  "baixo" do joystick 1 na mesma linha da
  matriz.
- **Joystick 1:** comece com o **fogo** (ou
  qualquer direção). Esquerda/direita ajusta
  a aposta, fogo rola. No MAME4droid, a opção
  de mapeamento JOYSTICK A precisa estar
  ligada nas configurações da máquina para o
  joystick entrar na matriz.

A leitura é direta da matriz pelo AY-3-8910,
com o registrador de direção (reg 7) reescrito
a cada varredura. O desenho é incremental
(dados e linhas do placar que mudam), sem
flicker.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS,
tudo em 16 KB:

| Versão | Fita principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (feltro verde) | `craps.wav/.cas` | `craps-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `craps-mono.wav/.cas` | `craps-mono-basic.wav/.cas` |
| SG6 em blocos | `craps-sg6.wav/.cas` | `craps-sg6-basic.wav/.cas` |

Na SG6 a tela toda é de blocos (o A/S do
MC-1000 é global, pela porta $80 — não há
mistura de texto e blocos célula a célula):
mesa, dados, placar e mensagens vão em
blocos e letras de bloco, com os pips
alinhados às células 2×3 do modo.

Para carregar: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue a máquina
até o prompt do BASIC, monte e rebobine a fita
(File Manager → Cassette), digite `TLOAD`,
depois Play no Tape Control e aguarde — a tela
parada depois do `TLOAD`, antes do Play, é o
esperado. Reserva: monte o WAV `-basic`,
digite `LOAD`, Play, depois `RUN`; rebobine
antes de qualquer nova tentativa.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`, `-subtype=gaming` na
fita principal, `-DMONO`/`-DSG6` nas variantes)
e confere `BSS_END < $4000` em todos:
CG6 `$224B`, CG6-basic `$2429`, mono `$226C`,
mono-basic `$244A`, SG6 `$235D`,
SG6-basic `$253B`.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas 3 versões —
`tests/smoke_z80.py <binário>` com o venv
`~/workspace/.venvs/life-smoke`: **32/32 na
CG6, 32/32 na RG6 e 32/32 na SG6**. O roteiro
confere modo de vídeo, título e opções
(saldo/aposta/Pass-Don't Pass), ajuda, início
por teclado, Q inerte no teclado, ajuste de
aposta, várias rodadas validando dados de
1–6 e a soma, ponto estabelecido e resolvido
conforme as regras, saldo igual a
antes − aposta + prêmio a cada resolução,
vitórias+derrotas, recorde, pausa e volta, e
início por joystick com ajuste e fogo rolando
— além de BSS e da ausência de violação do
reg 7 do AY. Os 6 previews (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem do próprio smoke e foram
conferidos visualmente, inclusive o preto
sobre branco da RG6.

O que o smoke **não** prova: carga de fita
(WAV/CAS no MAME4droid ou hardware), cores
exatas, ritmo real e leitura de
teclado/joystick no aparelho — isso é teste de
Marcelo no MAME4droid/hardware. A SG6 não tem
teste em hardware e o EMU1000 não renderiza
SG6.
