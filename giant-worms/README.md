# Giant Worms — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 259 era **The Heron and the Fish**
(fábula de Esopo: a garça exigente recusa os peixes e fica
sem jantar). Não foi localizada edição ZX81/TS1000
confirmada com esse título nas buscas — só a fábula e
livros infantis. Por isso, troca declarada pelo clássico
type-in ZX81 ainda não convertido:

- **Giant Worms**, de E. Mitchelmore (Kingswear, South
  Devon), type-in para ZX81 16K em *Sinclair Programs*,
  **julho de 1983, p. 48**. Corpo da edição conferido: os
  vermes gigantes inteligentes vêm atrás do seu dinheiro
  e, se roubarem tudo, você morre; atire antes que
  alcancem o ouro; um dos dois vermes tem o cérebro da
  operação — atirar nele mata os dois, atirar no outro
  não faz nada.
- O slug `giant-worms` estava livre no catálogo
  `CATALOGO-ZX81.md`, em `repo/` e em todas as
  `sequencia-*/`, conferido com/sem hífen, pelo título e
  pela fonte (revista + edição + página). Candidatos
  descartados por já convertidos: Climber, Yahtzee,
  Pilot, Duck Shoot/Duck Pond (variantes), Golf, Quest.
- A pasta reservada `the-heron-and-the-fish/` foi
  renomeada para `giant-worms/` após confirmar que o
  destino não existia.
- Nenhuma ROM, código, arte ou listagem foi copiada; a
  mecânica foi recriada do título e da descrição pública,
  com as adaptações declaradas abaixo.

## Como jogar

Arena de 16×9 casas com a pilha de ouro na coluna da
esquerda. A cada rodada, uma dupla de vermes gigantes
avança passo a passo da direita em direção ao ouro. Um
deles é o **cérebro** da operação: o olho dele pisca de
tempos em tempos (pista nova — no original era chute).
Mova a mira pelas casas e atire na cabeça do verme sob a
mira:

- acertar o **cérebro** mata a dupla inteira: **+100**;
- acertar o **outro** não mata nada: ele só recua duas
  casas e a arma fica em recarga;
- tiro sem verme na mira também custa recarga;
- se um verme alcançar o ouro, rouba um saco — são
  **3 sacos**; sem sacos, os vermes levaram tudo.

Na metade da cota os vermes aceleram, começam mais perto
do ouro e o olho pisca menos. Cota cumprida rende bônus
de **300** mais **100 por saco** restante.

### Controles

- Título: **A** nível (fácil/normal/difícil — velocidade
  dos vermes), **B** cota (**8** ou **12** duplas),
  **H** ajuda.
- Quem começa escolhe o controle, sem misturar:
  **ENTER/ESPAÇO/M** joga no teclado; direção ou fogo do
  **joystick 1** joga no joystick.
- Teclado: **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** atira. **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem a mira, fogo atira.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.

Textos em pt-BR sem acentos, no padrão do conjunto.

## Versões e fitas

Mesmo fonte C (`src/giant-worms.c`), três modos de vídeo,
cada um com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, mais `.bin` e
`.map` de cada build.

| Build | Vídeo | Carga |
|---|---|---|
| `giant-worms` | CG6 colorida (campo verde, mira e ouro amarelos, vermes vermelho e azul) | gaming/TLOAD (`-subtype=gaming`) |
| `giant-worms-basic` | CG6 colorida | reserva BASIC |
| `giant-worms-mono` | RG6 fiel preto sobre branco (`-DMONO`) | gaming/TLOAD |
| `giant-worms-mono-basic` | RG6 preto sobre branco | reserva BASIC |
| `giant-worms-sg6` | SG6 em blocos, placar em blocos (`-DSG6`) | gaming/TLOAD |
| `giant-worms-sg6-basic` | SG6 em blocos | reserva BASIC |

Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `build.sh` (que
confere `BSS_END < $4000` em todos os builds):

| Build | BSS_END |
|---|---|
| `giant-worms` | $2F0D |
| `giant-worms-basic` | $30EB |
| `giant-worms-mono` | $2F31 |
| `giant-worms-mono-basic` | $310F |
| `giant-worms-sg6` | $2F86 |
| `giant-worms-sg6-basic` | $3164 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as fileiras dos
vermes e a mira são redesenhadas).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke sem pokes (`tests/smoke_z80.py`, Python com módulo
z80), cobrindo título, A/B/H, teclado com Q inerte, mira
e tiro perdido, piscada do olho, avanço dos vermes, tiro
no verme errado (não morre, recua), piloto que cumpre a
cota no fácil, metade da cota, bônus, derrota parado no
difícil, pausa ENTER/R/T, cota alternativa de 12 e
joystick 1 inclusive o baixo via Q:

- CG6: **100/100**
- RG6: **101/101** (checagem extra preto sobre branco)
- SG6: **100/100**

## Ressalvas

- O smoke em emulador não prova carga de fita, som,
  teclado/joystick físicos nem temporização real.
- O SG6 é um modo global: não mistura texto e blocos
  célula a célula sem modificação interna de hardware;
  o placar vai em blocos. O EMU1000 não renderiza SG6.
- As fitas usam `-Cz--fast`; hardware real pode exigir
  recompilar sem essa opção.
- Comportamento descrito de forma neutra, sem afirmar
  teste em hardware real nem no MAME4droid.

## Arquivos

Pasta completa com 40 itens: este README, `build.sh`,
`src/giant-worms.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub; catálogo, `repo/` e anexos
não foram tocados.
