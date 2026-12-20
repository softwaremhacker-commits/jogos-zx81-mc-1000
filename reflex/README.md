# Reflex — ZX 81 para MC-1000 (sequência 207)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Ashputtel**, conto dos
Grimm (variante de Cinderela). Não foi localizada edição ZX81/TS1000
confirmada com esse título, então ele foi substituído por um type-in
ZX81 confirmado e ainda não convertido: **Reflex**, de **Jeffry
Rosenthal** (Ontário, Canadá), programa para o ZX81 de 1K publicado
na seção de iniciantes da revista **Sinclair Programs, dezembro de
1983, p. 19**. O slug `reflex` foi conferido livre no catálogo, no
`repo/` e nas sequências, e a pasta reservada `ashputtel/` foi
renomeada para `reflex/`.

Nenhuma ROM, código, arte ou listagem original foi copiada. A
mecânica foi recriada a partir da descrição pública do programa —
testar o tempo de reação apertando uma tecla assim que a tela
escurece, com penalidade por antecipar e registro de tempo, média e
tentativas — com as adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

Espere a lâmpada acender (a espera é aleatória) e reaja o mais
rápido possível:

- **M** no teclado, ou **fogo** do joystick 1, reage ao sinal.
- Apertar **antes** de acender custa **50 pontos** e a espera
  recomeça (a penalidade de cinco pontos do original, na escala
  deste jogo).
- Demorar além da janela perde **uma vida**; são 3 vidas.
- Acerto rende pontos pela rapidez (até cerca de 120, mínimo 10) e
  o tempo da reação, em quadros, fica no placar.
- **Cota:** 8 ou 12 acertos vencem a partida, com bônus de 100
  pontos por vida restante e 150 se a média de reação ficar em até
  15 quadros. A tela final mostra acertos, média e recorde.
- **A** no título muda o nível (fácil/normal/difícil: janela de
  reação de 75/55/38 quadros e espera mais curta no difícil).
- **B** no título muda a cota (8 ou 12).
- **H** abre a ajuda; **ENTER** volta.
- Quem começa escolhe o controle: **ENTER** joga no teclado, **fogo
  ou direção** do joystick 1 joga no joystick. Não misture os dois
  durante a partida. **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- **ESPAÇO** pausa; na pausa, **ENTER** volta, **R** recomeça e
  **T** volta ao título.

## Versões e fitas

Mesmo fonte C (`src/reflex.c`) em três versões, cada uma com a fita
principal de modo de jogo (TLOAD) e a reserva BASIC (`LOAD` + `RUN`):

| Versão | Principal (gaming/TLOAD) | Reserva BASIC |
|---|---|---|
| CG6 colorida | `reflex.wav` / `reflex.cas` | `reflex-basic.wav` / `reflex-basic.cas` |
| RG6 fiel monocromática (preto sobre branco, `-DMONO`) | `reflex-mono.wav` / `reflex-mono.cas` | `reflex-mono-basic.wav` / `reflex-mono-basic.cas` |
| SG6 em blocos (`-DSG6`) | `reflex-sg6.wav` / `reflex-sg6.cas` | `reflex-sg6-basic.wav` / `reflex-sg6-basic.cas` |

São 6 builds e 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.
Recompilar com `./build.sh` (z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`); o script confere BSS_END < $4000
(16 KB) nos seis builds:

| Build | BSS_END |
|---|---|
| `reflex` | $2626 |
| `reflex-basic` | $2804 |
| `reflex-mono` | $2649 |
| `reflex-mono-basic` | $2827 |
| `reflex-sg6` | $26A1 |
| `reflex-sg6-basic` | $287F |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito e desenho incremental,
sem redesenhar a cena toda a cada quadro.

A SG6 é tela cheia em blocos no MC-1000 (pino A/S global na porta
$80): não mistura texto com blocos célula a célula, então placar e
mensagens são desenhados em blocos. A versão SG6 não tem teste em
hardware e o EMU1000 não renderiza SG6; a conferência dela é pelo
smoke emulado. No MAME4droid, usar a fita principal com TLOAD ou a
reserva com `LOAD` + `RUN`.

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões:
opções A/B, ajuda, Q inerte, antecipação com -50, piloto reagindo
ao sinal até completar a cota, timeout perdendo vida até a derrota,
pausa (ENTER volta, R recomeça, T título), cota 12 e joystick
(inclusive o "baixo" em Q). A RG6 tem checagem extra de preto sobre
branco.

- CG6: **61/61**
- RG6: **62/62**
- SG6: **61/61**

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
(jogo, lâmpada acesa) e `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png` (título). O smoke
é emulação própria, não substitui o teste no MAME4droid nem em
hardware.

## Arquivos

- `src/reflex.c` — fonte único das três versões.
- `build.sh` — recompila os 6 builds e confere o BSS.
- `tests/smoke_z80.py` — smoke sem pokes.
- Fitas WAV/CAS, `.bin` e `.map` dos 6 builds.
- 6 previews PNG (jogo e título nas três versões).
