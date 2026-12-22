# Catch 25 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 319 da frente ZX 81 - MC 1000. A luva corre pelo
campo esquerdo enquanto a bola cai na diagonal — pegue na
luva antes que ela bata na grama, e cuidado com o vento.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shepherd and
the Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Catch 25, or Playing Left Field**, de **M. Hampson**,
  type-in para **ZX81**;
- publicado na seção **Just for Fun** da revista ***SYNC***
  vol. **2** nº **5**, **setembro/outubro de 1982**, pp.
  **20 e 22** (a seção traz Zap, Blaster, Catch 25, Bombs
  Away! e Grand Prix, catalogada como ZX81 no
  Timex/Sinclair Computers);
- a descrição pública confere a mecânica: a luva de pegar
  aparece como um **U**, a bola desce na diagonal e o jogador
  se move com as quatro setas para pegá-la na luva; pegar
  muda o desenho para asterisco e o placar, no topo da tela,
  é o total de pegadas em **25 bolas**.

Anti-duplicado: slug `catch-25`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes `catch25`, `catch 25` e
`playing-left-field` — livres, e nenhum outro jogo da seção
Just for Fun da SYNC v2 n5 (pp. 20 e 22) estava convertido.
A pasta reservada `cogitado-shepherd-lion/` foi renomeada
para `catch-25/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pegadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada bola nasce no topo, sobre a arquibancada, e cai **na
  diagonal**: uma casa para baixo e uma para a direita por
  passo. A **luva U** começa no campo esquerdo; **O/P** e
  **A/Z** movem a luva nas quatro direções e **M** (ou fogo)
  faz a luva **saltar duas casas** para cima. No joystick 1,
  as direções e o fogo fazem o mesmo.
- O **marcador amarelo na grama** mostra onde a bola vai
  cair se nada mudar — mas o **vento** pode deslocar a bola
  uma casa no meio da queda (aviso “VENTO!”).
- Pegar vale **100 + 25 por nível + 10 por casa de altura**
  da pegada; deixar a bola cair na grama custa uma vida. O
  contador mostra a bola atual de **25** (“BOLA 1/25”).
- **Nível fácil:** queda lenta. **Normal:** queda média.
  **Difícil:** queda rápida.
- **Cota:** 6 pegadas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, pegadas/cota e vidas, a bola atual
  e o aviso de vento.

## Adaptações declaradas

- Do original vêm a luva U, a bola caindo na diagonal, mover
  nas quatro direções, o asterisco da pegada e o total de 25
  bolas com placar de pegadas.
- O marcador de queda na grama, o vento que desloca a bola,
  o salto da luva com M/fogo, arquibancada, poste e grama,
  pontos por altura, vidas, cota e bônus são acréscimos do
  padrão da frente; a cota de 6/10 pegadas encerra a partida
  antes das 25 bolas quando cumprida.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/catch-25.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `catch-25.wav` / `catch-25.cas` | `catch-25-basic.wav` / `catch-25-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `catch-25-mono.wav` / `catch-25-mono.cas` | `catch-25-mono-basic.wav` / `catch-25-mono-basic.cas` |
| SG6 em blocos | `catch-25-sg6.wav` / `catch-25-sg6.cas` | `catch-25-sg6-basic.wav` / `catch-25-sg6-basic.cas` |

Na CG6, céu azul, bola e marcador amarelos, luva e
arquibancada vermelhas, grama verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `catch-25` | `$2EDF` |
| `catch-25-basic` | `$30BD` |
| `catch-25-mono` | `$2E8D` |
| `catch-25-mono-basic` | `$306B` |
| `catch-25-sg6` | `$2E1B` |
| `catch-25-sg6-basic` | `$2FF9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  luva/bola, salta com M, persegue o marcador de queda,
  pega e deixa cair de propósito, fecha a cota de 6 pegadas
  pelo teclado (com vento e vida extra na metade), além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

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
