# Monster Division — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 375 da frente ZX 81 - MC 1000. O robô aparece com
um número no peito e você testa cada candidato de 1 até ele:
divide exato ou não divide? Acertando todos, o robô morre.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Thief and the
Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Monster Division**, de **Ms Goodridge**, type-in para
  **ZX81 1K** em ***ZX Computing***, **junho/julho de 1983**,
  **p. 45**, seção **Six of the Best** (seis programas para o
  ZX81 1K de aritmética simples);
- o corpo da edição foi conferido: o robô aparece com um
  número no peito; para cada número de 1 até ele, entra-se o
  próprio número se for divisor exato do número do peito, ou
  0 se não for; acertando todos os divisores, a mensagem é
  “YOU KILLED HIM”; errando um, “HE KILLED YOU” e o jogo
  para.

Anti-duplicado: slug `monster-division`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com/sem hífen, tudo junto
e com espaço — livres. O **Monster Maths** já convertido
(Sinclair Programs, jan/fev 1983, p. 42) é outro título, de
outra fonte e outra mecânica. Candidatos descartados por
colisão ou plataforma: Maths Maze (colide com o Math Maze já
convertido) e Pot Shot (o corpo da edição prova que é de
Spectrum, não ZX81). A pasta reservada `cogitado-thief-rat/`
foi renomeada para `monster-division/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 robôs), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada robô mostra o **número do peito** e o **candidato** em
  teste, de 1 até o número do peito, com dois cartões:
  **DIVIDE** e **NAO**. **O/P** move o cursor e **M** (ou
  fogo) confirma. No joystick 1, esquerda/direita e fogo
  fazem o mesmo.
- **Nível fácil:** peito de 6 a 12, 20 s por candidato.
  **Normal:** peito de 13 a 30, 15 s. **Difícil:** peito de
  31 a 60, 10 s.
- Acertar vale **10 + 5 por nível**, mais **20** quando o
  candidato é divisor de verdade. Completar todos os
  candidatos mata o robô. Errar ou deixar o tempo acabar
  custa uma vida e repete o candidato.
- A **faísca** cruza o topo de tempos em tempos (aviso
  “FAISCA VEM!”); se chegar ao fim antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 2 robôs (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, robôs/cota e vidas, o peito e o
  teste atual, o tempo e os divisores achados.

## Adaptações declaradas

- Cartões DIVIDE/NAO em vez de digitar o número do candidato
  ou 0, como no original; o teste de 1 até o número do peito
  e o robô com o número no peito vêm do original.
- Erro ou tempo esgotado custa vida e repete o candidato —
  no original, um erro encerra o jogo (“HE KILLED YOU”).
- A faísca que rouba tempo, o relógio por candidato, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/monster-division.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `monster-division.wav` / `monster-division.cas` | `monster-division-basic.wav` / `monster-division-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `monster-division-mono.wav` / `monster-division-mono.cas` | `monster-division-mono-basic.wav` / `monster-division-mono-basic.cas` |
| SG6 em blocos | `monster-division-sg6.wav` / `monster-division-sg6.cas` | `monster-division-sg6-basic.wav` / `monster-division-sg6-basic.cas` |

Na CG6, fundo azul, robô amarelo de braços verdes e olhos
vermelhos, chão verde e cursor vermelho. Na RG6, robô preto
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os cartões
em fonte de blocos 3×5.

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
| `monster-division` | `$31B6` |
| `monster-division-basic` | `$3394` |
| `monster-division-mono` | `$3145` |
| `monster-division-mono-basic` | `$3323` |
| `monster-division-sg6` | `$3147` |
| `monster-division-sg6-basic` | `$3325` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que espera
  a faísca cruzar e roubar tempo, acerta e erra de propósito,
  mata os 2 robôs da cota pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 3, nível difícil e derrota
  pelo joystick 1:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
