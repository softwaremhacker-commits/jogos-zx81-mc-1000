# Diary — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 340 da frente ZX 81 - MC 1000. A agenda está aberta
na mesa, o lápis anda sobre a página e uma folha voadora
cruza de tempos em tempos para roubar seu tempo: dado o dia
de hoje e o prazo de um compromisso, ache a data certa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Diary**, type-in ZX81 doméstico de **Chris Wilder**;
- publicado na ***ZX Computing*** nº **5**, **fevereiro/março
  de 1983**, pp. **70–71**;
- o corpo da edição foi conferido: programa para anotar
  eventos passados e compromissos futuros, com menu, até 200
  pares de dados (nome e data) e busca por nome ou data na
  agenda — é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `diary`, título e fonte (revista, edição
e páginas) foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. A pasta reservada
`cogitado-dog-cat/` foi renomeada para `diary/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra a **agenda aberta** (capa, página
  pautada, espiral e marcador), o relógio e o calendário, o
  **lápis** andando por cima e **quatro cartões de data**
  embaixo: uma certa e três erradas (a 1 ou 7 dias da certa).
  As linhas de cima dizem o dia de hoje e o compromisso com
  seu prazo — por exemplo `HOJE 8 MAR` e `MEDICO ONTEM`, ou
  `FEIRA +3 DIAS` (**+** é futuro, **−** é passado). **O/P**
  e **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** compromisso no mesmo mês, prazo de até uma
  semana (ontem, amanhã, ±2, ±3 ou ±7 dias), 30 s por
  pergunta. **Normal:** o prazo vira o mês (para frente ou
  para trás, até 10 dias — cuidado com fevereiro de 28 dias),
  25 s. **Difícil:** hoje vem com o dia da semana e o
  compromisso é a **próxima** ou a **última** ocorrência de
  outro dia da semana (`CORREIO PROX SEX`, `AULA ULT SEG`),
  20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  data certa (“ERA …”).
- A **folha voadora** cruza o topo de tempos em tempos
  (aviso “FOLHA VEM!”); se chegar ao calendário antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e a agenda fica em dia.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota, vidas e o tempo
  restante (`0 0/6 V3 T14`).

## Adaptações declaradas

- Do original vêm a ideia da agenda de eventos passados e
  compromissos futuros e a busca por nome/data; aqui isso
  vira jogo: o compromisso (12 nomes próprios em pt-BR sem
  acentos: MEDICO, FEIRA, EXAME, VISITA, ONIBUS, CORREIO,
  ESCOLA, TEATRO, BANCO, VIAGEM, FESTA, AULA) e o prazo são
  sorteados, e o jogador escolhe a data entre quatro cartões,
  com as erradas geradas a ±1 e +7 dias da certa. Fevereiro
  tem sempre 28 dias (sem ano bissexto).
- A folha voadora que rouba tempo, o relógio por pergunta,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/diary.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `diary.wav` / `diary.cas` | `diary-basic.wav` / `diary-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `diary-mono.wav` / `diary-mono.cas` | `diary-mono-basic.wav` / `diary-mono-basic.cas` |
| SG6 em blocos | `diary-sg6.wav` / `diary-sg6.cas` | `diary-sg6-basic.wav` / `diary-sg6-basic.cas` |

Na CG6, mesa azul, capa da agenda e mesa verdes, página e
cartões amarelos, pauta azul, espiral, marcador e cursor
vermelhos. Na RG6, agenda preta com página branca sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `diary` | `$38A7` |
| `diary-basic` | `$3A85` |
| `diary-mono` | `$3845` |
| `diary-mono-basic` | `$3A23` |
| `diary-sg6` | `$37A7` |
| `diary-sg6-basic` | `$3985` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a folha cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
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
