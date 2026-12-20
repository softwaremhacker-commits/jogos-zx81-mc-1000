# Swarm — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 297 da frente ZX 81 - MC 1000. Sua nave caiu num
enxame de asteroides: desvie das pedras que descem rolando,
quebre as comuns com o pulso, pegue cristais de energia e
feche a cota de travessias sem perder as três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Venus and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a fábula
(a variante “The Cat and Venus” já foi troca declarada
antes, para 3D Bowling). Pela regra de troca da frente, ele
foi substituído por uma listagem ZX81 confirmada ainda não
convertida:

- **Swarm**, de **Tim Hartnell**, listagem **ZX81** em
  ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981),
  **pp. 59–60**;
- o corpo do livro confere a mecânica: a nave fica no meio
  da tela, os asteroides (asteriscos) rolam com o `SCROLL`,
  **Z/M** movem para os lados e a primeira versão não tem
  placar nem detecção de colisão — o autor sugere acrescentar
  a rotina de detecção depois (a versão seguinte, Star-Burst,
  já traz detecção e placar).

Anti-duplicado: slug `swarm`, título e fonte
livro+ano+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (Star-Burst e Swarm-Storm,
do mesmo capítulo, são outros programas). A pasta reservada
`venus-and-the-cat/` foi renomeada para `swarm/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 travessias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move a nave entre as nebulosas das bordas
  (segurar repete o movimento); **A/Z** muda a velocidade
  (0, 1 ou 2); **M** (ou fogo) é o **pulso**: gasta **3 de
  energia** e quebra o asteroide comum mais perto na mesma
  coluna, valendo **50 pontos**. O asteroide **grande** não
  quebra — desvie. No joystick 1, as direções e o fogo fazem
  o mesmo.
- Os asteroides descem sozinhos, mais rápido conforme o
  nível e a velocidade. Desviar de um vale **15 pontos mais
  5 por ponto de velocidade**; **colidir** custa uma vida.
  **Cristais** devolvem **12 de energia** e valem 20 pontos.
- A energia cai 1 a cada dois passos da travessia; energia
  zerada custa uma vida e a travessia recomeça.
- **Nível (A):** distância por travessia **30/42/54**
  passos e energia inicial **60/65/70**
  (fácil/normal/difícil), com enxame mais denso e rápido nos
  níveis altos.
- **Cota:** 2 travessias (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Fechar uma
  travessia vale 200 mais 2 por energia restante; cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, travessias/cota e vidas; as linhas
  de informação mostram travessia e distância
  (`T1 DIST 10/30`) e energia/velocidade (`ENER 52 VEL 1`).

## Adaptações declaradas

- Do original vêm a nave no meio da tela, os asteroides
  rolando ao encontro dela e o desvio para os lados. Placar,
  detecção de colisão, vidas, velocidade 0/1/2, pulso,
  asteroide grande, cristais, energia que drena, distância
  por travessia, cota de 2/3 travessias, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta (a
  detecção e o placar seguem a sugestão do próprio livro).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  do Z/M do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/swarm.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `swarm.wav` / `swarm.cas` | `swarm-basic.wav` / `swarm-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `swarm-mono.wav` / `swarm-mono.cas` | `swarm-mono-basic.wav` / `swarm-mono-basic.cas` |
| SG6 em blocos | `swarm-sg6.wav` / `swarm-sg6.cas` | `swarm-sg6-basic.wav` / `swarm-sg6-basic.cas` |

Na CG6, espaço azul, nebulosas verdes, asteroides e bico da
nave vermelhos, nave, cristais, estrelas e textos amarelos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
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
| `swarm` | `$3712` |
| `swarm-basic` | `$38F0` |
| `swarm-mono` | `$36A8` |
| `swarm-mono-basic` | `$3886` |
| `swarm-sg6` | `$3658` |
| `swarm-sg6-basic` | `$3836` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  asteroides e desvia (buscando cristal quando seguro) —
  fecha a cota de 2 travessias pelo teclado e uma travessia
  pelo joystick 1, além de pilotagem, velocidade, pulso,
  pausa, cota 3 e derrota por colisão pilotada:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
