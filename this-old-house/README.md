# This Old House — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 339 da frente ZX 81 - MC 1000. Você foi
transportado a uma casa velha: ache a senha e junte
100 libras de tesouro antes de sair pela porta do
topo, atravessando porta trancada, trecho sem piso
e a sala escura, com monstros no seu encalço.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and
the Horse”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda
não convertido:

- **This Old House**, de **N Kidd**, type-in para
  **ZX81 16K** na seção Spectrum/ZX81 Adventure;
- revista ***ZX Computing***, edição de
  **dezembro de 1984/janeiro de 1985**, página **29**;
- o corpo da edição confere a mecânica: o jogador é
  transportado a uma casa velha e deve escapar, mas
  achar a senha e £100 antes de alcançar a saída,
  com problemas como quartos escuros, portas
  trancadas e trechos sem piso, além de monstros,
  armas, tesouros escondidos e objetos de ajuda.

Anti-duplicado: slug `this-old-house`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres.
Candidatos descartados por já convertidos: 3D Bowling
(mesma edição da ZX Computing), Danger UXB (ZX
Computing, fevereiro/março de 1984), Sheep Roundup e
Biroman (Sinclair Programs, setembro de 1984). A pasta
reservada `cogitado-ass-horse/` foi renomeada para
`this-old-house/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda para os lados, **A/Z** sobe/desce e **M**
  (ou fogo) ataca o monstro vizinho com a espada. No
  joystick 1, as direções e o fogo fazem o mesmo. **Q** é
  inerte no teclado, pois é o “baixo” do joystick 1.
- A casa tem três salas em grade 20×10. Na primeira,
  pegue a **chave** e a **espada**; a chave abre a
  **porta trancada** para a sala do meio, onde estão a
  **tocha** e a **tábua**. A tábua posta cobre o
  **trecho sem piso**; sem a tocha, a **sala escura** da
  direita não deixa entrar. Lá dentro estão a **senha**
  e mais tesouro, e a **saída** fica no topo.
- São 6 tesouros de **£20** por casa (£120 no total);
  a saída só abre com a senha e pelo menos **£100**.
  Tesouro vale 20 pontos, item 10, senha 50, porta e
  tábua 10 cada e monstro derrubado 50.
- **Monstros** perseguem você (1/2/3 conforme o nível):
  o toque tira **15 de energia** e devolve o monstro ao
  ponto de partida. A energia é o relógio da casa
  (**90/75/60 s** conforme o nível); **comida** devolve
  +15. Energia zerada custa uma vida.
- Fugir vale 200 mais 2 por segundo de energia restante.
  **Cota:** 2 fugas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, fugas/cota e vidas; as linhas
  de informação mostram tesouro/meta e energia
  (`100/100 T75`) e os itens pegos (`ITENS CTPSE`, na
  ordem chave, tocha, tábua, senha e espada).

## Adaptações declaradas

- A aventura de texto/gráfica do original virou uma
  casa em grade 20×10 de três salas com posição fixa
  dos objetos de ajuda e três arranjos de tesouro que
  alternam a cada casa; os muitos monstros, armas e
  tesouros do original viraram monstros perseguidores,
  uma espada e tesouros de £20.
- Do original vêm a casa velha, a senha e as £100 antes
  da saída, os quartos escuros, as portas trancadas e
  os trechos sem piso. Chave, tocha, tábua, comida,
  energia-relógio, níveis, cota de fugas, vidas, pontos
  e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/this-old-house.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `this-old-house.wav` / `this-old-house.cas` | `this-old-house-basic.wav` / `this-old-house-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `this-old-house-mono.wav` / `this-old-house-mono.cas` | `this-old-house-mono-basic.wav` / `this-old-house-mono-basic.cas` |
| SG6 em blocos | `this-old-house-sg6.wav` / `this-old-house-sg6.cas` | `this-old-house-sg6-basic.wav` / `this-old-house-sg6-basic.cas` |

Na CG6, piso azul, paredes e monstros vermelhos,
herói, tesouro e textos amarelos, saída, tábua e
comida verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `this-old-house` | `$3D43` |
| `this-old-house-basic` | `$3F21` |
| `this-old-house-mono` | `$3D66` |
| `this-old-house-mono-basic` | `$3F44` |
| `this-old-house-sg6` | `$3D5B` |
| `this-old-house-sg6-basic` | `$3F39` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a grade e navega por busca de caminho: Q inerte,
  parede, porta trancada sem chave, buraco sem tábua,
  escuro sem tocha, coleta de itens e tesouros, fuga de
  duas casas até a cota com vida extra na metade,
  pausa, joystick 1, recomeço, volta ao título e perda
  de vida por energia esgotada:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
