# ZX81 Graphics and Symbols — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 405 da frente ZX 81 - MC 1000. No quadro,
uma pergunta sobre os símbolos do teclado do ZX81:
o símbolo gráfico da tecla T se escreve como no
livro? GR T, INV T ou SH T? O jogador escolhe o
cartão certo entre quatro, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cooks
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um capítulo ZX81
confirmado ainda não convertido:

- **ZX81 Graphics and Symbols**, capítulo de
  **Making the Most of Your ZX81**, de **Tim
  Hartnell** (Reston, **1981**), página **2**;
- sumário e corpo da edição conferem: os símbolos
  gráficos ficam nas teclas 1–8, Q–Y e A–H, são
  obtidos com a tecla GRAPHICS (shift 9) e a tecla
  com SHIFT; o livro escreve “graphic T” para o
  símbolo da tecla T, distingue inverso (letra
  branca em fundo preto) de gráfico, escreve
  “shift Q” para o símbolo de aspas da tecla Q,
  sublinha o espaço inverso e escreve repetições
  como “five graphic A”.

Anti-duplicado: slug `zx81-graphics-and-symbols`,
título e fonte livro+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres (outros
capítulos do mesmo livro e outros títulos com
“Graphics” já convertidos são programas distintos,
de outras fontes/páginas). As irmãs da 405
(cogitados The Waiters Apprentice, The Postmans
Apprentice e The Barbers Apprentice and the Rat)
reivindicam em paralelo, sem colisão com este
substituto. A pasta reservada
`cogitado-cooks-apprentice-rat/` foi renomeada para
`zx81-graphics-and-symbols/` só após confirmar que
o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  capítulo, em ciclo, com a pergunta no quadro
  (linhas 10–40): **gráfico** (como se escreve o
  símbolo da tecla T), **GRAPHICS** (shift mais que
  número), **inverso** (letra branca em fundo
  preto), **aspas** (símbolo da tecla Q), **espaço**
  inverso sublinhado, **repetido** (cinco vezes o
  símbolo A) e **teclas** (números com símbolo
  gráfico, de 1 a 8).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas e distratores de erro
  comum (confundir gráfico com inverso ou com
  shift); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas espaço e teclas. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo explicativo sobre os
  símbolos gráficos e inversos do ZX81; virou
  partida solo curta: quiz de 4 cartões sobre os
  fatos do capítulo, 7 temas girando, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema — gráfico × inverso × shift — e o espírito
  de quadro de aula.
- As respostas foram abreviadas para caber nos
  cartões (`GR T`, `INV T`, `SH T`, `5 GR`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/zx81-graphics-and-symbols.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx81-graphics-and-symbols.wav` / `.cas` | `zx81-graphics-and-symbols-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx81-graphics-and-symbols-mono.wav` / `.cas` | `zx81-graphics-and-symbols-mono-basic.wav` / `.cas` |
| SG6 em blocos | `zx81-graphics-and-symbols-sg6.wav` / `.cas` | `zx81-graphics-and-symbols-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `zx81-graphics-and-symbols` | `$2FC4` |
| `zx81-graphics-and-symbols-basic` | `$31A2` |
| `zx81-graphics-and-symbols-mono` | `$2FE7` |
| `zx81-graphics-and-symbols-mono-basic` | `$31C5` |
| `zx81-graphics-and-symbols-sg6` | `$3168` |
| `zx81-graphics-and-symbols-sg6-basic` | `$3346` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e cartões, confere que o cartão certo
  é a resposta do capítulo, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
