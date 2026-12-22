# Snap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 355 da frente ZX 81 - MC 1000. Jogo de cartas
de reflexo: você e a CPU põem cartas na mesa em turnos;
quando os dois números combinam, quem apertar o snap
primeiro leva o pote — e quem ficar sem cartas recebe
o peso de uma tonelada na cabeça.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bull and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Snap**, de **Eric Waters**, type-in **ZX81**;
- revista ***ZX Computing***, edição de
  **dezembro de 1984/janeiro de 1985**, páginas
  **116–117**;
- o corpo da edição confere a mecânica: dois jogadores
  sentados em cadeiras numa sala, **20 cartas** em cada
  mão, cartas de **1 a 4** postas na mesa em turnos com
  o **pote** contado no centro; quando os números das
  duas cartas combinam, quem apertar a sua tecla de
  snap leva as cartas do pote; apertar sem combinar é
  trapaça (“cheat”) e **5 cartas** passam ao outro;
  quem fica sem cartas aperta a tecla e o **peso de
  uma tonelada** cai do teto sobre ele.

Anti-duplicado: slug `snap`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Snap só
aparecia como cogitado trocado numa sequência antiga,
sem conversão). Candidatos descartados: Cover the Box
(é o Shut the Box já convertido), Fire Brigade do
sumário (no corpo é o Fire Escape já convertido),
Ol' Faithful (ZX80 no corpo da edição) e Clearance e
Generate (Spectrum no corpo da edição). A pasta
reservada `cogitado-bull-dog/` foi renomeada para
`snap/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 partidas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada partida começa com **20 cartas** para você e
  20 para a CPU. As cartas (números de **1 a 4**) são
  postas na mesa em turnos, uma sua e uma da CPU, e o
  **pote** no centro cresce a cada carta.
- Quando os dois números são **iguais** (“IGUAIS!
  SNAP!”), aperte **M** (ou fogo no joystick 1) antes
  de a CPU reagir: você leva o pote inteiro para a sua
  mão e ganha **10 + 5 por carta** do pote. Se demorar,
  a CPU dá o snap e leva o pote.
- Apertar **sem** os números combinarem é trapaça:
  **5 cartas** suas passam para a CPU.
- Quem ficar **sem cartas** perde a partida e o peso
  de uma tonelada cai sobre ele. Vencer a partida vale
  **200 pontos**; perder custa uma vida.
- **Nível A:** a CPU reage em 34/24/14 quadros e uma
  carta nova sai a cada 14/11/8 quadros
  (fácil/normal/difícil).
- **Cota:** 2 partidas vencidas (padrão) ou 3. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; as
  linhas de informação mostram as mãos e as cartas
  postas (`VOCE 3`, `CPU 3`, `POTE 4`).

## Adaptações declaradas

- O original é para dois jogadores no mesmo teclado
  (teclas Q e P); aqui é **solo contra a CPU**, com
  tempo de reação por nível, e a tecla de snap é **M**
  ou o fogo do joystick 1.
- Nomes dos jogadores, pontos, vidas, cota de partidas,
  níveis e bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm as mãos de
  20, as cartas de 1 a 4 em turnos, o pote central, o
  snap nos números iguais, a trapaça de 5 cartas e o
  peso de uma tonelada em quem fica sem cartas.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/snap.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `snap.wav` / `snap.cas` | `snap-basic.wav` / `snap-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `snap-mono.wav` / `snap-mono.cas` | `snap-mono-basic.wav` / `snap-mono-basic.cas` |
| SG6 em blocos | `snap-sg6.wav` / `snap-sg6.cas` | `snap-sg6-basic.wav` / `snap-sg6-basic.cas` |

Na CG6, sala azul, você verde, CPU e peso vermelhos,
cartas, janela e textos amarelos, mesa e chão verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `snap` | `$32D2` |
| `snap-basic` | `$34B0` |
| `snap-mono` | `$3264` |
| `snap-mono-basic` | `$3442` |
| `snap-sg6` | `$3265` |
| `snap-sg6-basic` | `$3443` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  aperta o snap em todo par igual — fecha a cota de 2
  partidas pelo teclado (com trapaça de 5 cartas,
  metade com vida extra e snap da CPU quando ninguém
  aperta) e dá snap pelo joystick 1, além de pausa,
  cota 3, níveis e derrota por trapacear sem parar:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
