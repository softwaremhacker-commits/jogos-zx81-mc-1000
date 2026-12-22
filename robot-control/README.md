# Robot Control — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 571 da frente ZX 81 - MC 1000. Solto numa arena
de um mundo dominado por robôs, fuja do robô que persegue
você e plante minas no caminho dele: vencido o primeiro,
dois são soltos; depois três, e assim por diante.

## Origem e troca declarada

O cogitado reservado da sequência era **“Pilotrockmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Robot Control**, de **Simon Lane**, type-in para
  **ZX81 16K** com rotinas em código de máquina;
- revista ***Popular Computing Weekly***, vol. 1, nº **11**,
  **1 de julho de 1982**, p. **8**;
- o corpo da edição confere a máquina e a mecânica: num
  mundo dominado por robôs, uma loteria mundial escolhe
  quem compete nos Jogos; com um transmissor de rádio
  implantado, o jogador é solto numa arena e um robô o
  persegue — a mina no caminho do robô o destrói, o
  respiro é breve, e vencido o primeiro robô dois são
  soltos na arena, depois três, e assim por diante. Não é
  Spectrum nem ZX80. O anúncio da fita da própria revista
  (25 de novembro de 1982) confirma o autor, Simon Lane, e
  o jogo de 16K para o ZX81 com rotinas em código de
  máquina que tornam a luta contra os robôs mais mortal.

Anti-duplicado: slug `robot-control`, título, variantes
com e sem hífen e fonte+edição+página foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência 571 —
livres. É distinto de *Robots*, *Robot Missile*, *Robot
Invaders* e *Robotics on a Budget*, já convertidos.
Candidatos descartados pelo corpo da edição: Crazybugs e
Cyberzone são de TS2068 (resenha na SYNC, vol. 4, nº 2), e
Ack-Ack Attack e African Seeds são de Spectrum (ZX
Computing). A pasta reservada
`cogitado-pilotrockmen-apprentice-rat/` foi renomeada para
`robot-control/` só após confirmar que o destino estava
livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 robôs destruídos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou as direções do joystick 1) move o humano
  pela arena de **20×10** casas, com pilares que bloqueiam
  o passo e portões nos cantos, de onde os robôs saem.
  **M** (ou fogo) planta uma **mina** nos seus pés, do
  estoque da onda.
- Os robôs **perseguem na diagonal**, um passo de cada vez
  em direção a você. Robô que chega a **1 casa da mina** a
  detona e explode — e robôs a 1 casa da mina também vão
  junto. Dois robôs que colidem na mesma casa se destroem
  mutuamente. A mina não machuca você.
- **Ondas de 1, 2, 3… robôs** (teto de 6 por onda), como
  no original. Limpar a onda vale 50 mais 10 por número da
  onda; robô explodido na mina vale 100, na colisão 50, e
  sobreviver vale 1 ponto por segundo.
- **Nível:** fácil tem robô lento, estoque de minas de
  robôs+3 e prazo de 90 s por onda; normal, robôs+2 e
  75 s; difícil, robô rápido, robôs+1 e 60 s. Robô que
  encosta em você, ou o prazo da onda estourado, custa uma
  vida e repete a onda.
- **Cota:** 12 robôs destruídos (padrão) ou 20. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, destruídos/cota e vidas; as
  linhas de informação mostram onda e robôs vivos
  (`ONDA 2 ROBOS 2`) e minas e prazo (`MINAS 5 T75`).

## Adaptações declaradas

- Do original vêm o mundo dominado por robôs, a loteria, a
  arena, o robô perseguidor, a mina que o destrói no
  caminho e as ondas crescentes de 1, 2, 3… robôs. A
  arena 20×10 com pilares e portões nos cantos, a
  perseguição na diagonal, a mina de proximidade plantada
  nos pés com estoque por onda, o teto de 6 robôs por
  onda, a colisão robô × robô, o prazo por onda, a cota de
  12/20, os níveis, as vidas, os pontos e o bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/robot-control.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `robot-control.wav` / `robot-control.cas` | `robot-control-basic.wav` / `robot-control-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `robot-control-mono.wav` / `robot-control-mono.cas` | `robot-control-mono-basic.wav` / `robot-control-mono-basic.cas` |
| SG6 em blocos | `robot-control-sg6.wav` / `robot-control-sg6.cas` | `robot-control-sg6-basic.wav` / `robot-control-sg6-basic.cas` |

Na CG6, arena azul, humano, brilhos e textos amarelos,
robôs e pilares vermelhos, minas e portões verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `robot-control` | `$3811` |
| `robot-control-basic` | `$39EF` |
| `robot-control-mono` | `$37D3` |
| `robot-control-mono-basic` | `$39B1` |
| `robot-control-sg6` | `$3797` |
| `robot-control-sg6-basic` | `$3975` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera o robô chegar a 3 casas, planta a mina e foge até
  ela detonar — fecha a cota de 12 robôs pelo teclado
  (ondas de 1 a 5, vida extra na metade), destrói um robô
  pelo joystick 1 e perde as vidas parado no centro da
  arena, além de pausa, cota 20 e Q inerte:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
