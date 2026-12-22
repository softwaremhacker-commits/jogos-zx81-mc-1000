# Space Amaze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 454 da frente ZX 81 - MC 1000. Pilote o cruzador
do quadrante e abalroe a nave Zexion antes que ela solte a
mina — quanto mais abalroada, mais depressa ela mina, até
irritar-se e espalhar cinco minas de uma vez.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Drovers
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Space Amaze**, type-in **ZX81** de **Dave Middleton**;
- revista ***Popular Computing Weekly***, vol. 1, nº 1,
  **23 de abril de 1982**, páginas **8–9**;
- o sumário e o corpo da edição conferem a mecânica: jogo
  de resgate espacial para ZX81 em que o cruzador do jogador
  patrulha um quadrante e deve abalroar a nave Zexion antes
  que ela solte uma mina; abalroada, ela cai no hiperespaço
  e reaparece em outro ponto do quadrante; quanto mais
  abalroada, mais ativa fica e menos tempo dá para chegar
  antes da mina; irritada o bastante, espalha cinco minas
  sem cair no hiperespaço e depois acalma; o cruzador
  aguenta o impacto de três minas antes de voltar para
  reforma; há promoção conforme a perícia; as teclas de
  cursor movem o cruzador, que segue andando na direção
  dada e fica confinado ao quadrante.

Anti-duplicado: slug `space-amaze`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-drovers-apprentice-rat/` foi renomeada
para `space-amaze/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 quadrantes), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** dão a direção do cruzador, que segue
  andando até bater na borda do quadrante ou receber outra
  direção; **M** (ou fogo) para o cruzador. No joystick 1,
  as direções e o fogo fazem o mesmo.
- A **Zexion** (vermelha) fica parada preparando a mina: a
  linha de informação mostra o tempo restante (`T9`).
  **Abalroe-a antes que o tempo acabe** — ela cai no
  hiperespaço e reaparece em outro ponto, mais ativa: cada
  abalroamento encurta o tempo até a próxima mina. Se o
  tempo acabar, ela solta a mina onde está e some.
- No **quarto abalroamento seguido**, irritada, a Zexion
  espalha **cinco minas** de uma vez e depois acalma (o
  tempo volta ao normal). Perto de soltar a mina, ela pisca
  em verde como aviso.
- Mina no caminho tira **1 do casco** (começa com 3) e some.
  Casco zerado custa uma vida; o cruzador volta da reforma
  mantendo as minas e o progresso do quadrante.
- **8 abalroamentos fecham o quadrante** (+200, mais 50 por
  ponto de casco restante). Cada abalroamento vale 50 mais
  bônus pelo tempo que restava. **Cota:** 2 quadrantes
  (padrão) ou 3. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **Nível:** tempo até a mina de 9/7/5 segundos e minas
  iniciais 0/2/4 (fácil/normal/difícil).
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadrantes/cota e vidas; as
  linhas de informação mostram quadrante e casco
  (`QUAD1 CASCO 3`) e abalroamentos e tempo (`ABALR 4/8 T9`).

## Adaptações declaradas

- O quadrante virou uma arena de 20×10 células; fechar o
  quadrante com 8 abalroamentos, a cota de 2/3 quadrantes,
  os níveis com tempo e minas iniciais, o aviso piscante, o
  bônus por tempo restante, as vidas e o bônus da cota são
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm o cruzador confinado ao quadrante seguindo
  na direção dada, a Zexion que mina se não for abalroada a
  tempo, o hiperespaço a cada abalroamento, a atividade
  crescente, as cinco minas ao irritar-se seguidas de
  calmaria e o casco que aguenta três impactos.
- **M/fogo para o cruzador** (o original só tinha as teclas
  de cursor) e a reforma mantém minas e progresso do
  quadrante.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/space-amaze.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-amaze.wav` / `space-amaze.cas` | `space-amaze-basic.wav` / `space-amaze-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-amaze-mono.wav` / `space-amaze-mono.cas` | `space-amaze-mono-basic.wav` / `space-amaze-mono-basic.cas` |
| SG6 em blocos | `space-amaze-sg6.wav` / `space-amaze-sg6.cas` | `space-amaze-sg6-basic.wav` / `space-amaze-sg6-basic.cas` |

Na CG6, espaço azul, cruzador, estrelas e textos amarelos,
Zexion vermelha, minas verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `space-amaze` | `$32E8` |
| `space-amaze-basic` | `$34C6` |
| `space-amaze-mono` | `$32B6` |
| `space-amaze-mono-basic` | `$3494` |
| `space-amaze-sg6` | `$3296` |
| `space-amaze-sg6-basic` | `$3474` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cruzador, Zexion e minas da memória e traça rota BFS
  evitando minas para abalroar — fecha a cota de 2
  quadrantes pelo teclado e um quadrante pelo joystick 1,
  além de direção persistente, parada com M, Q inerte,
  pausa, cota 3 e derrota batendo em minas até zerar as
  vidas:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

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
