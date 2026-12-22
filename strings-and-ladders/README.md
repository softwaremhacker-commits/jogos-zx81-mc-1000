# Strings and Ladders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 395 da frente ZX 81 - MC 1000. O fatiamento
(slicing) do capítulo vira partida: a string
**ABCDEFGHIJ** fica numa escada de **2 linhas por 5
posições** (1 a 10), cada rodada mostra uma fatia de
3 a 5 letras (por exemplo, `DEFGH`, as posições 4 a 8)
e o jogador leva o cursor até onde a fatia começa e
marca.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Tobacconist and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente,
ele foi substituído por um programa ZX81 confirmado
ainda não convertido:

- **Strings and Ladders**, de **Tim Hartnell**, no
  livro **Making the Most of Your ZX81** (Reston,
  **1981**), páginas **53–57**;
- o corpo da edição confere a mecânica: o capítulo
  traz o jogo *Snakes and Ladders* (com `SGN`, cerca
  de 60% de chance de escada e meta de 20 pontos), a
  técnica de fatiamento com `A$(4 TO 8)` valendo
  `DEFGH` na string `ABCDEFGHIJ`, `A$(9)` valendo `I`,
  o *Roadrace* usando fatiamento com `CODE` e o
  *52 Bluff*.

Anti-duplicado: slug `strings-and-ladders`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as variantes com e sem hífen, com espaço e tudo junto
(`stringsandladders`) — livres. Vizinhos já
convertidos e não reusados: *Snakes and Ladders*,
*Road Race*, *52 Bluff*, *Searching for Strings*,
*Stringing the Ton* e *Ladder Landings*; por isso a
mecânica aqui é o fatiamento, não a corrida nem as
cobras. As irmãs da 395 reivindicaram
`a-chancy-business` e `change-speed-stop-and-pause`,
sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- A tela mostra `ABCDEFGHIJ`, a fatia pedida (por
  exemplo `FATIA DEFGH`), a pergunta `COMECA ONDE?` e
  a escada de 2 linhas com as letras A–J e o cursor
  `X`, que começa na posição 1 a cada rodada.
- **O/P** move o cursor para esquerda/direita, **A/Z**
  para cima/baixo (ou as direções do joystick 1);
  **M** (ou fogo) marca o início da fatia. Acerta se o
  cursor está na primeira letra da fatia; erro ou
  tempo esgotado custa uma vida e mostra qual era a
  posição inicial.
- **Nível:** fácil dá 20 s por rodada, normal 15 s,
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante
  e 10 por acerto da sequência. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O fatiamento do capítulo virou partida solo curta:
  fatia sorteada por rodada (3–5 letras), cursor móvel
  na escada 2×5, marcação com M/fogo, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm a string `ABCDEFGHIJ`, o
  exemplo `DEFGH` como fatia das posições 4–8 e a ideia
  de posição inicial/final da fatia. Os jogos do
  capítulo (*Snakes and Ladders*, *Roadrace*,
  *52 Bluff*) não foram reusados, pois já foram
  convertidos.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/strings-and-ladders.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `strings-and-ladders.wav` / `strings-and-ladders.cas` | `strings-and-ladders-basic.wav` / `strings-and-ladders-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `strings-and-ladders-mono.wav` / `strings-and-ladders-mono.cas` | `strings-and-ladders-mono-basic.wav` / `strings-and-ladders-mono-basic.cas` |
| SG6 em blocos | `strings-and-ladders-sg6.wav` / `strings-and-ladders-sg6.cas` | `strings-and-ladders-sg6-basic.wav` / `strings-and-ladders-sg6-basic.cas` |

Na CG6, fundo azul, escada e textos amarelos, destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e
  IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a tabela, a escada, o cursor
  e as linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `strings-and-ladders` | `$2A4B` |
| `strings-and-ladders-basic` | `$2C29` |
| `strings-and-ladders-mono` | `$2A6E` |
| `strings-and-ladders-mono-basic` | `$2C4C` |
| `strings-and-ladders-sg6` | `$2B72` |
| `strings-and-ladders-sg6-basic` | `$2D50` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  move o cursor célula a célula até o início da fatia
  (ou até uma célula vizinha errada, para a derrota) e
  marca com M/fogo — fecha a cota de 6 pelo teclado,
  acerta pelo joystick 1 e perde as 3 vidas marcando
  fora do início, além de Q inerte, pausa, cota 10 e
  níveis:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
