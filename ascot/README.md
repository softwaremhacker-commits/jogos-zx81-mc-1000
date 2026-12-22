# Ascot - ZX 81 para MC-1000 (sequencia 612, fila A)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado reservado era "Blackhawkmen Apprentice Rat", sem edicao
ZX81/TS1000 confirmada nas buscas (nome gerado, nenhum jogo
localizado). Pela regra da frente, foi substituido por um type-in
ZX81 confirmado ainda nao convertido: **Ascot**, listagem para
ZX81 em *49 Explosive Games for the ZX81*, editado por Tim
Hartnell, Interface Publications, primeira impressao em dezembro
de 1981, paginas 107-108. O corpo da edicao foi conferido (nao so
o sumario): cinco cavalos minusculos, representados pelas letras
A a E, correm tela acima e depois abaixo; ao chegarem a linha de
chegada a exibicao congela por algum tempo, mostra os cavalos e
da pontos a cada cavaleiro pelo modo de correr, e uma nova
corrida comeca. Nao e jogo de Spectrum nem de ZX80.

Anti-duplicado: titulo, slug `ascot` e variantes com/sem hifen, e
fonte+edicao+pagina, conferidos em `CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`, no `repo/` e em
todas as pastas `sequencia-*/`, incluindo as pastas reservadas
das sequencias 611 e 612 antes e logo depois de renomear a pasta
reservada para o slug final, e de novo antes de finalizar. Slug
livre em todos esses lugares.

Nenhuma ROM, codigo, arte ou listagem foi copiado; a mecanica foi
recriada a partir do corpo da edicao, com adaptacoes declaradas:
pista horizontal da esquerda para a direita (em vez de subir e
descer a tela), o jogador escolhe o cavalo antes da largada e
chicoteia durante a corrida (recarga entre chicotadas; apos 20
chicotadas o cavalo cansa e o ritmo base cai pela metade), ritmo
dos rivais sorteado conforme o nivel, vitoria do cavalo escolhido
vale 100 pontos e conta para a cota, segundo lugar vale 40, fora
dos dois primeiros custa uma vida.

## Como jogar

- Titulo: **A** muda o nivel (facil/normal/dificil, ritmo dos
  rivais), **B** muda a cota (3 ou 5 vitorias), **H** mostra a
  ajuda, **ENTER** comeca pelo teclado e o **joystick 1** comeca
  pelo joystick. Quem comeca escolhe o controle; nao mistura
  durante a partida.
- **O/P** (ou esquerda/direita do joystick 1) escolhe o cavalo
  de A a E; **M** (ou fogo) larga a corrida e, durante ela,
  chicoteia o cavalo escolhido.
- Os cinco cavalos correm ate a meta (posicao 100). Primeiro
  lugar: +100 e uma vitoria na cota. Segundo: +40. Fora dos dois
  primeiros: perde uma vida (3 vidas no inicio).
- Na metade da cota ganha uma vida extra; ao cumprir a cota,
  bonus de 300 mais 100 por vida restante.
- **ESPACO** pausa; na pausa, **ENTER** volta, **R** recomeca e
  **T** volta ao titulo. A tecla **Q** e inerte no teclado (e o
  "baixo" do joystick 1).
- Textos em pt-BR sem acentos. Modo de jogo (gaming mode), IRQ
  propria, matriz de teclado direta via AY-3-8910 com o
  registrador 7 reescrito a cada varredura, desenho incremental
  (so o cavalo que mudou de posicao e redesenhado).

## Variantes e fitas

Mesmo fonte C (`src/ascot.c`) nas tres variantes, cada uma com a
fita principal de modo de jogo (TLOAD) e a reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin` e `.map` de
cada build. Cabe em 16 KB; o `build.sh` confere
`BSS_END < $4000` nos seis builds.

| Variante | TLOAD (gaming) | BASIC (LOAD+RUN) |
|---|---|---|
| CG6 colorida | `ascot.wav` / `ascot.cas` | `ascot-basic.wav` / `ascot-basic.cas` |
| RG6 fiel preto sobre branco (`-DMONO`) | `ascot-mono.wav` / `ascot-mono.cas` | `ascot-mono-basic.wav` / `ascot-mono-basic.cas` |
| SG6 em blocos (`-DSG6`) | `ascot-sg6.wav` / `ascot-sg6.cas` | `ascot-sg6-basic.wav` / `ascot-sg6-basic.cas` |

BSS_END dos builds: CG6 gaming `$2B02`, CG6 BASIC `$2CE0`, RG6
gaming `$2B22`, RG6 BASIC `$2D00`, SG6 gaming `$2B8B`, SG6 BASIC
`$2D69` - todos abaixo de `$4000`.

Previews conferidos visualmente: `preview.png`,
`preview-title.png` (CG6), `preview-mono.png`,
`preview-title-mono.png` (RG6 preto sobre branco),
`preview-sg6.png`, `preview-title-sg6.png` (SG6 em blocos, tela
cheia sem misturar texto e blocos celula a celula, placar tambem
em blocos).

## Testes

Smoke em `tests/smoke_z80.py`, sem pokes, com
`/tmp/z80venv/bin/python`: CG6 **84/84**, RG6 **85/85** (checagem
extra de preto sobre branco) e SG6 **84/84**, cobrindo titulo,
A/B/H, inicio por teclado, Q inerte, escolha do cavalo, corridas
ate a cota com metade/vida extra e bonus, pausa ENTER/R/T, cota
alternativa, inicio e corrida pelo joystick 1 (incluindo o baixo
do joystick), derrota e BSS.

Ressalvas: a variante SG6 e tela cheia em blocos, com placar em
blocos; no MAME4droid, usar o modo de jogo e a fita TLOAD da
variante desejada (a reserva BASIC e LOAD+RUN).

Preparado por Marcelo Coelho Silva.
