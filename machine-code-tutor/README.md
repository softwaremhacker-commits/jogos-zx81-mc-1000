# Machine Code Tutor — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 383 da frente ZX 81 - MC 1000. Aprenda o
registrador A do Z80 jogando: a instrução muda o valor de
A e você escolhe, entre quatro cartões, o resultado certo
antes que o relógio acabe — com um bug cruzando o chip e
roubando tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Postman and
the Rat”** (conto). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto (Postman, já
convertido, é outro jogo). Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **Machine Code Tutor**, de **Mark Wenham**;
- revista ***ZX Computing***, edição de **abril/maio de
  1983**, páginas **40–42**;
- o corpo da edição e a lista de type-ins da revista
  conferem um programa para o **ZX81** que ensina a
  entender instruções de código de máquina — ou seja, há
  edição ZX81 confirmada.

Anti-duplicado: título, slug `machine-code-tutor` e
variantes `machinecode-tutor`/`machine-code-tutors`, e
fonte revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados na conferência: Anagrams (já
convertido como Anagram), Calculating VAT (variante de
VAT), 3-Dimensional Cubes (já convertido como
Three-Dimensional Cubes), Circle, Fireman, Conversion e
Equations (variantes de Circle Game, The Fireman, das
conversões e de Equation Solver), Helicopter (variante de
Helicopter Landing), House Name File (é o House Names já
convertido), Index (variante de Indexer/Subject Index),
Lissajous Sketchpad (mesma página do Auto-Lissajous já
convertido), Missile Launcher (mesmas páginas 92–93 do
On Target já convertido) e Outer Space, Poisson
Distribution e Metric Conversions (páginas já usadas por
outros convertidos da mesma revista). A pasta reservada
`cogitado-postman-rat/` foi renomeada para
`machine-code-tutor/` só após confirmar que o destino não
existia; nenhum outro conversor da sequência 383
reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada lição mostra o valor de **A**, a instrução e o
  operando (ex.: `A=89 INC A`), o código de máquina em
  hexadecimal (`COD 3C`), o tempo restante e os erros. As
  lâmpadas do chip mostram os 8 bits de A e do operando.
- **O/P** ou **A/Z** escolhe o cartão com o novo valor de
  A (a linha de mensagem mostra `A FICA 90?`) e **M** (ou
  fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- São **2 tentativas** por lição: o cartão errado sai de
  cena; errar a segunda, ou deixar o tempo acabar, custa
  uma vida. Acertar vale **50 + segundos restantes + 5 por
  acerto seguido**.
- O **bug** cruza o alto do chip sem parar; a cada
  travessia ele **rouba 2 segundos** do relógio.
- **Nível A:** fácil tem ADD, SUB, INC, DEC e LD com 45 s
  por lição; normal soma AND, OR e XOR com 35 s; difícil
  soma SLA, SRL, CPL e NEG com 25 s e o bug mais rápido.
  Tudo em **8 bits**: o resultado sempre fica entre 0 e
  255, com a volta (wrap) das instruções reais do Z80.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram A, instrução, código, tempo e
  erros.

## Adaptações declaradas

- Do original vêm o tema — ensinar instruções de código de
  máquina no ZX81 — e o formato de tutor. A lição jogável
  do registrador A, os quatro cartões de resultado, as 2
  tentativas, o relógio por lição, o bug que rouba tempo,
  as lâmpadas de bits, os níveis, a cota, as vidas, os
  pontos e o bônus são acréscimos do padrão da frente
  para partida solo curta.
- As instruções e os códigos mostrados são os reais do
  Z80 (ADD A,n = C6, SUB n = D6, INC A = 3C, DEC A = 3D,
  LD A,n = 3E, AND n = E6, OR n = F6, XOR n = EE, SLA A =
  CB 27, SRL A = CB 3F, CPL = 2F, NEG = ED 44); nos
  deslocamentos e no NEG mostra-se o segundo byte do
  código.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/machine-code-tutor.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `machine-code-tutor.wav` / `machine-code-tutor.cas` | `machine-code-tutor-basic.wav` / `machine-code-tutor-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `machine-code-tutor-mono.wav` / `machine-code-tutor-mono.cas` | `machine-code-tutor-mono-basic.wav` / `machine-code-tutor-mono-basic.cas` |
| SG6 em blocos | `machine-code-tutor-sg6.wav` / `machine-code-tutor-sg6.cas` | `machine-code-tutor-sg6-basic.wav` / `machine-code-tutor-sg6-basic.cas` |

Na CG6, placa azul, chip e textos de informação
vermelhos, pinos, lâmpadas, cartões e textos amarelos,
barramento verde. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `machine-code-tutor` | `$3A92` |
| `machine-code-tutor-basic` | `$3C70` |
| `machine-code-tutor-mono` | `$3A32` |
| `machine-code-tutor-mono-basic` | `$3C10` |
| `machine-code-tutor-sg6` | `$3A24` |
| `machine-code-tutor-sg6-basic` | `$3C02` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tipo, A, operando e cartões, confere o resultado pela
  semântica da instrução e escolhe o cartão certo — fecha
  a cota de 6 pelo teclado (com erro, cartão eliminado e
  vida extra na metade), testa tempo esgotado custando
  vida, pausa, cota 10, acertos pelo joystick 1 e derrota
  por duas tentativas erradas por lição:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
