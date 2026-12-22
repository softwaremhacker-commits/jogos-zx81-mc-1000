# Grimm's Fairy Trails — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 560 da frente ZX 81 - MC 1000. O Príncipe Billy
foge dos moradores do labirinto que avançam da direita e
perseguem a sua linha: afugente-os com a Pedra Sagrada antes
que passem do portal, sem deixar o cristal acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Astoriamen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por um jogo
ZX81/TS1000 confirmado ainda não convertido:

- **Grimm's Fairy Trails**, de **George Grimm / Timex
  Computer Corporation, 1983**, para **TS1000**;
- a descrição pública confirma a mecânica: caça em
  labirinto estilo Pac-Man em que o Príncipe Billy coleta
  pontos para juntar 250 cristais B-ler e deixar o
  labirinto dormente, fugindo dos moradores Murph e Drago;
  encostar num morador encerra a partida, a Pedra Sagrada
  no centro dá uma vida extra por partida e há seis
  níveis de velocidade.

Anti-duplicado: slug `grimms-fairy-trails`, título e
variantes (`grimm-fairy-trails`, `grimms-fairy-trail`,
`fairy-trails`) e a fonte foram conferidos no catálogo
`CATALOGO-ZX81.md`, em `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`, em `repo/` e em todas as pastas
`sequencia-*/` das faixas A/B/C — livres. Candidatos
descartados por colisão: Dragon Slayer (outro conversor da
própria sequência 560 reservou o slug antes; abandonado
conforme a regra) e Star Blaster (já reservado na
sequência 559). A pasta reservada
`cogitado-astoriamen-apprentice-rat/` foi renomeada para
`grimms-fairy-trails/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 afugentados), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** move o Príncipe Billy na arena 20×10 (ou
  direções do joystick 1); **M** (ou fogo) usa a Pedra
  Sagrada e afugenta o morador mais perto a até 2 casas na
  horizontal e 1 na vertical. Cada afugentado vale **50
  pontos** e repõe cristal; um morador novo entra pela
  direita.
- Os moradores avançam para a esquerda, rumo ao portal, e
  enquanto estão distantes perseguem a linha de Billy.
  Morador que passa do portal, encosta em Billy ou cristal
  zerado custa uma vida. O **cristal** (40) drena sempre e
  só repõe afugentando (+8, até o teto).
- **Nível:** fácil/normal/difícil muda a velocidade dos
  moradores e do dreno do cristal; no difícil são **4
  moradores** em campo (3 nos demais).
- **Cota:** 6 afugentados (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, afugentados/cota e vidas; as
  linhas de informação mostram afugentados e cristal/quedas.

## Adaptações declaradas

- Da descrição pública vêm o Príncipe Billy, os moradores
  Murph e Drago que o perseguem, os cristais B-ler, a Pedra
  Sagrada que dá vida extra e os níveis de velocidade. A
  arena aberta 20×10 no lugar do labirinto, o portal à
  esquerda, a Pedra Sagrada como arma de afugentar a até 2
  casas, o cristal que drena e repõe ao afugentar, os 3/4
  moradores em campo, a perseguição na vertical, a cota de
  6/10, os 3 níveis, as vidas, os pontos e o bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/grimms-fairy-trails.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `grimms-fairy-trails.wav` / `grimms-fairy-trails.cas` | `grimms-fairy-trails-basic.wav` / `grimms-fairy-trails-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `grimms-fairy-trails-mono.wav` / `grimms-fairy-trails-mono.cas` | `grimms-fairy-trails-mono-basic.wav` / `grimms-fairy-trails-mono-basic.cas` |
| SG6 em blocos | `grimms-fairy-trails-sg6.wav` / `grimms-fairy-trails-sg6.cas` | `grimms-fairy-trails-sg6-basic.wav` / `grimms-fairy-trails-sg6-basic.cas` |

Na CG6, fundo azul, Billy e textos amarelos/vermelhos,
moradores verdes, portal à esquerda. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `grimms-fairy-trails` | `$2FFE` |
| `grimms-fairy-trails-basic` | `$31DC` |
| `grimms-fairy-trails-mono` | `$3025` |
| `grimms-fairy-trails-mono-basic` | `$3203` |
| `grimms-fairy-trails-sg6` | `$2F85` |
| `grimms-fairy-trails-sg6-basic` | `$3163` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  persegue o morador mais perto, afugenta pela Pedra
  Sagrada até fechar a cota de 6 pelo teclado e um
  afugentado pelo joystick 1, além de nível, ajuda, pausa,
  cota 10 e derrota por vidas zeradas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
