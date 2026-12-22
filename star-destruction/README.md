# Star Destruction — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 374 da frente ZX 81 - MC 1000. Comande o canhão
antiaéreo da base: destrua as estrelas que descem sobre o
solo antes que pousem — ou que caiam bem em cima de você.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Sculptor and
the Rat"** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Star Destruction**, de **Simon Hall**, type-in
  **ZX81 1K** da seção **The 1K Corral**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1983**, página **47** (jogo em
  BASIC para ZX81 na lista de type-ins da revista; a mesma
  página traz outros programas de 1K, de títulos distintos).

Anti-duplicado: slug `star-destruction`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen e tudo junto — livres.
Candidatos descartados: Cover the Box (no corpo da edição
de Sinclair Programs, jul/ago 1982, p. 42, é o Shut the Box
já convertido), Ol' Faithful (no corpo da mesma edição,
p. 41, é programa de ZX80), Multiplication Train, Air Raid
e Three-Dimensional Cubes (já convertidos). A pasta
reservada `cogitado-sculptor-rat/` foi renomeada para
`star-destruction/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 setores), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o canhão pela base e **M** (ou fogo) atira.
  No joystick 1, esquerda/direita e fogo fazem o mesmo. Só
  há um tiro por vez: ele sobe até acertar ou sair da tela.
- As **estrelas** surgem no topo e descem fileira a
  fileira; cerca de uma em cinco é **cometa**, que desce na
  diagonal quicando nas bordas. Estrela vale **10 pontos**,
  cometa vale **30**.
- **Estrela que pousa no solo, ou que cai sobre o canhão,
  custa uma vida** e o setor recomeça. O prazo do setor é
  de 90 segundos; estourar também custa vida.
- **6 estrelas destruídas fecham o setor** (+200 pontos).
  O nível muda a velocidade de descida, o ritmo de
  surgimento e o máximo de estrelas ao mesmo tempo
  (3/4/5).
- **Cota:** 2 setores (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, setores/cota e vidas; as linhas
  de informação mostram setor e progresso (`SETOR 1 2/6`) e
  tiros/acertos (`TIROS 3 ACERT 2`).

## Adaptações declaradas

- Do original vêm o título e a ideia de destruição de
  estrelas em programa de 1K; canhão móvel com tiro único,
  cometas diagonais, setores de 6 estrelas, cota de 2/3
  setores, níveis, prazo por setor, vidas, pontos e bônus
  são acréscimos do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/star-destruction.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-destruction.wav` / `star-destruction.cas` | `star-destruction-basic.wav` / `star-destruction-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-destruction-mono.wav` / `star-destruction-mono.cas` | `star-destruction-mono-basic.wav` / `star-destruction-mono-basic.cas` |
| SG6 em blocos | `star-destruction-sg6.wav` / `star-destruction-sg6.cas` | `star-destruction-sg6-basic.wav` / `star-destruction-sg6-basic.cas` |

Na CG6, céu azul, estrelas, nuvens e textos amarelos,
cometas, canhão e títulos vermelhos, solo e base verdes.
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
| `star-destruction` | `$30F0` |
| `star-destruction-basic` | `$32CE` |
| `star-destruction-mono` | `$30A1` |
| `star-destruction-mono-basic` | `$327F` |
| `star-destruction-sg6` | `$30B9` |
| `star-destruction-sg6-basic` | `$3297` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as estrelas ativas, alinha o canhão sob a mais baixa e
  atira — fecha a cota de 2 setores pelo teclado e um setor
  pelo joystick 1, além de movimento, tiro, pausa, cota 3 e
  derrota por pouso das estrelas:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **84/84** (checagens extras do canhão em blocos).

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. A cor da SG6 é
  por bloco de 2×3 elementos, então o canhão pode herdar a
  cor do bloco vizinho. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
