# Paint-Maze — ZX 81 para MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Limbo** (brincadeira de passar sob a barra).
Nas buscas em NVG/WOS, Sinclair Library, Timex/Sinclair
Computers e zx81stuff nao apareceu edicao ZX81/TS1000 de
Limbo — so a brincadeira e jogos modernos homonimos. Por
isso houve troca para um classico ZX81 confirmado e ainda
nao convertido: **Paint-Maze**, da Mikro-Gen, para ZX81
16K (registro na Sinclair Library; fita listada no
zx81stuff). O slug `paint-maze` foi conferido livre no
catalogo, no `repo/` e nas pastas da sequencia 133 antes
de fixar o substituto e de novo antes de escrever.

Descricao publica da mecanica original nao foi localizada,
entao ela foi recriada a partir do titulo: pintar todo o
piso do labirinto com o pincel. Codigo, labirintos e arte
sao proprios; nada de ROM, codigo ou arte copiados.
Textos em pt-BR sem acentos.

## Como joga

- O pincel pinta cada casa do piso por onde passa. Pinte
  100% do piso antes de o tempo acabar.
- O borrao persegue o pincel, apaga a tinta das casas por
  onde passa e, se pegar o pincel, custa uma vida (3
  vidas; o pincel volta ao inicio com alguns segundos de
  protecao).
- Titulo: `A` escolhe o labirinto (1 a 3), `Z` o nivel
  (tempo de 240, 180 ou 130 segundos e borrao mais
  rapido), `2` liga/desliga o borrao, `H` ajuda, `M`
  joga no teclado e o fogo do joystick joga no joystick.
- Teclado: `O`/`P`/`A`/`Z` move (segurar anda), `M`
  recomeca, `T` pausa (ENTER volta, `T` de novo titulo).
- Joystick 1: `Y`/`1`/`I`/`Q` move (`Q` = baixo so no
  joystick), fogo recomeca. Nao misture teclado e
  joystick na mesma partida: quem comeca define o modo.
- Placar: 10 pontos por casa pintada, 500 por labirinto
  completo.

Adaptacoes declaradas: 3 labirintos proprios de 16x9,
borrao perseguidor que apaga tinta, vidas, tempo limite
por nivel e opcoes no titulo sao recriacao desta conversao,
nao descricao confirmada do original.

## Versoes e fitas

Tres versoes, cada uma com fita principal de modo de jogo
(`TLOAD`) e reserva BASIC (`LOAD` + `RUN`) — 6 builds,
12 fitas WAV/CAS:

| Versao | TLOAD | LOAD+RUN | BSS_END |
|---|---|---|---|
| CG6 colorida | `paint-maze` | `paint-maze-basic` | $2BED / $2DCB |
| RG6 fiel mono | `paint-maze-mono` | `paint-maze-mono-basic` | $2CD5 / $2EB3 |
| SG6 blocos | `paint-maze-sg6` | `paint-maze-sg6-basic` | $2D41 / $2F1F |

Todos com BSS_END < $4000 (cabem em 16 KB). A RG6 e
preta sobre branco, como no ZX81. A SG6 e tela toda em
blocos (no MC-1000 o SG4/SG6 e global pela porta $80,
sem mistura de texto e blocos celula a celula; o placar
vai em blocos/HUD).

Para carregar: copie o WAV para a pasta das ROMs, inicie
a maquina vazia ate o prompt do BASIC, monte e rebobine
a fita, digite `TLOAD` e aperte Play. Se nao carregar,
use a fita `-basic` correspondente com `LOAD`, Play e
depois `RUN` (rebobine antes de tentar de novo).

## Previews

`preview.png`, `preview-mono.png`, `preview-sg6.png` e
os tres `preview-title*.png`, gerados pelo smoke e
conferidos visualmente (a mono, pretas sobre branco).

## Smoke

`tests/smoke_z80.py <binario>` — **34/34 na CG6, 34/34
na RG6 e 34/34 na SG6**, sem pokes: opcoes do titulo,
ajuda, inicio, parede, pausa, pintura andando, percurso
completo do labirinto 1 ate pintar tudo e vencer (com o
borrao desligado), recomeco, volta ao titulo, joystick
com borrao ligado se movendo e matriz AY sem violacao
de direcao (reg7 reescrito a cada leitura).

O smoke nao prova carga de fita, cores exatas, ritmo nem
teclado/joystick no MAME4droid real — isso e teste de
Marcelo no aparelho. A SG6 nao tem hardware de
referencia aqui e o EMU1000 nao renderiza SG6.

## Arquivos

- `src/paint-maze.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere o BSS
- `tests/smoke_z80.py` — smoke test Z80
- fitas `.wav`/`.cas`, `.bin` e `.map` dos 6 builds
- 6 previews PNG

Nada foi publicado no GitHub; conversao apenas local.
