# Star Eater — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 332 da frente ZX 81 - MC 1000. A nave Y pousa nas
estrelas e soma pontos enquanto fica nelas — mas a nave M
caçadora vem atrás, e ser pego pousado custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Star Eater** (no sumário, **Stareater**), de **Adrian
  Mansell**, type-in para o **ZX81 sem expansão (1K)**;
- publicado na ***Sinclair Programs***, **janeiro/fevereiro
  de 1983**, **p. 8**;
- o corpo da edição confere a mecânica: pousar a nave “Y”
  numa das estrelas da tela e ficar nela o máximo possível;
  outra nave, “M”, persegue o jogador e torna impossível
  ficar parado — em movimento, de estrela em estrela, ela só
  rebate, mas se alcançar a nave pousada numa estrela,
  destrói; controle pelas cursor keys e dificuldade
  crescente ao longo da partida.

Anti-duplicado: slug `star-eater`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados ao conferir o corpo das
edições: Paintpad, Clearance e Generate são de Spectrum;
Stopwatch e Ol’Faithful são de ZX80; Cover the Box é o Shut
the Box já convertido; Fire Brigade é o Fire Escape já
convertido; Multiplication é o Multiplication Train já
convertido. A pasta reservada `cogitado-man-fox/` foi
renomeada para `star-eater/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (30 ou 50 pontos de estrela), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem a nave **Y** pela grade 20×10, onde
  brilham **3 estrelas**. Pousar numa estrela soma **1 ponto
  de estrela** (e 10 no placar) a cada instante pousado;
  após **10 pontos** a estrela é comida (+25) e renasce em
  outro lugar — estrela acabando fica vermelha.
- A nave **M** caçadora persegue você sem parar, cada vez
  mais rápida conforme os pontos sobem (e mais rápida ainda
  nos níveis normal e difícil). Se ela alcançar você
  **pousado**, perde uma vida; se alcançar **fora** da
  estrela, ela **rebate** para longe (+15) e fica
  atordoada por um instante. Com você pousado, o M
  acelera — ficar na estrela é impossível por muito tempo.
- **M** (ou fogo) arma o **impulso**: o próximo passo anda
  2 casas; depois ele recarrega por alguns segundos.
- **Cota:** 30 pontos de estrela (padrão) ou 50. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pontos de estrela/cota e vidas; a
  linha de estado mostra se está pousado e a distância do M.

## Adaptações declaradas

- Do original vêm pousar na estrela para somar, o caçador M
  que destrói quem está pousado e só rebate em quem está em
  trânsito, e a dificuldade crescente.
- As 3 estrelas simultâneas, a estrela comida que renasce
  após 10 pontos, o impulso de 2 casas, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/star-eater.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-eater.wav` / `star-eater.cas` | `star-eater-basic.wav` / `star-eater-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-eater-mono.wav` / `star-eater-mono.cas` | `star-eater-mono-basic.wav` / `star-eater-mono-basic.cas` |
| SG6 em blocos | `star-eater-sg6.wav` / `star-eater-sg6.cas` | `star-eater-sg6-basic.wav` / `star-eater-sg6-basic.cas` |

Na CG6, espaço azul, nave Y e estrelas amarelas, caçador M e
estrela acabando vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `star-eater` | `$331A` |
| `star-eater-basic` | `$34F8` |
| `star-eater-mono` | `$32EC` |
| `star-eater-mono-basic` | `$34CA` |
| `star-eater-sg6` | `$32B0` |
| `star-eater-sg6-basic` | `$348E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que move
  a nave nas quatro direções, arma o impulso, pousa na
  estrela e pontua, foge e espera o rebote do caçador fora
  da estrela, é pego pousado e perde vida, fecha a cota de
  30 pontos fugindo quando o M se aproxima, além de pausa,
  cota 50, nível difícil e derrota pelo joystick 1:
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
