# Mission — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 355 da frente ZX 81 - MC 1000. O soldado avança
atrás das linhas inimigas, quatro casas por turno, rumo à
base secreta no topo — e os aviões bombardeiam onde ele
estava no turno anterior.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Calf and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Mission**, de **Adam Freed** e **Steve Hackett**,
  type-in para **ZX81 16K**;
- publicado na ***ZX Computing*** de **outubro/novembro de
  1983**, **p. 126** (sumário: “creep behind the enemy's
  lines… an exciting game for your ZX81”);
- o corpo da edição confere a mecânica: o jogador é um
  soldado atrás das linhas inimigas e a missão é entrar na
  base secreta no topo da tela, atrás do muro cinzento; o
  soldado (uma cruz) move até quatro casas por turno nos
  pontos cardeais e, depois do movimento, o computador decide
  a rota de bombardeio dos aviões inimigos, que não têm radar
  mas conhecem a posição anterior do soldado; o bombardeio
  fica mais intenso conforme o soldado se aproxima do muro e
  a cada base alcançada, quando mais aviões são deslocados
  para detê-lo.

Anti-duplicado: slug `mission`, título, autores e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Bombing Mission**, **Space Mission**, **Mission
of the Deep** e **Super Space Mission** já convertidos são
outros jogos, de outras fontes. Candidatos descartados pelo
corpo da edição: Paintpad e Clearance (Sinclair Programs,
setembro/outubro de 1982) são de Spectrum, não ZX81; Crazy
Ballooning (ZX Computing, outubro/novembro de 1983, p. 118)
quase repete o **Crazy Balloon** já convertido. A pasta
reservada `cogitado-calf-dog/` foi renomeada para `mission/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 bases), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O **soldado** (cruz vermelha) parte da base do campo 20×10.
  A **base inimiga** fica na linha do topo, atrás do **muro**
  da segunda linha, que tem uma **brecha** — ela muda de lugar
  a cada infiltração. **O/P** e **A/Z** movem o soldado até
  **quatro casas por turno**; **M** (ou fogo) passa o turno
  antes de gastar os movimentos. No joystick 1, as direções e
  o fogo fazem o mesmo. O ponto amarelo marca a posição do
  turno anterior.
- Depois do seu turno, os **aviões bombardeiam** em volta da
  posição anterior do soldado. Quem se deslocou **três ou
  mais casas** escapa da mira antiga; acerto direto custa uma
  vida. Bomba que cai ao lado vale **+10** (“QUASE!”).
- São **mais bombas** perto do muro e por base já tomada.
  **Nível fácil:** 4 bombas e 12 turnos por infiltração.
  **Normal:** 6 bombas e 10 turnos. **Difícil:** 8 bombas e
  9 turnos. Estourar o limite de turnos custa uma vida.
- Alcançar a base vale **100 + 25 por nível + 10 por turno
  restante**. **Cota:** 3 bases (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, bases/cota e vidas, o turno com o
  limite e os movimentos e bombas do turno
  (`TURNO 1/12`, `MOV 4 BOMBAS 4`).

## Adaptações declaradas

- Do original vêm o soldado atrás das linhas inimigas, a base
  secreta no topo atrás do muro cinzento, os quatro movimentos
  por turno, o bombardeio em volta da posição anterior e o
  reforço de bombas perto do muro e a cada base alcançada.
- A brecha no muro que muda a cada infiltração, as árvores
  decorativas, passar o turno com M/fogo, escapar da mira
  antiga deslocando três ou mais casas, o limite de turnos, o
  “QUASE! +10”, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mission.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mission.wav` / `mission.cas` | `mission-basic.wav` / `mission-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mission-mono.wav` / `mission-mono.cas` | `mission-mono-basic.wav` / `mission-mono-basic.cas` |
| SG6 em blocos | `mission-sg6.wav` / `mission-sg6.cas` | `mission-sg6-basic.wav` / `mission-sg6-basic.cas` |

Na CG6, painéis azuis, campo verde, base amarela com
bandeiras vermelhas, muro e soldado vermelhos e árvores
azuis. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `mission` | `$322C` |
| `mission-basic` | `$340A` |
| `mission-mono` | `$31EC` |
| `mission-mono-basic` | `$33CA` |
| `mission-sg6` | `$30F3` |
| `mission-sg6-basic` | `$32D1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  soldado e brecha, infiltra deslocando três ou mais casas
  por turno, fecha a cota de 3 bases pelo teclado (com vida
  extra na metade), fica parado passando o turno até perder
  vida para as bombas, além de pausa, cota 5, nível difícil e
  derrota pelo joystick 1:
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
