# Spelling Bee — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 278 da frente ZX 81 - MC 1000. A abelha voa entre
o arbusto e a colmeia enquanto você escolhe a grafia certa
do desenho — e a vespa cruza o céu para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bees and the
Wasps”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Spelling Bee**, da **Image Software** (Surrey), programa
  educacional para **ZX81 16K**;
- resenhado na ***Sinclair User*** nº **17**, **agosto de
  1983**, seção ZX-81 Software Scene (página não localizada
  no texto digitalizado);
- o corpo da resenha confere a mecânica: desenho detalhado
  com arbusto, colmeia e uma abelha hiperativa voando entre
  os dois; o aluno seleciona a grafia; no primeiro nível
  nomeia os objetos da tela (começa pela abelha e segue com
  porcos, árvores e até um portão), no segundo soletra
  palavras de cinco letras — acertando a maioria, aparece um
  bolo de aniversário com velas acesas — e no nível seguinte
  nomeia a parte destacada do desenho, como a asa da abelha
  ou o braço da cadeira.

Anti-duplicado: slug `spelling-bee`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. O **Spelling** da Sinclair já convertido é outro
título, de outra fonte e outra mecânica (digitar de memória).
Candidato descartado por colisão: Applejack, já convertido
como **Apple Jack** (Sinclair Programs, abril de 1984, p. 50,
o mesmo type-in grafado com espaço no corpo da edição);
Banana Leap e Centipede Run foram descartados por o corpo da
edição provar que são de Spectrum, não ZX81. A pasta
reservada `the-bees-and-the-wasps/` foi renomeada para
`spelling-bee/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da resenha, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra um **desenho** no centro, entre o
  arbusto e a colmeia, com a **abelha** voando entre os dois,
  e **quatro cartões de grafia** embaixo: uma certa e três
  erradas. **O/P** e **A/Z** movem o cursor entre os cartões
  e **M** (ou fogo) confirma. No joystick 1, as direções e o
  fogo fazem o mesmo.
- **Nível fácil:** nome do desenho inteiro (ABELHA, PORCO,
  FLOR, CASA, BOLO, GATO), 30 s por pergunta.
  **Normal:** palavras de cinco letras (PEIXE, LIVRO, CHAVE,
  PORTA, TIGRE, ZEBRA), 25 s. **Difícil:** nome da parte do
  desenho que **pisca** (ASA, RABO, FOLHA, TELHA, VELA,
  BICO), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  grafia certa (“ERA …”).
- A **vespa** cruza o topo de tempos em tempos (aviso “VESPA
  VEM!”); se chegar à colmeia antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e o bolo de mel aparece.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta e o tempo com o mel (`TEMPO 25 MEL 2`).

## Adaptações declaradas

- Palavras e desenhos são próprios, em pt-BR sem acentos
  (6 por nível, 18 no total); as grafias erradas dos cartões
  são geradas trocando letras, trocando a vogal e apagando
  uma letra. Do original vêm o arbusto, a colmeia, a abelha
  voando entre os dois, selecionar a grafia, os três níveis
  (nomear o objeto, cinco letras, nomear a parte destacada)
  e o bolo ao acertar a maioria — aqui, o bolo de mel da
  vitória.
- A vespa que rouba tempo, o relógio por pergunta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/spelling-bee.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spelling-bee.wav` / `spelling-bee.cas` | `spelling-bee-basic.wav` / `spelling-bee-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spelling-bee-mono.wav` / `spelling-bee-mono.cas` | `spelling-bee-mono-basic.wav` / `spelling-bee-mono-basic.cas` |
| SG6 em blocos | `spelling-bee-sg6.wav` / `spelling-bee-sg6.cas` | `spelling-bee-sg6-basic.wav` / `spelling-bee-sg6-basic.cas` |

Na CG6, céu azul, abelha/colmeia/desenhos amarelos, arbusto e
chão verdes, vespa e cursor vermelhos. Na RG6, desenhos pretos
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
| `spelling-bee` | `$37CB` |
| `spelling-bee-basic` | `$39A9` |
| `spelling-bee-mono` | `$375A` |
| `spelling-bee-mono-basic` | `$3938` |
| `spelling-bee-sg6` | `$375E` |
| `spelling-bee-sg6-basic` | `$393C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a vespa cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
