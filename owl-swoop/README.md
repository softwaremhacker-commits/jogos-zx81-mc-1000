# Owl Swoop — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 339 da frente ZX 81 - MC 1000. A coruja espera no
galho, de olho no rato que corre no chão — e mergulha. Mas
cuidado com a raposa, com o morcego que rouba tempo e com o
amanhecer.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cock and the
Hen”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Owl Swoop**, programa **ZX81/TS1000** do livro
  ***ZX81/TS1000 Programming for Young Programmers***, de
  **Linda Hurley** (**McGraw-Hill, 1983**), listado no livro e
  incluído na fita que acompanha o livro (a página do
  programa no livro não foi localizada);
- resenhado na ***Sinclair User*** nº **23**, **fevereiro de
  1984**, seção ZX-81 Software Scene, que cita Hangman,
  Sketcher e Owl Swoop entre os programas da fita listados no
  livro; também resenhado em ***ZX Computing*** nº **10**,
  **dezembro de 1983, p. 65**.

Anti-duplicado: slug `owl-swoop`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados após conferir o corpo das
edições: Paintpad, Clearance, Generate, Addresser, Square
Game e Air Drop são de Spectrum, não ZX81; Alphabetical
Sorting e Pinning the Tail on the Donkey já foram convertidos.
A pasta reservada `cogitado-cock-hen/` foi renomeada para
`owl-swoop/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 ratos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A **coruja** espera no galho entre duas árvores, sob a lua.
  **O/P** anda pelo galho e **A/Z** muda a altura do poleiro;
  **M** (ou fogo) mergulha em linha reta até o chão. No
  joystick 1, as direções e o fogo fazem o mesmo.
- O **rato** corre de um lado para o outro no chão. Cair a até
  duas casas dele pega o rato e vale **50 + 25 por nível +
  segundos restantes**. Errar o mergulho custa uma vida.
- **Nível fácil:** rato lento, sem raposa, 30 s por rodada.
  **Normal:** rato mais rápido e uma **raposa** correndo no
  campo — cair a até uma casa dela custa vida —, 25 s.
  **Difícil:** rato e raposa ainda mais rápidos, 20 s.
- O **morcego** cruza o topo de tempos em tempos (aviso
  “MORCEGO VEM!”); se atravessar a tela, rouba **5 s** do
  relógio. Deixar o tempo acabar também custa uma vida.
- **Cota:** 6 ratos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, ratos/cota e vidas, o tipo de noite
  e o tempo com os ratos (`TEMPO 25 RATOS 2`).

## Adaptações declaradas

- Do original vêm o título e a ideia da coruja que mergulha;
  a cena (galho, árvores, lua, rato, raposa e morcego), os
  desenhos e os textos são próprios, em pt-BR sem acentos.
- A raposa que morde, o morcego que rouba tempo, o relógio
  por rodada, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/owl-swoop.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `owl-swoop.wav` / `owl-swoop.cas` | `owl-swoop-basic.wav` / `owl-swoop-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `owl-swoop-mono.wav` / `owl-swoop-mono.cas` | `owl-swoop-mono-basic.wav` / `owl-swoop-mono-basic.cas` |
| SG6 em blocos | `owl-swoop-sg6.wav` / `owl-swoop-sg6.cas` | `owl-swoop-sg6-basic.wav` / `owl-swoop-sg6-basic.cas` |

Na CG6, céu azul, coruja/rato/lua amarelos, árvores e chão
verdes, raposa e morcego vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `owl-swoop` | `$3321` |
| `owl-swoop-basic` | `$34FF` |
| `owl-swoop-mono` | `$32B3` |
| `owl-swoop-mono-basic` | `$3491` |
| `owl-swoop-sg6` | `$313D` |
| `owl-swoop-sg6-basic` | `$331B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  posição da coruja e do rato, espera o morcego cruzar e
  roubar tempo, pega e erra de propósito, fecha a cota de
  6 ratos pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
