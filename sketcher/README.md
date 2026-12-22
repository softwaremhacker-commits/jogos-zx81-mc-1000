# Sketcher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 319 da frente ZX 81 - MC 1000. O lápis desenha o
traço atrás de você: ligue a estrela sem gastar a tinta toda
e sem bater na borda, que apaga o desenho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shepherd Boy and
the Wolf”** (fábula de Esopo, o menino que gritava lobo).
Não foi localizada edição ZX81/TS1000 confirmada desse título
— só a fábula (a mesma já entrara como cogitado “The Boy Who
Cried Wolf” em sequência anterior, com outro substituto).
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Sketcher**, de **Stuart Foley**, type-in para **ZX81 1K**;
- publicado em ***Sinclair Programs***, **julho/agosto de
  1982**, **p. 46**;
- o corpo da edição confere a mecânica: programa simples de
  desenhar com as teclas de cursor; ao começar, o ponto já
  sai desenhando; **U** passa a apagar (o ponto piscando
  apaga o que atravessa) e **P** volta a desenhar; se o ponto
  bater na borda da tela, o programa para e o desenho se
  perde — a revista recomenda desenhar uma moldura antes.

Anti-duplicado: slug `sketcher`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. O **Etch-a-Sketch** já convertido é outro título,
de outra fonte e outra mecânica. Candidatos descartados na
mesma edição, conferindo o corpo: **Ol' Faithful** (p. 41) é
programa de **ZX80**, não ZX81; **Cover the Box** (p. 42) é o
jogo Shut the Box, já convertido como **Shut the Box**; e o
**Fire Brigade** do sumário (p. 28) é, no corpo, o **Fire
Escape** já convertido. A pasta reservada
`cogitado-shepherd-boy/` foi renomeada para `sketcher/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 14 estrelas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o lápis pela grade 20×10, deixando
  o traço atrás. **M** (ou fogo) alterna **lápis/borracha**:
  com a borracha, passar sobre o traço apaga. No joystick 1,
  as direções e o fogo fazem o mesmo.
- Desenhar **gasta tinta** (1 por passo); apagar **devolve
  tinta** (1 por casa apagada) e pegar a **estrela** repõe
  tinta e vale **50 + 25 por nível** pontos. Os **blocos**
  barram o caminho.
- Bater na **borda** custa uma vida e apaga o desenho, como
  no original; ficar **sem tinta** também custa uma vida.
- **Nível fácil:** tinta 90 e poucos blocos. **Normal:**
  tinta 70. **Difícil:** tinta 50 e mais blocos.
- **Cota:** 8 estrelas (padrão) ou 14. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, estrelas/cota e vidas, o modo
  (lápis ou borracha) e a tinta (`TINTA 86 EST 0`).

## Adaptações declaradas

- O original é um brinquedo de desenhar sem objetivo; aqui
  vira jogo de ligar estrelas com o lápis, com tinta que
  gasta ao desenhar e volta ao apagar e ao pegar estrela,
  blocos que barram o caminho, pontos, vidas, cota e bônus —
  acréscimos do padrão da frente. Do original vêm o desenho
  com cursor, o modo apagar que apaga o que atravessa e a
  borda que encerra e perde o desenho.
- O alternar lápis/borracha é **M/fogo** no lugar de U/P do
  original, pois P já move para a direita no MC-1000.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sketcher.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sketcher.wav` / `sketcher.cas` | `sketcher-basic.wav` / `sketcher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sketcher-mono.wav` / `sketcher-mono.cas` | `sketcher-mono-basic.wav` / `sketcher-mono-basic.cas` |
| SG6 em blocos | `sketcher-sg6.wav` / `sketcher-sg6.cas` | `sketcher-sg6-basic.wav` / `sketcher-sg6-basic.cas` |

Na CG6, fundo azul, traço amarelo, lápis e blocos vermelhos e
estrela verde. Na RG6, desenho preto sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sketcher` | `$2FE3` |
| `sketcher-basic` | `$31C1` |
| `sketcher-mono` | `$2FD5` |
| `sketcher-mono-basic` | `$31B3` |
| `sketcher-sg6` | `$3015` |
| `sketcher-sg6-basic` | `$31F3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  lápis/estrela e navega por busca de caminho desviando dos
  blocos: desenha gastando tinta, apaga devolvendo tinta,
  pega estrela, bate na borda de propósito, fecha a cota de
  8 estrelas pelo teclado, deixa a tinta acabar, além de
  pausa, cota 14, nível difícil e derrota pelo joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
