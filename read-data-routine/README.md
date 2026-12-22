# Read/Data Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 552 da frente ZX 81 - MC 1000. A string de
dados e quantos números já foram lidos aparecem na
tela: acerte o cartão com o que a rotina devolve
antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Oregoncitymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Read/Data Routine** (artigo *Tote that barge, read
  that data*), de **Martin Frobisher**, type-in **ZX81**
  em *ZX Computing*, agosto/setembro de 1982, p. 114;
- o corpo da edição foi conferido (ZX81, não Spectrum
  nem ZX80): como o ZX81 não tinha READ/DATA, a rotina
  guarda os números numa string `A$`, com vírgula no
  fim, e `GOSUB 9950` entra no lugar de `READ A`,
  avançando um ponteiro na string a cada leitura.

Anti-duplicado: slug `read-data-routine`, título,
variantes com e sem hífen (`readdataroutine`) e
fonte+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as paralelas da sequência 552 (Gladstonemen, Canbymen
e Auroramen Apprentice Rat) — livres. É distinto de
**Roll Dem Bones**, do mesmo autor na p. 115 da mesma
edição, já convertido: título e página diferentes. A
pasta reservada `cogitado-oregoncitymen-apprentice-rat/`
foi renomeada para `read-data-routine/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com a rotina, e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada rodada mostra a **string de 5 números** com
  vírgula no fim (como em `43,75,5,333,29,`) e
  **quantos já foram lidos**, com **4 cartões**. As
  perguntas rodam em três tipos: o **próximo READ**
  (o que `GOSUB 9950` devolve agora), a **soma dos
  próximos dois** READs e o **ponteiro X** (a posição
  na string onde a próxima leitura começa, contando
  dígitos e vírgulas dos já lidos). Os outros cartões
  trazem os vizinhos da string ou valores próximos do
  ponteiro. Mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo e
  de sequência (e 50 a mais na pergunta do ponteiro);
  erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- A sub-rotina utilitária virou quiz de 4 cartões sobre
  a leitura sequencial da string, com níveis, cota
  6/10, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm a
  string `A$` com vírgula final, o `GOSUB 9950` no lugar
  de `READ A`, só números e o ponteiro que anda na
  string.
- Os 5 números são sorteados em faixas distintas
  (2 dígitos, 2 dígitos, 1 dígito, 3 dígitos, 2 dígitos)
  para os cartões nunca se repetirem e a string caber
  na tela.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/read-data-routine.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `read-data-routine.wav` / `read-data-routine.cas` | `read-data-routine-basic.wav` / `read-data-routine-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `read-data-routine-mono.wav` / `read-data-routine-mono.cas` | `read-data-routine-mono-basic.wav` / `read-data-routine-mono-basic.cas` |
| SG6 em blocos | `read-data-routine-sg6.wav` / `read-data-routine-sg6.cas` | `read-data-routine-sg6-basic.wav` / `read-data-routine-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `read-data-routine` | `$3305` |
| `read-data-routine-basic` | `$34E3` |
| `read-data-routine-mono` | `$3328` |
| `read-data-routine-mono-basic` | `$3506` |
| `read-data-routine-sg6` | `$34A9` |
| `read-data-routine-sg6-basic` | `$3687` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  string, os lidos, o ponteiro X e os 4 cartões, joga
  pelo teclado até cumprir a cota de 6 (com vida extra
  na metade), testa pausa/R/T, cota 10, Q inerte, e
  pelo joystick 1 acerta e depois erra até perder as
  vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
