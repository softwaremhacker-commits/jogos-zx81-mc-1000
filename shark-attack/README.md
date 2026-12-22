# Shark Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 572 da frente ZX 81 - MC 1000. Comande a base de
mísseis nos subúrbios de Atlantis: o tubarão circula no topo
do mar, do outro lado de uma correnteza forte e imprevisível,
e você tem 20 mísseis e três silos para destruí-lo — e aos
que vierem depois dele.

## Origem e troca declarada

O cogitado reservado da sequência era **“Goldhillmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Shark Attack**, type-in **ZX81 16K**;
- revista ***Popular Computing Weekly***, vol. 1, n. 10,
  **24 de junho de 1982**, página **8**;
- o corpo da edição confere a mecânica: o jogador é o
  comandante de uma base de mísseis nos subúrbios de
  Atlantis e deve destruir o máximo de tubarões com **20
  mísseis**; comanda **três silos numerados** e escolhe o
  ponto de tiro pelas teclas correspondentes; o tubarão
  circula no topo da tela, do outro lado de uma correnteza
  forte e imprevisível; o programa usa uma rotina de desenho
  em código de máquina e mostra uma avaliação ao final.

Anti-duplicado: slug `shark-attack`, variante sem hífen,
título e fonte revista+edição+página foram conferidos nos
três catálogos (principal, faixa B e faixa C), em `repo/` e
em todas as pastas `sequencia-*/` — livres. Candidatos
descartados: Robot Control (colisão declarada: fechou a
sequência 571, e a pasta em andamento na 572 foi apagada),
Icabod the Evil Frog, Bouncing Ball, Roll a Ball, Mole
Attack e Cavern Blaster (o corpo da Sinclair Programs de
agosto de 1984 prova que são de Spectrum, apesar do sumário).
A pasta reservada `cogitado-goldhillmen-apprentice-rat/` foi
renomeada na primeira tentativa e apagada na colisão; esta
pasta `shark-attack/` nasceu só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 tubarões), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe o silo (esquerda, centro, direita; o
  escolhido fica verde na CG6) e **M** (ou fogo) dispara.
  No joystick 1, esquerda/direita e fogo fazem o mesmo. Só
  um míssil voa por vez.
- O míssil sobe reto, mas a **faixa de correnteza** (as
  marcas verdes no meio do mar) o desvia **1 casa por linha**
  no sentido mostrado na linha de informação (`CORR>`,
  `CORR<` ou `CORR0`); o sentido muda com o tempo, sem aviso
  além da mensagem “CORRENTE MUDA!”. Compense a deriva e o
  movimento do tubarão antes de atirar.
- Acerto a até 1 casa do tubarão vale **100 pontos**; o
  próximo tubarão nasce do outro lado, um pouco mais rápido.
- **Cota:** 6 tubarões (padrão) ou 10, com os **20 mísseis**
  da patrulha. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300, mais 100 por
  vida restante, 10 por míssil que sobrar e 2 por segundo.
- Ficar sem mísseis ou deixar o tempo da patrulha acabar
  (90/75/60 segundos conforme o nível) custa uma vida e a
  patrulha recomeça.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tubarões/cota e vidas; as linhas
  de informação mostram tubarões e, em `M17 CORR> T85`,
  mísseis restantes, sentido da correnteza e tempo.

## Adaptações declaradas

- O mar virou uma grade 20×10 com o tubarão circulando nas
  duas linhas do topo e trocando de linha nas bordas; a
  correnteza virou uma faixa de três linhas com deriva de
  1 casa por linha no sentido exibido, que muda em intervalos
  sorteados — a forma jogável do “forte e imprevisível” do
  original.
- A avaliação final do original virou cota de 6/10 tubarões
  com os 20 mísseis, tempo por patrulha, níveis, vidas,
  pontos e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm a base de Atlantis, os
  três silos, os 20 mísseis, o tubarão no topo e a correnteza.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/shark-attack.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `shark-attack.wav` / `shark-attack.cas` | `shark-attack-basic.wav` / `shark-attack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `shark-attack-mono.wav` / `shark-attack-mono.cas` | `shark-attack-mono-basic.wav` / `shark-attack-mono-basic.cas` |
| SG6 em blocos | `shark-attack-sg6.wav` / `shark-attack-sg6.cas` | `shark-attack-sg6-basic.wav` / `shark-attack-sg6-basic.cas` |

Na CG6, mar azul, tubarão, míssil e textos amarelos, silos e
superfície vermelhos, silo escolhido e correnteza verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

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
| `shark-attack` | `$2F95` |
| `shark-attack-basic` | `$3173` |
| `shark-attack-mono` | `$2F46` |
| `shark-attack-mono-basic` | `$3124` |
| `shark-attack-sg6` | `$2FA3` |
| `shark-attack-sg6-basic` | `$3181` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto artilheiro
  que lê tubarão, correnteza e temporizadores, prevê a posição
  do tubarão na chegada do míssil, compensa a deriva da
  correnteza e escolhe o silo — fecha a cota de 6 tubarões pelo
  teclado e abate um pelo joystick 1, além de silos, pausa,
  cota 10 e derrota gastando os 20 mísseis de propósito:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
