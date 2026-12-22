# Garbage Gobbler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 449 da frente ZX 81 - MC 1000. No beco, o
devorador de lixo come os restos espalhados fugindo dos
fiscais que o perseguem entre as paredes.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Binders
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — é
conto/fábula, sem jogo ZX81 localizado. Pela regra de troca
da frente, ele foi substituído por um programa ZX81/TS1000
confirmado ainda não convertido:

- **Garbage Gobbler**, programa do capítulo 13 (Moving
  Graphics) de *Mastering Your Timex Sinclair 1000 Personal
  Computer*, de **Tim Hartnell e Dilwyn Jones** (Bantam
  Books, **1983**), **página 106**;
- o sumário da edição confirma o título e a página, entre
  “UFO” (p. 104) e “Crasher” (p. 108) — corpo de livro para
  o TS1000/ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `garbage-gobbler`, título e fonte
livro+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Garbage Man
é outro jogo, já convertido; UFO, Crasher, Moving
Graphics e Peek and Poke, do mesmo livro, também já foram
convertidos. A pasta reservada
`cogitado-binders-apprentice-rat/` foi renomeada para
`garbage-gobbler/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (20 ou 30 restos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o devorador pelo beco (grade
  20×10 com paredes); no joystick 1, as direções fazem o
  mesmo. Cada resto comido vale **+10** e conta para a
  cota; os restos já comidos continuam comidos mesmo
  perdendo uma vida.
- Os **fiscais** perseguem o devorador pelo vizinho que
  mais aproxima, sem voltar à célula anterior. Fiscal que
  pega, ou tempo esgotado, custa uma vida.
- A cada **8 restos** surge uma **lata dourada** perto do
  devorador: vale **+50** e **congela os fiscais por 5 s**.
- **M** (ou fogo) dá um **grito** que espanta os fiscais
  próximos de volta ao posto, **+25** por fiscal espantado,
  com recarga de 8 s.
- **Níveis:** fácil tem 1 fiscal lento e 45 s por vida;
  normal tem 2 fiscais e 40 s; difícil tem 3 fiscais
  rápidos e 35 s.
- **Cota:** 20 restos (padrão) ou 30. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, restos/cota e vidas; as linhas
  de informação mostram o estado (grito em recarga ou
  fiscais parados), os restos e o tempo restante.

## Adaptações declaradas

- Do título do programa do livro vêm o devorador de lixo e
  a perseguição no beco; o labirinto de paredes, os restos
  de +10, a lata dourada que congela, o grito que espanta,
  os fiscais por nível, o tempo por vida, os pontos, as
  vidas, a cota e o bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/garbage-gobbler.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `garbage-gobbler.wav` / `garbage-gobbler.cas` | `garbage-gobbler-basic.wav` / `garbage-gobbler-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `garbage-gobbler-mono.wav` / `garbage-gobbler-mono.cas` | `garbage-gobbler-mono-basic.wav` / `garbage-gobbler-mono-basic.cas` |
| SG6 em blocos | `garbage-gobbler-sg6.wav` / `garbage-gobbler-sg6.cas` | `garbage-gobbler-sg6-basic.wav` / `garbage-gobbler-sg6-basic.cas` |

Na CG6, beco verde, devorador e restos amarelos, paredes
azuis e fiscais vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `garbage-gobbler` | `$3BD2` |
| `garbage-gobbler-basic` | `$3DB0` |
| `garbage-gobbler-mono` | `$3B7B` |
| `garbage-gobbler-mono-basic` | `$3D59` |
| `garbage-gobbler-sg6` | `$3B69` |
| `garbage-gobbler-sg6-basic` | `$3D47` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que
  lê a grade, grita, come restos, pega a lata dourada e
  confere o congelamento, fecha a cota de 20 pelo teclado,
  perde vida para o fiscal, pausa/recomeça, confere cota 30
  e nível difícil com 3 fiscais e joga pelo joystick 1 até
  a derrota:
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
- Pasta completa com 40 itens.
