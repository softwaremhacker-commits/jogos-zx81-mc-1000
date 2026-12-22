# Fitting the New ROM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 410 da frente ZX 81 - MC 1000. Leia a pista do
guia de troca da ROM e escolha, entre quatro cartões, o
número certo do passo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Chandlers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
uma seção ZX81 confirmada ainda não convertida:

- **Fitting the New ROM**, seção de **Tim Hartnell** em
  **Getting Acquainted With Your ZX81** (Creative Computing
  Press, **1982**), página **120**;
- o sumário confere título e página, e o corpo da edição traz
  o guia em 7 passos para trocar a ROM do ZX80 pela nova ROM
  de 8K do ZX81: soltar os 5 rebites brancos da caixa,
  aterrar-se contra a estática e desligar a fonte, retirar a
  ROM velha de 4K (24 pinos, à direita da placa), inserir a
  nova com o pino 1 perto do modulador, trocar o overlay do
  teclado (2 rebites pretos), testar antes de fechar e
  recolocar a tampa com os 5 rebites brancos.

Anti-duplicado: slug `fitting-the-new-rom`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres; a página 120 do
livro também está livre (a irmã `character-set` usa as
páginas 116-119 do mesmo livro, seção distinta). Candidatos
descartados: **Missile Launcher**/**On Target** (o mesmo
type-in já convertido, ZX Computing, abril/maio de 1983,
pp. 92-93 — não reutilizado), **Serious Applications** (a
p. 6 do mesmo livro já foi usada por Heavy Oval Plot e
outras), **Quadratic Equation** (perto demais de Quadratic
Equations, já convertido), **Equation Solver**,
**Word-Processor** e **Draughts** já convertidos. As irmãs
da sequência 410 reivindicaram `arrows-game`,
`lunar-landing` e `character-set`, sem colisão com este. A
pasta reservada `cogitado-chandlers-apprentice-rat/` foi
renomeada para `fitting-the-new-rom/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada passo mostra a pista numerada (10, 20, 30) e **quatro
  cartões** com números: um é o número certo e três são
  distratores. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- São **7 perguntas** em ciclo, do guia: rebites brancos da
  caixa (5), pinos da ROM velha (24), tamanho da ROM nova
  (8K), rebites pretos do overlay (2), pino perto do
  modulador (1), tamanho da ROM velha (4K) e total de passos
  do guia (7). A ajuda resume o guia: 5 brancos, 2 pretos,
  velha 4K de 24 pinos, nova 8K com pino 1 no modulador,
  desligar a fonte, aterrar-se e testar antes de fechar.
- **Nível fácil:** 20 s por pergunta e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (pino 1 e 7 passos dão 50 a mais); errar ou
  deixar o tempo acabar custa uma vida e mostra o número
  certo (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número da
  pergunta, o tempo e a sequência (`ROM2 T19 SEQ1`).

## Adaptações declaradas

- As sete perguntas e as pistas são próprias, em pt-BR sem
  acentos; da seção original vêm os números do guia de troca
  da ROM e o espírito de conferir o passo antes de fechar a
  caixa.
- Cartões de número, relógio por pergunta, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/fitting-the-new-rom.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fitting-the-new-rom.wav` / `.cas` | `fitting-the-new-rom-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fitting-the-new-rom-mono.wav` / `.cas` | `fitting-the-new-rom-mono-basic.wav` / `.cas` |
| SG6 em blocos | `fitting-the-new-rom-sg6.wav` / `.cas` | `fitting-the-new-rom-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, pista e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `fitting-the-new-rom` | `$32A3` |
| `fitting-the-new-rom-basic` | `$3481` |
| `fitting-the-new-rom-mono` | `$32C6` |
| `fitting-the-new-rom-mono-basic` | `$34A4` |
| `fitting-the-new-rom-sg6` | `$3447` |
| `fitting-the-new-rom-sg6-basic` | `$3625` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência dos números do
  guia de cada pergunta, acerta até a cota de 6 pelo teclado,
  pausa/recomeça/título, cota 10, nível normal e derrota pelo
  joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
- Pasta completa com 40 itens.
