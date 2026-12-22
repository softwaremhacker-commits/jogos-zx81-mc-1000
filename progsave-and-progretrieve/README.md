# Progsave and Progretrieve — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 328 da frente ZX 81 - MC 1000. Guarde o programa
acima do RAMTOP, carregue a sub-rotina da fita sem perder o
primeiro, traga o guardado de volta para 16509 e ajuste as
linhas se elas baterem — ou rode direto, se não houver choque.

## Origem e troca declarada

O cogitado reservado da sequência era **“Mercury and the
Sculptor”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Progsave and Progretrieve**, de **John Hardman**, de
  Welling, Kent;
- rotinas em código de máquina para **ZX-81**, type-in na
  ***Sinclair Programs***, **maio/junho de 1982**, **p. 36**;
- o corpo da edição confere a mecânica: o Progsave copia o
  programa presente na RAM para acima do RAMTOP, que é
  relocado para abrir espaço sem alterar o que já estiver
  acima (sem memória suficiente, volta ao BASIC); assim dá
  para carregar outro programa ou sub-rotinas da fita sem
  perder o primeiro, e o Progretrieve restaura o guardado em
  16509, à frente do carregado, apagando a cópia de cima e
  repondo o RAMTOP no valor anterior — podendo ser preciso
  renumerar, se os números de linha chocarem.

Anti-duplicado: slug `progsave-and-progretrieve`, título e
fonte foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres. Candidatos descartados pelo corpo da
edição: Cover the Box (é o Shut the Box já convertido), Word
Puzzler (caça-palavras já convertido), Stopwatch e Wizard Wiz
(programas de ZX80 no corpo da edição) e Errors and Mishaps
(seção de erratas, não programa). A pasta reservada
`cogitado-mercury-sculptor/` foi renomeada para
`progsave-and-progretrieve/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 programas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A tela é o mapa da memória: à esquerda a **fita** com a
  sub-rotina, à direita a área **acima do RAMTOP** e embaixo
  a **RAM** a partir de 16509, com a cópia viajando entre a
  RAM e o alto. Cada programa pede quatro operações na ordem,
  escolhidas entre **quatro cartões** embaixo: **SALVAR**
  (copiar acima do RAMTOP), **CARREGA** (carregar a
  sub-rotina da fita), **TRAZER** (restaurar o guardado em
  16509, à frente da sub-rotina) e **AJUSTA** (renumerar, se
  as linhas baterem) ou **RODAR** (sem choque). **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** nunca há choque de linhas, 30 s por
  operação. **Normal:** choque às vezes, 25 s. **Difícil:**
  sempre há choque, 20 s. O aviso no topo diz o passo
  (“GUARDE ACIMA”, “CARREGUE A SUB”, “TRAGA DE VOLTA”,
  “LINHAS BATEM” ou “SEM CHOQUE”).
- Acertar a operação vale **25 + 10 por nível + segundos
  restantes / 2**; errar ou deixar o tempo acabar custa uma
  vida, mostra a operação certa (“ERA …”) e o programa se
  perde.
- A **fita que enrola** cruza o topo de tempos em tempos
  (aviso “FITA VEM!”); se atravessar antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 programas prontos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, programas/cota e vidas, o passo
  atual e o tempo com os programas prontos
  (`TEMPO 25 PROG 2`).

## Adaptações declaradas

- Do original vêm copiar o programa para acima do RAMTOP,
  carregar a sub-rotina da fita sem perder o primeiro,
  restaurar o guardado em 16509 à frente do carregado,
  apagar a cópia de cima e renumerar se os números de linha
  chocarem. Os nomes dos cartões são traduções curtas das
  operações (SALVAR, CARREGA, TRAZER, AJUSTA, RODAR, APAGA).
- A ordem fixa de quatro operações por programa, os cartões
  de escolha, a fita que enrola e rouba tempo, o relógio por
  operação, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/progsave-and-progretrieve.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `progsave-and-progretrieve.wav` / `progsave-and-progretrieve.cas` | `progsave-and-progretrieve-basic.wav` / `progsave-and-progretrieve-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `progsave-and-progretrieve-mono.wav` / `progsave-and-progretrieve-mono.cas` | `progsave-and-progretrieve-mono-basic.wav` / `progsave-and-progretrieve-mono-basic.cas` |
| SG6 em blocos | `progsave-and-progretrieve-sg6.wav` / `progsave-and-progretrieve-sg6.cas` | `progsave-and-progretrieve-sg6-basic.wav` / `progsave-and-progretrieve-sg6-basic.cas` |

Na CG6, fundo azul, molduras e programa amarelos, sub-rotina
e fita vermelhas, chão verde. Na RG6, o mapa preto sobre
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
| `progsave-and-progretrieve` | `$3543` |
| `progsave-and-progretrieve-basic` | `$3721` |
| `progsave-and-progretrieve-mono` | `$34D2` |
| `progsave-and-progretrieve-mono-basic` | `$36B0` |
| `progsave-and-progretrieve-sg6` | `$3477` |
| `progsave-and-progretrieve-sg6-basic` | `$3655` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a fita enrolar e roubar tempo,
  salva, erra de propósito, completa os 6 programas da cota
  pelo teclado, deixa o tempo esgotar, além de pausa, cota
  10, nível difícil com choque e derrota pelo joystick 1:
  - CG6: **108/108**;
  - RG6: **109/109** (checagem extra preto sobre branco);
  - SG6: **108/108**.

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
