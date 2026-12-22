# Block Move — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 357 da frente ZX 81 - MC 1000. Um bloco de
memória precisa ser movido pela placa até o contorno alvo,
desviando das células protegidas: transferir fora do alvo
corrompe os dados e custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bee and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Block Move** (seção Toolbox Trio), type-in **ZX81** de
  **Winfried Steinmuller**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1984**, página **16**;
- o índice de type-ins da revista codifica o programa como
  utilitário ZX81 em código de máquina — a rotina clássica
  de mover um bloco de memória de um endereço a outro
  (família LDIR/LDDR do Z80).

Anti-duplicado: slug `block-move`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Block Stop,
Blockout, Train Block e How Many Blocks já convertidos são
outros jogos, de outras fontes. A pasta reservada
`cogitado-bee-dog/` foi renomeada para `block-move/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da função
pública do utilitário, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 painéis), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada painel é uma placa de memória 20×10: o **bloco**
  retangular começa à esquerda, o **contorno alvo** fica à
  direita e as **células protegidas** vermelhas barram a
  passagem do bloco (ele não pode sobrepô-las). As
  protegidas nunca fecham o caminho em L da origem ao
  alvo, então todo painel tem solução.
- **O/P** e **A/Z** movem o bloco uma célula por vez e
  **M** (ou fogo) executa a transferência: exatamente
  sobre o alvo, pontua; fora do alvo, corrompe e custa
  uma vida. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível A:** fácil com bloco 5×3, 4 protegidas e 45 s
  por painel; normal com bloco 4×2, 7 protegidas e 35 s;
  difícil com bloco 3×2, 10 protegidas e 30 s.
- O **verificador** cruza o topo da placa de tempos em
  tempos e, ao chegar ao outro lado, rouba **5 s** do
  relógio. Acerto vale 100 + 25 por nível + segundos
  restantes; transferência fora do alvo ou tempo esgotado
  custa uma vida.
- **Cota:** 3 painéis (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, painéis/cota, vidas e tempo; as
  linhas de informação mostram tamanho do bloco e painel
  (`BLOCO 5X3 P1`) e coordenadas do alvo e movimentos
  (`ALVO 12/3 M11`).

## Adaptações declaradas

- O utilitário original virou partida solo curta: placa
  desenhada como chip, bloco retangular móvel, contorno
  alvo, células protegidas, verificador que rouba tempo,
  níveis, tempo por painel, pontos, vidas, cota e bônus
  são acréscimos do padrão da frente. Do original vêm o
  título e a ideia central: mover um bloco de memória de
  uma posição a outra sem corromper o que está no caminho.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/block-move.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `block-move.wav` / `block-move.cas` | `block-move-basic.wav` / `block-move-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `block-move-mono.wav` / `block-move-mono.cas` | `block-move-mono-basic.wav` / `block-move-mono-basic.cas` |
| SG6 em blocos | `block-move-sg6.wav` / `block-move-sg6.cas` | `block-move-sg6-basic.wav` / `block-move-sg6-basic.cas` |

Na CG6, placa azul, borda do chip e textos amarelos, bloco
xadrez verde/vermelho, alvo e protegidas vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos (dígitos 3×3 próprios).

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da placa
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `block-move` | `$35C7` |
| `block-move-basic` | `$37A5` |
| `block-move-mono` | `$3550` |
| `block-move-mono-basic` | `$372E` |
| `block-move-sg6` | `$35F7` |
| `block-move-sg6-basic` | `$37D5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  resolve cada painel por busca em largura (BFS) sobre as
  posições válidas do bloco, conferindo caminho existente,
  protegidas/bloco/alvo na grade, verificador roubando
  tempo, transferência fora do alvo, metade com vida
  extra, cota pelo teclado, tempo esgotado, pausa, cota 5,
  nível difícil e painel resolvido e derrota pelo
  joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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
