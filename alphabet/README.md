# Alphabet — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 322 da frente ZX 81 - MC 1000. As 26 letras do
alfabeto aparecem embaralhadas e a base laser embaixo tem de
detoná-las na ordem certa, de A até Z, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wife and Her
Husband”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Alphabet**, de **P. Styles**, type-in **ZX81 expandido**;
- revista ***Sinclair Programs***, edição de
  **setembro/outubro de 1982**, página **29**;
- o corpo da edição confere a mecânica: ajuda de ensino em
  que o alfabeto é exibido em ordem aleatória, o estudante
  tem uma base laser e tem de detonar as letras na ordem
  correta; a distância do laser às letras é decidida pelo
  nível de dificuldade escolhido e a base se move com as
  teclas 5 e 8; errar a letra encerra a tentativa mostrando
  quantas letras foram acertadas.

Anti-duplicado: slug `alphabet`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Alphabet
Invaders, Alphabet Game, Alphabet Chart, Alphabet Timer e
Alphabetical Sorting são outros jogos já convertidos; este
último é o Alphabet Sort da página 46 da mesma edição, fonte
distinta. Paintpad, da página 10 da mesma edição, é Spectrum
no corpo da edição e foi descartado. A pasta reservada
`cogitado-wife-husband/` foi renomeada para `alphabet/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 alfabetos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a base laser sob as colunas de letras, **A/Z**
  mira a fileira de cima ou a de baixo e **M** (ou fogo)
  atira. No joystick 1, esquerda/direita movem, cima/baixo
  miram e o fogo atira.
- As **26 letras** ficam embaralhadas em **2 fileiras de 13**.
  O painel mostra a próxima letra da ordem (`PROX G`) e o
  tempo restante. Detonar a letra certa vale **10 pontos**;
  completar o alfabeto vale **100 mais o tempo restante**.
- Atirar numa letra **errada** custa uma vida, mas mantém o
  progresso; atirar num espaço vazio não custa nada. Se o
  **tempo esgotar**, custa uma vida e as letras são
  reembaralhadas do começo.
- O **nível** muda a distância das fileiras à base e o tempo
  de cada alfabeto: fácil **120 s**, normal **90 s**, difícil
  **60 s** (fileiras mais longe).
- **Cota:** 2 alfabetos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, alfabetos/cota e vidas; as linhas
  de informação mostram próxima letra, tempo e fileira
  mirada (`MIRA CIMA`/`MIRA BAIXO`).

## Adaptações declaradas

- As 26 letras vão em **2 fileiras de 13** com mira de
  fileira (A/Z), em vez da fileira única do original; a
  próxima letra é indicada no painel, como ajuda de ensino.
- Errar a letra não encerra a partida: custa uma vida e
  mantém o progresso. Tempo por alfabeto, cota de 2/3
  alfabetos, níveis com distância e tempo, vidas, pontos e
  bônus são acréscimos do padrão da frente para partida solo
  curta. Do original vêm o alfabeto embaralhado, a base laser
  que detona as letras na ordem A–Z e a distância conforme o
  nível.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/alphabet.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphabet.wav` / `alphabet.cas` | `alphabet-basic.wav` / `alphabet-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alphabet-mono.wav` / `alphabet-mono.cas` | `alphabet-mono-basic.wav` / `alphabet-mono-basic.cas` |
| SG6 em blocos | `alphabet-sg6.wav` / `alphabet-sg6.cas` | `alphabet-sg6-basic.wav` / `alphabet-sg6-basic.cas` |

Na CG6, fundo azul, letras e textos amarelos, base vermelha
e sublinhado verde. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só letras, base, projétil e linhas de
  painel alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `alphabet` | `$2BCA` |
| `alphabet-basic` | `$2DA8` |
| `alphabet-mono` | `$2BED` |
| `alphabet-mono-basic` | `$2DCB` |
| `alphabet-sg6` | `$2CAF` |
| `alphabet-sg6-basic` | `$2E8D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê as
  letras e a próxima da ordem, move a base, mira a fileira e
  atira — fecha a cota de 2 alfabetos pelo teclado e um
  alfabeto pelo joystick 1, além de tiro no vazio, letra
  errada custando vida com progresso mantido, vida extra na
  metade da cota, pausa, cota 3 e derrota por três letras
  erradas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
