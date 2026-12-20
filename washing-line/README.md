# Washing Line — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 277 da frente ZX 81 - MC 1000. Pendure a roupa no
varal: escolha a peça do cesto, encha a corda até a meta sem
passar do limite de peso — e tire peça depressa quando o
pardal pousar somando peso.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Young Thief and
His Mother”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Washing Line**, de **Simon Williams**, type-in **ZX81**;
- revista ***Sinclair Programs***, edição de **fevereiro de
  1985**, página **65**;
- o índice de type-ins The Type Fantastic (seção ZX80/81)
  registra computador 81, gênero jogo, BASIC; o corpo da
  edição confere a mecânica: os itens pendurados no varal são
  pesados, um pardal pousa de vez em quando somando peso e
  quem faz a linha arrebentar perde.

Anti-duplicado: slug `washing-line`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por já convertidos sob outra grafia incluíram
Cover the Box (= Shut the Box), Slug Slithers, Oilrig, Ten
Pin Bowling e Quazimodo's Revenge (grafia variante do
Quozimodo já convertido); Star Catch foi descartado por
vizinhança com Catch a Star, e Banana Leap/Silverman the
Sailor por o corpo da edição provar que são de Spectrum, não
ZX81. A pasta reservada `the-young-thief-and-his-mother/` foi
renomeada para `washing-line/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 varais), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** move o prendedor ao longo da corda (9 prendedores),
  **A/Z** escolhe a peça do cesto e **M** (ou fogo) pendura a
  peça no prendedor — ou tira a peça que já está nele, de
  volta ao cesto. No joystick 1, as direções e o fogo fazem
  o mesmo.
- O cesto tem **meias de 1 kg** (estoque 3, verdes), **camisas
  de 3 kg** (estoque 3, amarelas) e **lençóis de 5 kg**
  (estoque 4, vermelhos). Pendurar vale 10 pontos por kg;
  tirar devolve os pontos.
- **Meta do varal:** 7 peças penduradas somando **18 kg ou
  mais**, sem passar do **limite da corda** — 28 kg no fácil,
  25 no normal e 22 no difícil, caindo 1 kg a cada 3 varais
  (pisos 25/22/20). Passar do limite arrebenta a corda e
  custa uma vida. Fechar o varal vale +50 mais 5 por kg de
  folga até o limite.
- O **pardal** voa pela corda de tempos em tempos (aviso
  “PARDAL VEM!”) e pousa por um tempo somando **+2 kg**: se a
  corda estiver no fio, tire uma peça antes que ele pouse.
- Cada varal tem **tempo** conforme o nível (90/75/60 s);
  tempo esgotado também custa uma vida.
- **Cota:** 6 varais (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, varais/cota e vidas, o estoque do
  cesto (`CESTO M3 C3 L4`) e o peso/limite com o tempo
  (`PESO 9/28 T85`).

## Adaptações declaradas

- Os 9 prendedores, os três tipos de peça com pesos e
  estoques, a meta de 7 peças/18 kg, os limites por nível, o
  pardal valendo +2 kg, tirar a peça de volta, o tempo por
  varal, níveis, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente; do original vêm pendurar itens no
  varal, o peso acumulado na linha, o pardal que pousa
  somando peso e perder quando a linha arrebenta. A disputa
  entre jogadores do type-in virou partida solo contra a
  corda, o pardal e o relógio.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/washing-line.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `washing-line.wav` / `washing-line.cas` | `washing-line-basic.wav` / `washing-line-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `washing-line-mono.wav` / `washing-line-mono.cas` | `washing-line-mono-basic.wav` / `washing-line-mono-basic.cas` |
| SG6 em blocos | `washing-line-sg6.wav` / `washing-line-sg6.cas` | `washing-line-sg6-basic.wav` / `washing-line-sg6-basic.cas` |

Na CG6, céu azul, corda/postes/camisas/nuvens amarelos,
meias e grama verdes, lençóis e marcador vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `washing-line` | `$3413` |
| `washing-line-basic` | `$35F1` |
| `washing-line-mono` | `$33B3` |
| `washing-line-mono-basic` | `$3591` |
| `washing-line-sg6` | `$32F8` |
| `washing-line-sg6-basic` | `$34D6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  prendedor/peça/estoque/peso, pendura e tira peça, fecha a
  cota de varais com a combinação leve (3 meias, 2 camisas,
  2 lençóis = 19 kg) pelo teclado e um varal pelo joystick 1,
  espera o pardal pousar, arrebenta a corda pendurando
  pesado, além de pausa, cota 10 e derrota:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
