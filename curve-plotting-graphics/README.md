# Curve-plotting Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 444 da frente ZX 81 - MC 1000.
Traçar curvas: sorteados A, B e X, T ou
COS, o jogador escolhe entre quatro cartões
o Y da cartesiana, o X+Y da paramétrica ou
o R da polar, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Semifinalists Apprentice and the Rat”**. Não
foi localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Curve-plotting Graphics**, de **Richard
  Booth**, type-in ZX81 na revista **SYNC**,
  vol. 2, nº 6, novembro/dezembro de **1982**,
  páginas **29–35** (catalogado no
  Timex/Sinclair Computers como ZX81,
  type-in program);
- a descrição pública diz: traçar curvas tem
  muitas aplicações — um osciloscópio é um
  traçador de curvas que mostra tensões que
  variam no tempo — e o programa permite usar
  os Timex/Sinclair como traçadores, com as
  representações **cartesiana, cartesiana
  paramétrica, polar e polar paramétrica**
  (exemplo polar: o padrão de radiação de uma
  antena); exige a ROM de 8K e usa gráficos
  de pixel — não é programa só de Spectrum
  nem de ZX80.

Anti-duplicado: slug `curve-plotting-graphics`,
título e fonte revista+edição+páginas foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (`curve-fit`,
`sine-curves`, `cascading-sine-curves` e
`plotting-sine-curves` são outros títulos já
convertidos; SYNC v2n6 pp. 29–35 sem uso
anterior). A pasta reservada
`cogitado-semifinalists-apprentice-rat/` foi
renomeada para `curve-plotting-graphics/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada sorteia um dos **3 tipos** de
  curva: **cartesiana** `Y=A.X+B` (A de 2 a 6,
  B de 1 a 9, X de 2 a 9; pede o Y),
  **paramétrica** `X=A.T Y=B.T` (A de 2 a 5,
  B de 1 a 4, T de 2 a 6; pede X+Y) ou
  **polar** `R=A+B.COS` (A de 8 a 15, B de 2
  a 6, COS −1, 0 ou 1; pede o R). O ponto é
  multiplicação na tela.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com valores embaralhados e
  distratores vizinhos pelo passo do tipo
  (3 ou 2); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas curvas paramétrica e polar.
  **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa original é um utilitário: usa o
  ZX81 como traçador de curvas/osciloscópio
  nas representações cartesiana, cartesiana
  paramétrica, polar e polar paramétrica.
  Virou partida solo curta: quiz de 4 cartões
  sobre três dessas representações (a polar
  paramétrica ficou fora, declarado), com
  equações simples sorteadas, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Do original vêm o traçar curvas e
  os nomes das representações; A, B, X, T e
  COS variam por sorteio para a conta mudar.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/curve-plotting-graphics.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `curve-plotting-graphics.wav` / `.cas` | `curve-plotting-graphics-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `curve-plotting-graphics-mono.wav` / `.cas` | `curve-plotting-graphics-mono-basic.wav` / `.cas` |
| SG6 em blocos | `curve-plotting-graphics-sg6.wav` / `.cas` | `curve-plotting-graphics-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `curve-plotting-graphics` | `$315D` |
| `curve-plotting-graphics-basic` | `$333B` |
| `curve-plotting-graphics-mono` | `$3180` |
| `curve-plotting-graphics-mono-basic` | `$335E` |
| `curve-plotting-graphics-sg6` | `$3301` |
| `curve-plotting-graphics-sg6-basic` | `$34DF` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê o tipo da curva e A/B/X/T/COS
  sorteados, recalcula o valor certo
  (A.X+B, (A+B).T ou A+B.COS), confere faixas
  e distratores distintos e positivos, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
