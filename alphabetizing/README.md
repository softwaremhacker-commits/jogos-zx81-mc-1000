# Alphabetizing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 453 da frente ZX 81 - MC 1000. No arquivo,
quatro fichas de palavras esperam na prateleira: escolha
a que vem primeiro na ordem alfabética antes que o tempo
da ficha acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cowherds
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — é
conto/fábula, sem jogo ZX81 localizado. Pela regra de troca
da frente, ele foi substituído por um programa ZX81/TS1000
confirmado ainda não convertido:

- **Alphabetizing**, seção do capítulo 16 (Business Uses)
  de *Mastering Your Timex Sinclair 1000 Personal
  Computer*, de **Tim Hartnell e Dilwyn Jones** (Bantam
  Books, **1983**), **página 153**;
- o sumário da edição confirma o título e a página, após
  “Lining Up Numbers” (p. 150) — corpo de livro para o
  TS1000/ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `alphabetizing`, título e fonte
livro+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen e `alphabetising` —
livres. Alphabet, Alphabet Game, Alphabet Chart, Alphabet
Timer, Alphabet Invaders, Alphabetical Disorder e
Alphabetical Sorting são outros jogos, já convertidos.
Money Manipulation, do mesmo capítulo, ficou de fora por
cair na página 146, já usada por Business Uses. A pasta
reservada `cogitado-cowherds-apprentice-rat/` foi renomeada
para `alphabetizing/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fichas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra **4 fichas de palavras** em cartões
  2×2, ao lado do alfabeto e das prateleiras do arquivo.
  **O/P** e **A/Z** movem o cursor entre os cartões (no
  joystick 1, as direções fazem o mesmo) e **M** (ou fogo)
  confirma a ficha que vem **primeiro na ordem
  alfabética**.
- Acerto vale **100 + 2 por segundo restante** e conta para
  a cota. Ficha errada sai do jogo (“ERRADO”), custa **50
  pontos e 5 s**; tempo esgotado custa uma vida.
- **Níveis:** fácil tem as quatro iniciais todas distintas
  e 60 s por ficha; normal tem pelo menos duas fichas com
  a mesma inicial e 50 s; difícil tem pelo menos duas
  fichas com as mesmas duas primeiras letras e 40 s.
- **Cota:** 6 fichas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fichas/cota, vidas e tempo; a
  linha de informação mostra a ficha da vez e o tempo
  restante.

## Adaptações declaradas

- Do título da seção do livro vêm a ordem alfabética e o
  arquivo de fichas; as palavras em português sem acentos,
  os cartões 2×2, o par parecido por nível, o tempo por
  ficha, os pontos, as vidas, a cota e o bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/alphabetizing.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphabetizing.wav` / `alphabetizing.cas` | `alphabetizing-basic.wav` / `alphabetizing-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alphabetizing-mono.wav` / `alphabetizing-mono.cas` | `alphabetizing-mono-basic.wav` / `alphabetizing-mono-basic.cas` |
| SG6 em blocos | `alphabetizing-sg6.wav` / `alphabetizing-sg6.cas` | `alphabetizing-sg6-basic.wav` / `alphabetizing-sg6-basic.cas` |

Na CG6, arquivo azul, fichas e letras amarelas, pastas e
destaques vermelhos e prateleira verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  e os cartões alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `alphabetizing` | `$36BE` |
| `alphabetizing-basic` | `$389C` |
| `alphabetizing-mono` | `$364F` |
| `alphabetizing-mono-basic` | `$382D` |
| `alphabetizing-sg6` | `$343C` |
| `alphabetizing-sg6-basic` | `$361A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere título,
  nível, cota e ajuda, começa pelo teclado, confere que a
  inicial certa é a menor e que no fácil não há par
  parecido, erra um cartão, fecha a cota de 6 fichas com
  vida extra na metade, esgota o tempo, pausa/recomeça,
  confere cota 10, nível difícil com par de duas letras,
  joga pelo joystick 1 no normal com par de mesma inicial
  até a derrota:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
