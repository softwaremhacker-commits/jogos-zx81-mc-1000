# Rugby Final — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 304 da frente ZX 81 - MC 1000. A final de rugby:
corra com a bola da esquerda do campo até a linha de try,
à direita, desviando dos seis defensores antes que o
relógio do ataque acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Rugby Final**, type-in da seção **ZX-81** da revista
  ***Sinclair Programs***, edição de **dezembro de 1984**,
  página **20** (autor não localizado no sumário nem nas
  listas consultadas; as listagens ZX80 já não saíam na
  revista desde maio de 1983, logo é ZX81).

Anti-duplicado: slug `rugby-final`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Inca Tomb (é o Aztec Tomb de abril de 1984,
p. 18, já convertido), Parachute Dive (é o Parachute Drop
já convertido), Snooker, The Fireman e Security Devices
(já convertidos). A pasta reservada `the-fox-and-the-dog/`
foi renomeada para `rugby-final/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 tries), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** corre para esquerda/direita e **A/Z** para
  cima/baixo; no joystick 1, as direções fazem o mesmo.
  O jogador parte da esquerda, com a bola, e precisa
  alcançar a **linha de try** amarela, à direita, com os
  postes no meio. Cada metro novo avançado vale **10
  pontos**; o try vale **500 pontos**, mais 10 por vida.
- São **6 defensores** vermelhos patrulhando na vertical
  em colunas fixas do campo (mais rápidos nos níveis
  altos). Ser **placado** — encostar num defensor — custa
  uma vida.
- **M** (ou fogo) faz a **finta**: congela os defensores
  por 5 segundos, gastando **1 finta** (começa com 2,
  ganha 1 por try). Com a finta ativa, passar pelo
  defensor não placa.
- O **relógio do ataque** corre por tentativa: **90/70/50
  segundos** conforme o nível; zerar custa uma vida.
- **Cota:** 3 tries (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tries/cota e vidas; as linhas
  de informação mostram metros e tempo (`METROS 7/19 T87`)
  e as fintas (`M FINTA F1`).

## Adaptações declaradas

- Do original vêm o título e o tema da final de rugby; a
  descrição detalhada da listagem não foi localizada nas
  fontes consultadas, então a mecânica foi recriada do
  título.
- A corrida ao try em campo 20×10, os 6 defensores em
  patrulha vertical, a finta que congela, o relógio por
  ataque, metros pontuando, níveis, cota de tries, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/rugby-final.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rugby-final.wav` / `rugby-final.cas` | `rugby-final-basic.wav` / `rugby-final-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rugby-final-mono.wav` / `rugby-final-mono.cas` | `rugby-final-mono-basic.wav` / `rugby-final-mono-basic.cas` |
| SG6 em blocos | `rugby-final-sg6.wav` / `rugby-final-sg6.cas` | `rugby-final-sg6-basic.wav` / `rugby-final-sg6-basic.cas` |

Na CG6, campo verde, linhas e textos amarelos, defensores
e textos de informação vermelhos, jogador azul com a bola
amarela. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `rugby-final` | `$329E` |
| `rugby-final-basic` | `$347C` |
| `rugby-final-mono` | `$3247` |
| `rugby-final-mono-basic` | `$3425` |
| `rugby-final-sg6` | `$3326` |
| `rugby-final-sg6-basic` | `$3504` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os defensores e corre até o try em BFS — fecha a cota de
  3 tries pelo teclado e um try pelo joystick 1, além de
  finta gastando, pausa, cota 5 e derrota por placada:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
