# Banner — ZX 81 para MC-1000 (sequência 230)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Hare and the Hounds**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo (e o jogo de tabuleiro medieval
da lebre e os cães), sem jogo ZX81 localizado
com esse nome.

Substituto: **Banner**, type-in para o ZX81 1K
em *Sinclair Programs*, outubro de 1984, seção
ZX-81 "3 into 1K" do sumário (autor e página
não localizados no texto OCR da edição;
Weather Forecast, da mesma seção, já foi
convertido como Weather Predictor). É o
utilitário de faixa na tradição dos programas
Banner do ZX81/TS1000, que imprimem a mensagem
em letras ampliadas em blocos.

O slug `banner` estava livre no catálogo, no
repositório e nas sequências (conferido antes
de fixar, slug com/sem hífen e a fonte revista
+ edição + seção). A pasta reservada
`the-hare-and-the-hounds/` foi renomeada para
`banner/` após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o utilitário de faixa vira
jogo de apanhar letras. Uma palavra de 5 letras
é sorteada (FESTA, PRAIA, LIVRO, CAMPO, NOITE,
VERAO, BANDA, LETRA, FAIXA, CORES, FOLIA ou
SAMBA) e aparece embaixo com a letra pedida
marcada; as letras caem do varão e o cesto
apanha, na ordem, as 5 da palavra — a pedida
cai em vermelho. Apanhar letra errada ou deixar
a pedida cair custa 6 de tempo; desviar da
errada vale 5. A rede larga alarga o cesto por
um tempo (3 por faixa). O tempo drena sem parar
(nível manda no ritmo e no tempo inicial) e
zerar custa uma das 3 vidas. Na metade da cota
a queda acelera e caem mais letras erradas.
Letra certa vale 25, faixa pronta 150, e ao
cumprir a cota há bônus de 100 por vida
restante e 2 por tempo restante.

- Cota de 6 ou 10 faixas.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P** movem o cesto, **M** abre a
  rede larga. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita movem o cesto,
  fogo abre a rede larga.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (faixa azul, pedida e cesto vermelhos, letras amarelas, fundo verde) | `banner.wav/.cas` | `banner-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `banner-mono.wav/.cas` | `banner-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `banner-sg6.wav/.cas` | `banner-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2C0C, CG6-BASIC
$2DEA, RG6 $2C2F, RG6-BASIC $2E0D, SG6 $2CD3,
SG6-BASIC $2EB1.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos, a cor é por byte (a cor de uma célula
pode tingir a vizinha do mesmo byte) e a letra
que cai se lê mais pela cor (pedida vermelha)
que pelo desenho do bloco.

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, cesto para os dois lados,
rede larga com M, piloto que persegue a letra
pedida mais baixa até cumprir a cota de 6,
metade da cota, fugir da pedida até o tempo
zerar as 3 vidas no difícil, pausa/recomeçar/
título, cota 10 e joystick (inclusive o "baixo"
em Q e cota completa pelo joystick). Tudo
verde: CG6 66/66, RG6 67/67 (checagem extra de
preto sobre branco), SG6 66/66. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/banner.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
