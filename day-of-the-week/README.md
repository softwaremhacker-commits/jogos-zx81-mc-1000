# Day of the Week — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 360 da frente ZX 81 - MC 1000. Uma data cai na
folha do calendário de parede e você precisa dizer em que
dia da semana ela cai, antes que a folha voadora roube seu
tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Waggoner and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Day of the Week**, de **P C Johnson**, type-in ZX81 1K na
  seção **The 1K Corral** da ***ZX Computing***,
  **agosto/setembro de 1984**, **p. 101**;
- o índice de type-ins da revista registra o programa com
  código de computador ZX81 e linguagem BASIC, e a edição
  seguinte (outubro/novembro de 1984) traz uma correção ao
  programa “Day of the Week” da seção 1K Corral — é ZX81,
  não Spectrum nem ZX80.

Anti-duplicado: slug `day-of-the-week`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Calendar** e
**Checkbook Balance**, já convertidos, são outros títulos,
de outras fontes e outras mecânicas. A pasta reservada
`cogitado-waggoner-dog/` foi renomeada para
`day-of-the-week/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra uma **data** (DD/MM/AAAA) na folha do
  calendário, com o lápis andando sobre ela e **quatro
  cartões** com dias da semana (DOM a SAB): um certo e três
  vizinhos. **O/P** e **A/Z** movem o cursor entre os cartões
  e **M** (ou fogo) confirma. No joystick 1, as direções e o
  fogo fazem o mesmo.
- **Nível fácil:** anos de **1980 a 2024**, 40 s por pergunta,
  com a dica de em que dia caiu o **1/1** daquele ano.
  **Normal:** anos de **1900 a 2049**, 30 s. **Difícil:** anos
  de **1800 a 2199**, 25 s. No normal e no difícil a dica é
  se o ano é **bissexto** ou comum. O dia da semana segue a
  regra gregoriana completa (anos seculares só são bissextos
  se divisíveis por 400).
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  dia certo (“ERA …”).
- A **folha voadora** cruza o topo de tempos em tempos
  (aviso “FOLHA VOA!”); se atravessar antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a dica
  (“1/1/2010 = SEX”) e o tempo com os acertos
  (`TEMPO 19 OK 0`).

## Adaptações declaradas

- Do original vêm o título e o cálculo do dia da semana de
  uma data. O utilitário de 1K virou jogo: a folha do
  calendário com lápis, os quatro cartões (erradas geradas
  dos dias vizinhos +1/+2/−1), os três níveis de anos e
  dicas, a folha voadora que rouba tempo, o relógio por
  pergunta, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/day-of-the-week.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `day-of-the-week.wav` / `day-of-the-week.cas` | `day-of-the-week-basic.wav` / `day-of-the-week-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `day-of-the-week-mono.wav` / `day-of-the-week-mono.cas` | `day-of-the-week-mono-basic.wav` / `day-of-the-week-mono-basic.cas` |
| SG6 em blocos | `day-of-the-week-sg6.wav` / `day-of-the-week-sg6.cas` | `day-of-the-week-sg6-basic.wav` / `day-of-the-week-sg6-basic.cas` |

Na CG6, fundo azul, folha e cartões amarelos, topo/rodapé da
folha e cursor vermelhos. Na RG6, desenhos pretos sobre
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
| `day-of-the-week` | `$3567` |
| `day-of-the-week-basic` | `$3745` |
| `day-of-the-week-mono` | `$34F3` |
| `day-of-the-week-mono-basic` | `$36D1` |
| `day-of-the-week-sg6` | `$34C1` |
| `day-of-the-week-sg6-basic` | `$369F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a folha voadora cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de pausa,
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
