# Do Not Pass Go — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 126 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Candy Land → Do Not Pass Go

**Candy Land não tem edição ZX81/TS 1000 confirmada.**
Nas buscas públicas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff), Candy Land só
consta como o jogo de tabuleiro infantil de 1949 e
versões de outras plataformas — nenhum título ZX81/
TS 1000 com esse nome. Sem confirmação de edição
ZX81, troquei pelo clássico confirmado abaixo e
renomeei a pasta reservada `candy-land/` para
`do-not-pass-go/`.

## Confirmação da edição ZX81

**Do Not Pass Go**, da **Work Force**, é o jogo de
tabuleiro de compra de imóveis do ZX81 de 1982/83:
anúncios de época oferecem a versão ZX81 (a versão
ZX Spectrum veio depois, anunciada como novidade) e
o zx81stuff guarda o inlay da fita ZX81. As descrições
públicas falam em até seis jogadores, com o micro
fazendo dados, tabuleiro, aluguel, banco e regras.
O slug `do-not-pass-go` não constava do catálogo, do
repo nem das pastas da sequência 126. A mecânica foi
recriada dessas descrições públicas — código, arte e
nomes de ruas novos, nada copiado do original.

## Como jogar

- No título: **A** jogadores (2/3/4, você contra
  1 a 3 CPUs), **Z** rodadas da partida
  (10/20/30/50), **2** nível da CPU
  (fácil/normal/forte/mestre), **H** ajuda.
- Comece com **M** (teclado) ou fogo/direção do
  joystick — quem começa escolhe o controle; não
  misture teclado e joystick na mesma partida.
- Na sua vez, role os dois dados e avance no
  tabuleiro de 24 casas. Passar pela partida paga
  200. Dados iguais jogam de novo.
- Casa livre à venda: **M** compra, **Z** recusa
  (joystick: fogo compra, baixo recusa). Casa de
  rival cobra aluguel de 1/5 do preço; dono do par
  do grupo cobra o dobro.
- Sorte/revés, imposto, feriado e prisão mexem no
  caixa e na posição; preso perde a próxima vez.
- Quem fica sem dinheiro faliu e sai (os imóveis
  voltam à venda). No fim das rodadas — ou sobrando
  um só — vence a maior fortuna (caixa + imóveis).
- **T** pausa (teclado), ENTER volta, **T** de novo
  volta ao título.

Controles: teclado **M** rola/compra, **Z** recusa,
**T** pausa. Joystick 1: fogo rola/compra e **Q** é
só o baixo do joystick e recusa a compra (no teclado
o Q é inerte).

## Adaptações declaradas

- Tabuleiro reduzido de 24 casas (14 imóveis) para
  caber na tela; você contra 1 a 3 CPUs em vez de
  até seis humanos, e a CPU decide compras conforme
  o nível (reserva de caixa menor nos níveis altos).
- Sem casas nem hotéis: o par do grupo dobra o
  aluguel. Prisão perde uma vez, sem fiança nem
  carta de saída. Sorte/revés tem 6 efeitos.
- Fim por rodadas (opção no título) ou falência,
  com maior fortuna vencendo; nomes de ruas
  inventados nesta conversão.
- Textos em pt-BR sem acentos (charset da máquina).

## Versões e fitas

Três versões, cada uma com fita principal
(gaming/`TLOAD`) e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB
(BSS_END conferido no `build.sh`):

| Versão | TLOAD | BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida | `do-not-pass-go.wav` | `do-not-pass-go-basic.wav` | $3483 / $3661 |
| RG6 monocromática fiel (preto sobre branco) | `do-not-pass-go-mono.wav` | `do-not-pass-go-mono-basic.wav` | $34E2 / $36C0 |
| SG6 em blocos | `do-not-pass-go-sg6.wav` | `do-not-pass-go-sg6-basic.wav` | $35E8 / $37C6 |

Carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt BASIC, monte e rebobine a fita no
gerenciador de arquivos, digite `TLOAD` e dê Play no
controle da fita. Reserva: monte o `-basic.wav`, digite
`LOAD`, Play, depois `RUN` (rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker, teclado direto da matriz AY (reg7 reescrito a
cada varredura). Na SG6 a tela toda é em blocos (A/S
global na porta $80, sem mistura texto+blocos célula a
célula); placar e mensagens vão em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas 3 versões, com o venv
`~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **39/39 na CG6,
39/39 na RG6 e 39/39 na SG6**. O roteiro confere
título/opções/ajuda, início com 1500 para cada um,
dados sempre em 1–6, Q inerte no teclado e O inerte
no joystick, partidas completas sem pokes (2 e 4
jogadores, teclado e joystick) até o vencedor, com
consistência recalculada de caixa, posições, donos,
falidos sem imóveis e pontos = fortuna do jogador,
pausa e AY sem violação de direção. Os 6 previews
(`preview*.png`) saem do próprio smoke e foram
conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid/hardware
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/do-not-pass-go.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `do-not-pass-go*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
