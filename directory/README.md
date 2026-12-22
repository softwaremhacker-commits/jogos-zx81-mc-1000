# Directory — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 366 da frente ZX 81 - MC 1000. As prateleiras
estão cheias de fitas cassete, a luz do gravador passeia
— e um ímã cruza o topo para roubar seu tempo enquanto
você procura a fita pedida no catálogo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pig and the
Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula;
**Pig Latin Generator**, **Rat Invasion**, **Sewer Rat** e
**Rat Race**, já convertidos na frente, são outros
títulos. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Directory** (“ZX-81 Tape Directory”), de **James
  Calderwood**, type-in ZX81 na ***ZX Computing***,
  **outubro/novembro de 1982**, **p. 108**;
- o sumário da edição anuncia “ZX-81 Tape Directory 108”
  e o índice de type-ins da revista classifica o programa
  como utilitário ZX81 em BASIC — não é type-in só de
  Spectrum nem de ZX80 (o corpo da edição foi conferido
  contra as armadilhas do brief).

Anti-duplicado: slug `directory`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen (`diretorio`, `tape-directory`) — livres.
Candidatos descartados por colisão de título/conceito já
convertido: Anagrams (já há **Anagram**), Four in a Row
(já há **Connect Four**), Fireman (já há **The
Fireman**), Circle (já há **The Circle Game**), Currency
Conversion (já há **Currency Converter**) e Equations
(já há **Equation Solver**). A pasta reservada
`cogitado-pig-rat/` foi renomeada para `directory/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fitas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada pede uma **fita pelo nome e pelo contador**
  (ex.: “FITA CASA / CONTADOR 50”) e mostra **quatro
  cartões** embaixo: um certo, dois com o mesmo nome e
  contador vizinho e um com outro nome e o mesmo
  contador. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** contador de 10 em 10 (30–70), vizinho
  a 20 de distância, 30 s por rodada. **Normal:** de 5 em
  5 (20–80), vizinho a 10, 25 s. **Difícil:** qualquer
  contador (12–87), vizinho a apenas 1, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a fita certa (“ERA …”).
- O **ímã** cruza o topo de tempos em tempos (aviso
  “IMA VEM!”); se chegar ao fim antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 fitas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fitas/cota e vidas; as
  prateleiras de fitas e o gravador compõem a cena.

## Adaptações declaradas

- O utilitário original de catálogo de fitas virou jogo:
  pedido por nome e contador, cartões vizinhos, nomes de
  fita e faixas de contador são próprios, em pt-BR sem
  acentos. Do original vêm o tema — o diretório de fitas
  do ZX81 — e o título.
- O ímã que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/directory.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `directory.wav` / `directory.cas` | `directory-basic.wav` / `directory-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `directory-mono.wav` / `directory-mono.cas` | `directory-mono-basic.wav` / `directory-mono-basic.cas` |
| SG6 em blocos | `directory-sg6.wav` / `directory-sg6.cas` | `directory-sg6-basic.wav` / `directory-sg6-basic.cas` |

Na CG6, fundo azul, prateleiras verdes, fitas amarelas e
vermelhas e cartões amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `directory` | `$3382` |
| `directory-basic` | `$3560` |
| `directory-mono` | `$3311` |
| `directory-mono-basic` | `$34EF` |
| `directory-sg6` | `$323A` |
| `directory-sg6-basic` | `$3418` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere prateleiras e fitas na
  grade, espera o ímã cruzar e roubar tempo, acerta e
  erra de propósito, fecha a cota de 6 fitas pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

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
