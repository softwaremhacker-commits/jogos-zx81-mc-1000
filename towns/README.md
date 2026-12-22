# Towns — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 312 da frente ZX 81 - MC 1000. Uma cidade pisca
no mapa da Inglaterra e do País de Gales: escolha o nome
certo entre quatro opções, contra o relógio, e acerte a
cota de cidades antes de perder as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Serpent”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Towns**, type-in ZX81 da revista ***Sinclair User***,
  edição **nº 6, setembro de 1982**, página **32**;
- o corpo da edição confere a mecânica: programa
  educativo de geografia com um mapa e uma lista de
  cidades da Inglaterra (Birmingham, Bournemouth, Bristol,
  Cambridge, Cardiff, Coventry, Dover, Leeds, Liverpool,
  London, Manchester, Newcastle, Norwich, Nottingham,
  Oxford, Plymouth, Portsmouth, Reading, Sheffield,
  Southampton, Swansea e York, entre as legíveis no
  corpo), em dois modos — o nome aparece para localizar
  no mapa, ou a cidade pisca no mapa e o nome deve ser
  digitado com a grafia certa, sem ajuda.

Anti-duplicado: slug `towns`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Helicopter Landing (mesma edição, mas a
Sinclair Library o lista como ZX80), Solitaire do livro
*Computer Puzzles for Spectrum & ZX81* (título já
convertido, o Klondike), Tower of Hanoi with Pancakes
(Hanói já convertido) e Shuttle (colide com o Space
Shuttle já convertido). A pasta reservada
`the-man-and-the-serpent/` foi renomeada para `towns/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 cidades), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A cidade alvo **pisca** no mapa 20×8; as outras cidades
  são pontos. **O/P** e **A/Z** movem a escolha entre as
  **4 opções** de nome e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível (A):** fácil dá **25 s** por cidade e mostra o
  nome com letras faltando (ex.: `B-R-I-G-A-`); normal dá
  **18 s** e a dica da região (norte/centro/sul); difícil
  dá **12 s**, sem dica e com as opções sendo as cidades
  **vizinhas** no mapa.
- São **2 tentativas** por cidade: o primeiro erro elimina
  aquela opção; o segundo erro, ou o tempo esgotado,
  custa uma vida. Acerto vale **50 pontos mais 2 por
  segundo restante**.
- **Cota:** 8 cidades (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cidades/cota e vidas; a linha de
  informação mostra pergunta, tempo e tentativas
  (`P1 TEMPO 25 T2`) e a dica do nível.

## Adaptações declaradas

- Em vez de digitar o nome com a grafia certa, como no
  original, escolhe-se entre **4 opções** — o que também
  permite jogar só com o joystick 1. O modo de localizar
  pelo nome virou a dica de letras faltando do nível
  fácil.
- As 22 cidades legíveis no corpo da edição foram postas
  num mapa estilizado 20×8 da Inglaterra e do País de
  Gales, desenhado para esta conversão.
- Relógio por cidade, 2 tentativas, níveis, vidas, cota
  de 8/12 cidades, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o mapa, a lista de cidades, a cidade piscando e a
  exigência de identificar o nome certo.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/towns.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `towns.wav` / `towns.cas` | `towns-basic.wav` / `towns-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `towns-mono.wav` / `towns-mono.cas` | `towns-mono-basic.wav` / `towns-mono-basic.cas` |
| SG6 em blocos | `towns-sg6.wav` / `towns-sg6.cas` | `towns-sg6-basic.wav` / `towns-sg6-basic.cas` |

Na CG6, mar azul, terra verde, cidades amarelas e alvo
vermelho piscando. Na RG6, terra preta sobre fundo branco,
com o alvo piscando em branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só a célula do alvo piscando, as
  opções e as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `towns` | `$322C` |
| `towns-basic` | `$340A` |
| `towns-mono` | `$324C` |
| `towns-mono-basic` | `$342A` |
| `towns-sg6` | `$331A` |
| `towns-sg6-basic` | `$34F8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  alvo/opções/opção certa, erra uma vez, acerta até a cota
  pelo teclado e acerta pelo joystick 1, além de escolha
  O/P, Q inerte, pausa, cota 12, limites de tempo dos três
  níveis, opções vizinhas no difícil e derrota por dois
  erros em três cidades:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
