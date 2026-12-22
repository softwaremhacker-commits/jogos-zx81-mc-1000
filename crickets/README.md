# Crickets — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 448 da frente ZX 81 - MC 1000. Noite no campo:
conte o cri-cri dos grilos e estime a temperatura do ar
antes que o morcego cruze o céu e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Readers
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — é
conto/fábula, sem jogo ZX81 localizado. Pela regra de troca
da frente, ele foi substituído por um programa ZX81/TS1000
confirmado ainda não convertido:

- **Crickets**, programa do capítulo 6 de *Mastering Your
  Timex Sinclair 1000 Personal Computer*, de **Tim Hartnell
  e Dilwyn Jones** (Bantam Books, **1983**), **página 28**;
- o sumário da edição confirma o título e a página, entre
  “String Variables” (p. 27) e o capítulo 7, “Input”
  (p. 30) — corpo de livro para o TS1000/ZX81, não Spectrum
  nem ZX80.

Anti-duplicado: slug `crickets`, título e fonte
livro+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Bull Fight (colide com Bullfight, já
convertido) e Combat (título genérico demais, com outros
jogos de combate já convertidos); Cricket Averages,
Martian Cricket e Owzat são outros jogos. A pasta reservada
`cogitado-readers-apprentice-rat/` foi renomeada para
`crickets/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra o **cri-cri contado em 15 segundos**
  (par, de 12 a 36). A temperatura é estimada pela regra
  simplificada **TEMP = 10 + CRI/2**, em graus Celsius.
  **O/P** e **A/Z** movem o cursor entre os 4 cartões de
  temperatura e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Níveis:** fácil tem cartões espaçados de 4 em 4 graus e
  a fórmula na tela, com 30 s por rodada; normal espaça de
  2 em 2 graus, com 25 s; difícil mostra o cri-cri **por
  minuto** (TEMP = 10 + CRI/8), cartões de 1 em 1 grau, a
  antena do grilo piscando e só 20 s.
- Acerto vale **50 + 25 por nível + segundos restantes**.
  Erro ou tempo esgotado custa uma vida e mostra a
  temperatura certa. Um **morcego** cruza o topo de tempos
  em tempos e, ao chegar à lua, **rouba 5 segundos** do
  relógio; um vaga-lume voa entre a grama e a lua.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram a fórmula (ou “GRILOS DA NOITE”),
  o cri-cri da rodada e o tempo restante.

## Adaptações declaradas

- Do título do programa do livro vêm os grilos e a ideia de
  relacionar o canto com a temperatura; a regra
  TEMP = 10 + CRI/2 (e a variante por minuto no difícil),
  os 4 cartões, os níveis, o morcego que rouba 5 s, o
  vaga-lume, o tempo por rodada, os pontos, as vidas, a
  cota e o bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/crickets.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `crickets.wav` / `crickets.cas` | `crickets-basic.wav` / `crickets-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `crickets-mono.wav` / `crickets-mono.cas` | `crickets-mono-basic.wav` / `crickets-mono-basic.cas` |
| SG6 em blocos | `crickets-sg6.wav` / `crickets-sg6.cas` | `crickets-sg6-basic.wav` / `crickets-sg6-basic.cas` |

Na CG6, noite azul, grilo e grama verdes, lua, vaga-lume e
cartões amarelos, morcego e destaques vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `crickets` | `$3360` |
| `crickets-basic` | `$353E` |
| `crickets-mono` | `$32EF` |
| `crickets-mono-basic` | `$34CD` |
| `crickets-sg6` | `$3317` |
| `crickets-sg6-basic` | `$34F5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  cartão certo, acerta, erra, espera o morcego cruzar e
  roubar tempo, fecha a cota de 6 acertos pelo teclado,
  estoura o tempo, pausa/recomeça, confere cota 10 e nível
  difícil e joga pelo joystick 1 até a derrota:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
