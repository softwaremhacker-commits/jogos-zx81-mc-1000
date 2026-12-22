# Sinclair Snooker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 578 da frente ZX 81 - MC 1000. Tacadas de snooker
numa mesa com seis caçapas: gire a mira, acerte a força e
encaçape a bola da vez sem cometer falta.

## Origem e troca declarada

O cogitado reservado da sequência era **“Grandrondemen
Apprentice Rat”**, nome gerado sem sentido. Não foi localizada
edição ZX81/TS1000 confirmada desse título. Pela regra de
troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Sinclair Snooker**, type-in **ZX81 16K**, de **Tim
  Blewitt**;
- revista ***ZX Computing***, edição de **junho/julho de
  1984**, página **103** (lista de type-ins da revista marca
  `[G/ 1/B]`; o arquivo Sinclair Library confirma “Sinclair
  Snooker — ZX81 16K”).

Anti-duplicado: slug `sinclair-snooker`, título, variantes
com e sem hífen e fonte revista+edição+página foram
conferidos nos três catálogos, em `repo/` e em todas as
pastas `sequencia-*/` das três faixas — livres (o “Snooker”
genérico já convertido é outro título/fonte). Descartados na
triagem, por já convertidos ou por não serem ZX81 no corpo
da edição: Aqua Attack, 1K Link/Link 4, Caterpillar 2,
Micro-Mouse, Powerboat, Stacks and Queues, Resistor,
Brick-a-Brack e Learner Driver (Spectrum). A pasta reservada
`cogitado-grandrondemen-apprentice-rat/` foi renomeada para
`sinclair-snooker/` logo ao decidir o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada do título/descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (**6 ou 10 bolas**), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar. **Q** é inerte no teclado (é o “baixo” do
  joystick 1).
- A cada tacada, a bola branca e a bola da vez surgem
  alinhadas com uma caçapa (oito montagens), mas a mira
  começa desviada. **O/P** gira a mira nas 8 direções, com
  guia pontilhado (5/3/1 pontos conforme o nível); **A/Z**
  ajusta a força de 1 a 5; **M** (ou fogo do joystick 1)
  bate. No joystick 1: esquerda/direita gira, cima/baixo
  ajusta a força, fogo bate.
- **Força certa é 2** (janela 2–3 no fácil/normal; só 2 no
  difícil): força fraca para a bola antes da caçapa; força
  demais bate na boca e volta. Errar a bola, não encaçapar
  ou encaçapar a branca é **falta** e tira uma vida — são
  **3 vidas**.
- **Pontos:** cada bola encaçapada vale de **10 a 60**,
  conforme a cor da vez. Na metade da cota, **vida extra**.
  Cumprir a cota dá bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T título).

## Versões e fitas

Mesmo fonte C (`src/sinclair-snooker.c`), três variantes
gráficas, cada uma em modo de jogo (gaming/TLOAD) e em
reserva BASIC (LOAD+RUN) — 6 builds, 12 fitas WAV/CAS:

| Variante | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sinclair-snooker.wav/.cas` | `sinclair-snooker-basic.wav/.cas` |
| RG6 preto sobre branco (`-DMONO`) | `sinclair-snooker-mono.wav/.cas` | `sinclair-snooker-mono-basic.wav/.cas` |
| SG6 em blocos (`-DSG6`, placar em blocos) | `sinclair-snooker-sg6.wav/.cas` | `sinclair-snooker-sg6-basic.wav/.cas` |

Modo de jogo com IRQ própria e matriz de teclado direta via
AY-3-8910 (reg7 reescrito); desenho incremental; textos em
pt-BR sem acentos. A SG6 é tela cheia em blocos (não mistura
texto e blocos) — no MAME4droid, conferir se o modo SG6 está
habilitado antes de carregar a fita SG6.

`./build.sh` recompila os 6 alvos e confere `BSS_END <
$4000` em todos: CG6 `$3182`, CG6 BASIC `$3360`, RG6
`$3167`, RG6 BASIC `$3345`, SG6 `$3225`, SG6 BASIC `$3403`.

Smoke sem pokes (`tests/smoke_z80.py`, python do venv z80):
CG6 **85/85**, RG6 **86/86** (checagem extra preto sobre
branco), SG6 **85/85** — título, nível/cota, ajuda, piloto
encaçapando até a cota, metade com vida extra, pausa/R/T,
joystick 1 e derrota por faltas.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` (jogo) e `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png` (título),
conferidos visualmente.
