# Turtle Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 363 da frente ZX 81 - MC 1000. Comande a
tartaruga com caneta: gire, avance e baixe a caneta para
traçar a figura-alvo inteira antes que a tinta e os
movimentos acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Turtle Graphics**, type-in **ZX81/TS1000**;
- revista ***SYNC***, volume 2, número 6, edição de
  **novembro/dezembro de 1982**, páginas **25–26**;
- o corpo da edição confere a mecânica: a tartaruga tem
  posição, ângulo e caneta (cima/baixo) e obedece aos
  comandos **F** (frente), **R/L** (gira direita/esquerda) e
  **U/D** (caneta cima/baixo), digitados numa cadeia de
  comandos; os exemplos do artigo desenham um quadrado e uma
  estrela de cinco pontas girando 144 graus.

Anti-duplicado: slug `turtle-graphics`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados pelo corpo das edições: Paintpad, Clearance e
Generate (Spectrum, apesar do sumário da *Sinclair
Programs* de setembro/outubro de 1982), Alphabet Sort (já
convertido como Alphabetical Sorting, mesma página), Fire
Brigade do sumário (no corpo é Fire Escape, já convertido) e
Cover the Box (repete a mecânica de Shut the Box, já
convertido). A pasta reservada `cogitado-wolf-mouse/` foi
renomeada para `turtle-graphics/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 figuras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **A** avança uma casa na direção do rumo (o **F** do
  original), **O/P** gira a tartaruga para a esquerda/direita
  (**L/R**, giros de 90 graus), **Z** sobe e baixa a caneta
  (**U/D**) e **M** (ou fogo) é a borracha. No joystick 1,
  cima avança, esquerda/direita gira, baixo alterna a caneta
  e o fogo apaga. A mensagem mostra rumo e caneta (ex.:
  `LESTE BAIXO`).
- Baixar a caneta **pinta a casa atual**. Andar com a caneta
  baixa gasta **1 de tinta por casa** (repintar também gasta);
  pintar **fora da figura** gasta tinta extra (1, ou 2 no
  difícil) e deixa um X vermelho. A borracha apaga o X sob a
  tartaruga, devolve 1 de tinta e vale 2 pontos. Com a caneta
  cima, a tartaruga deixa só um rastro.
- **Figuras** em rodízio: quadrado, casa, losango, seta,
  estrela e ziguezague, desenhadas em verde para traçar.
  Cada casa do alvo pintada vale 10 pontos; fechar a figura
  vale 200 mais 5 por tinta restante.
- **Tinta e movimentos** por figura conforme o nível: tinta
  = casas da figura + 18/10/5 e movimentos = 4× casas +
  90/60/35 (fácil/normal/difícil). Avançar, baixar a caneta e
  apagar gastam movimento; girar é grátis. Tinta ou
  movimentos zerados antes de fechar a figura custam uma
  vida.
- **Cota:** 4 figuras (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, figuras/cota e vidas; as linhas de
  informação mostram a figura e o progresso (`QUADRADO 8/30`)
  e tinta/movimentos (`TINTA 39 MOV 197`).

## Adaptações declaradas

- A cadeia de comandos digitada do original virou comando
  direto por tecla (A/O/P/Z), com giros de 90 graus numa
  grade 20×10 em vez de ângulo livre e trigonometria.
- As figuras-alvo para traçar, a tinta e os movimentos
  limitados, a borracha, os níveis, a cota de 4/6 figuras,
  vidas, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm a tartaruga, os
  comandos F/R/L/U/D e o desenho por caneta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/turtle-graphics.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `turtle-graphics.wav` / `turtle-graphics.cas` | `turtle-graphics-basic.wav` / `turtle-graphics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `turtle-graphics-mono.wav` / `turtle-graphics-mono.cas` | `turtle-graphics-mono-basic.wav` / `turtle-graphics-mono-basic.cas` |
| SG6 em blocos | `turtle-graphics-sg6.wav` / `turtle-graphics-sg6.cas` | `turtle-graphics-sg6-basic.wav` / `turtle-graphics-sg6-basic.cas` |

Na CG6, papel amarelo, moldura e tinta azul, alvo verde,
tartaruga e erros vermelhos. Na RG6, desenhos pretos sobre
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
| `turtle-graphics` | `$3674` |
| `turtle-graphics-basic` | `$3852` |
| `turtle-graphics-mono` | `$3623` |
| `turtle-graphics-mono-basic` | `$3801` |
| `turtle-graphics-sg6` | `$35C7` |
| `turtle-graphics-sg6-basic` | `$37A5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e o estado das casas e busca em largura a casa-alvo
  mais perto, levantando e baixando a caneta — fecha a cota
  de 4 figuras pelo teclado e uma figura pelo joystick 1,
  além de pintar fora, borracha, pausa, cota 6 e derrota por
  tinta:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
