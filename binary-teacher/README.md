# Binary Teacher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 610 da frente ZX 81 - MC 1000, fila A. Ligue os
bits certos: a soma das potências de 2 sob os 1 tem de
igualar a meta decimal antes do tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Salidamen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado ainda não
convertido:

- **Binary Teacher**, programa da revista-cassete
  ***Synchro-Sette***, **vol. 3, nº 5, novembro de 1983**,
  seção **This Month's Programs**, páginas **3–6** (revista
  de assinatura para T/S-1000 e ZX-81; o programa vinha na
  fita do mês, com a listagem que faltara na edição
  anterior);
- o corpo da edição confere a mecânica: o programa converte
  qualquer número decimal no equivalente binário, com uma
  grade na tela — na metade superior, caixas com **0 ou 1**;
  embaixo, as **potências de 2 de 0 a 7**, da direita para a
  esquerda; onde há 1, a potência aparece embaixo, onde há
  0, nada aparece, e a **soma** das potências mostradas é o
  número decimal digitado. Não é Spectrum nem ZX80.

Anti-duplicado: slug `binary-teacher`, título, variante sem
hífen (`binaryteacher`) e fonte revista+edição+seção foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as sequências
609 e 610 do lote, reconferidas logo após renomear a pasta
reservada para `binary-teacher/` e antes de finalizar —
livres.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Oito caixas mostram **0/1** sobre as potências **128, 64,
  32, 16, 8, 4, 2, 1**. A linha de informação mostra a
  **meta** decimal e a **soma** atual (`META 9 SOMA 8`), e
  embaixo a rodada e o tempo (`R1 T28`).
- **O/P** (ou esquerda/direita do joystick 1) move o cursor
  entre as caixas; **M** (ou fogo) liga/desliga o bit.
  Igualar a soma à meta fecha o número: **+50** mais **+5
  por segundo restante**. O tempo acabar custa uma vida.
- A meta cresce com a rodada: até **15** na primeira, até
  **63** nas rodadas 2–3 e até **255** da quarta em diante.
  Nível (A): tempo de **30/22/15 segundos** conforme
  fácil/normal/difícil.
- **Cota:** 6 números (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- Na versão SG6, cada caixa mostra o **expoente** (7 a 0) em
  vez do valor da potência, por falta de largura em blocos.

## Adaptações declaradas

- Do original vêm a grade de caixas 0/1, as potências de 2
  de 0 a 7 embaixo e a soma das potências sob os 1 como o
  número decimal. Para virar partida jogável, a meta é
  sorteada e o jogador liga os bits contra o relógio, em
  vez de digitar o decimal e ver a conversão; níveis,
  vidas, cota, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/binary-teacher.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `binary-teacher.wav` / `binary-teacher.cas` | `binary-teacher-basic.wav` / `binary-teacher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `binary-teacher-mono.wav` / `binary-teacher-mono.cas` | `binary-teacher-mono-basic.wav` / `binary-teacher-mono-basic.cas` |
| SG6 em blocos | `binary-teacher-sg6.wav` / `binary-teacher-sg6.cas` | `binary-teacher-sg6-basic.wav` / `binary-teacher-sg6-basic.cas` |

Na CG6, fundo azul, caixas ligadas e meta/soma em vermelho,
cursor, textos e caixas desligadas em amarelo. Na RG6,
desenhos pretos sobre fundo branco, caixa ligada preta com
dígito branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a caixa anterior e a nova do
  cursor, a caixa alternada e as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `binary-teacher` | `$2973` |
| `binary-teacher-basic` | `$2B51` |
| `binary-teacher-mono` | `$2993` |
| `binary-teacher-mono-basic` | `$2B71` |
| `binary-teacher-sg6` | `$2A01` |
| `binary-teacher-sg6-basic` | `$2BDF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  meta e os bits da grade, move o cursor e liga os bits
  certos — fecha a cota de 6 números pelo teclado e um
  número pelo joystick 1, além de Q inerte, pausa, cota 10 e
  derrota pelo tempo esgotado:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
