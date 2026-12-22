# Keygame — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 334 da frente ZX 81 - MC 1000. A tela pede uma
tecla e o teclado desenhado espera: ache a tecla certa
antes de o relógio — e o vírus que cruza o topo — acabar
com o seu tempo, e suba de iniciante a mestre do teclado.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Kid”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Keygame**, de **Joseph J. Charles**, type-in
  **ZX81/TS1000** (8K ROM, 16K RAM) na revista ***SYNC***,
  vol. 2, nº 6, **novembro/dezembro de 1982**, **p. 114**,
  artigo “A Keyboard Learning Game”;
- o corpo da edição confere a mecânica: achar a tecla
  pedida antes do tempo acabar, com cinco níveis de
  habilidade (beginner, trainee, pro, expert, master) e
  conjuntos crescentes de teclas — simples, com shift,
  palavras-chave como PRINT/IF/SAVE, funções e gráficos —,
  handicap de 0 a 40 pontos conforme o nível, pontos pelo
  nível da tecla (1 a 5), multa dobrada no erro, promoção
  automática aos 150 pontos e rebaixamento se o placar
  cair abaixo de 1.

Anti-duplicado: slug `keygame`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. **Keyboard** e **Keys to Gondrun** já
convertidos são outros títulos, de outras fontes.
Candidatos descartados: **Number Nine**, da seção Just
for Fun da mesma edição da SYNC, reivindicado por outro
conversor da sequência 334; e **Stopwatch**, de Sinclair
Programs de maio/junho de 1982, que no corpo da edição é
ZX80. A pasta reservada `cogitado-goat-kid/` foi renomeada
para `keygame/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra um **teclado de 4 fileiras de 10 teclas**
  (`1234567890`, `QWERTYUIOP`, `ASDFGHJKL:`, `ZXCVBNM-./`)
  e o pedido embaixo (“TECLA: O” ou “DIGITE: PRINT”).
  No teclado, **aperte a tecla física pedida**; no
  joystick 1, **mova o cursor sobre o teclado da tela**
  com as direções e confirme com **fogo**.
- **Nível fácil:** só letras (sem o Q, que é o “baixo” do
  joystick 1 e fica inerte), 15 s por tecla.
  **Normal:** números e sinais (`0-9 : - . /`), 12 s.
  **Difícil:** digitar a **palavra-chave toda** (PRINT,
  INPUT, GOTO, NEXT, STOP, SAVE, LOAD, LIST, READ, DATA),
  letra a letra, em 25 s; letra errada custa 3 s, sem
  perder vida.
- Acertar vale **10/25/50 conforme o nível, mais os
  segundos restantes** (cada letra certa da palavra vale
  5); errar a tecla ou deixar o tempo acabar custa uma
  vida e mostra qual era (“ERA …”).
- O **rank** sobe a cada 2 acertos — INICIANTE,
  TREINANDO, PRO, ESPECIALISTA, MESTRE —, os cinco níveis
  do original.
- O **vírus** cruza o topo de tempos em tempos (aviso
  “VIRUS VEM!”); se chegar ao fim antes da sua resposta,
  rouba **3 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte, pois é o “baixo” do
  joystick 1 — por isso nunca é pedida.
- O placar mostra pontos, acertos/cota e vidas, o nível, o
  tempo e o rank (“RANK INICIANTE”).

## Adaptações declaradas

- Do original vêm achar a tecla pedida contra o relógio,
  os cinco degraus de habilidade com conjuntos crescentes
  (teclas simples → palavras-chave) e pontos conforme a
  dificuldade da tecla. O handicap, a promoção aos 150 e
  o rebaixamento viraram o rank que sobe a cada 2
  acertos; as teclas com shift, funções e gráficos do
  ZX81 viraram números/sinais (normal) e digitar a
  palavra-chave inteira letra a letra (difícil), pois o
  MC-1000 não tem as teclas de palavra única do ZX81.
- O teclado desenhado na tela, o cursor do joystick sobre
  ele, o vírus que rouba tempo, o relógio por pedido,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (tecla física ou joystick 1 com
  cursor; Q inerte).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/keygame.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `keygame.wav` / `keygame.cas` | `keygame-basic.wav` / `keygame-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `keygame-mono.wav` / `keygame-mono.cas` | `keygame-mono-basic.wav` / `keygame-mono-basic.cas` |
| SG6 em blocos | `keygame-sg6.wav` / `keygame-sg6.cas` | `keygame-sg6-basic.wav` / `keygame-sg6-basic.cas` |

Na CG6, fundo azul, teclas amarelas com letras azuis,
cursor e pedidos vermelhos, base verde. Na RG6, teclas
pretas com letras brancas sobre fundo branco e cursor
invertido. Na SG6, o teclado e o placar vão em blocos
sobre fundo preto, com o cursor em vermelho.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura — é ela que lê
  qualquer tecla física pedida.
- Desenho incremental: só as células alteradas da cena
  20×10 e o teclado quando o cursor, o acerto ou o vírus
  (SG6) mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `keygame` | `$361F` |
| `keygame-basic` | `$37FD` |
| `keygame-mono` | `$362F` |
| `keygame-mono-basic` | `$380D` |
| `keygame-sg6` | `$3586` |
| `keygame-sg6-basic` | `$3764` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/tecla alvo, espera o vírus cruzar e roubar
  tempo, acerta e erra de propósito pela tecla física,
  fecha a cota de 6 acertos pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível normal
  (número/sinal), nível difícil (letra errada e palavra
  completa) e derrota pelo joystick 1 com cursor no
  teclado da tela:
  - CG6: **110/110**;
  - RG6: **111/111** (checagem extra preto sobre branco);
  - SG6: **110/110**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
