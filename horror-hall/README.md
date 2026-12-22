# Horror Hall — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 374 da frente ZX 81 - MC 1000. Um tesouro espera
no salão do horror: cruze o fosso pela ponte móvel, passe
pelas patrulhas de fantasmas e pelas minas, pegue os três
tesouros e volte à margem antes que a bomba-relógio exploda.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Woodman and the
Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Horror Hall**, type-in **ZX81 16K**;
- revista ***Sinclair Programs***, edição de **junho de
  1985**, página **40**;
- o corpo da edição confere a mecânica: um tesouro está em
  algum lugar do salão; para chegar a ele é preciso percorrer
  uma rota muito perigosa, incluindo cruzar o fosso; a terra
  fora do salão é guardada por patrulhas de fantasmas e,
  assim que o jogador pousa do outro lado, uma bomba-relógio
  no salão começa a contar e explode se ele demorar.

Anti-duplicado: slug `horror-hall`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Horror
House** e **Horrorville** são outros jogos, já convertidos.
Candidatos descartados na busca: **Byteman** (é o Byte Man
já coberto) e **Inca Tomb** (é o Aztec Tomb de
*Sinclair Programs*, abril de 1984, p. 18, já convertido).
A pasta reservada `cogitado-woodman-rat/` foi renomeada para
`horror-hall/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 salões), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** move para os lados, **A/Z** sobe e desce. No
  joystick 1, as direções fazem o mesmo. **M** (ou fogo)
  acende a lanterna.
- Você começa na margem de baixo. O **fosso** ocupa duas
  fileiras e a **ponte** de duas casas desliza de um lado a
  outro: alinhe-se com ela, cruze e não fique parado sobre
  ela, pois a ponte continua andando — cair no fosso custa
  uma vida.
- Ao pousar do outro lado, a **bomba** começa a contar:
  **75/60/45 segundos** conforme o nível. Estourar o tempo
  custa uma vida.
- No campo fora do salão patrulham **três fantasmas**, um por
  fileira, indo e voltando; encostar num deles custa uma
  vida. Há ainda **três minas** visíveis e árvores que
  bloqueiam a passagem.
- A **lanterna** tem **3 cargas** por salão: acender
  atordoa por alguns segundos todo fantasma a até 2 casas de
  distância, valendo 25 pontos por fantasma.
- Entre pela **porta** no centro da parede, pegue os **3
  tesouros** do salão (100 pontos cada) e volte à margem de
  baixo para fechar o salão: +500 pontos, mais 5 por segundo
  restante da bomba.
- **Cota:** 2 salões (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante. Perder uma vida
  recomeça o salão atual, com tesouros e cargas restaurados.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, salões/cota e vidas; as linhas de
  informação mostram salão e tesouros (`SALAO 1 TES 0/3`) e
  bomba e cargas de luz (`BOMBA PARADA LUZ 3`, depois
  `BOMBA 75 LUZ 2`).

## Adaptações declaradas

- A rota do original virou uma cena única 20×10: margem,
  fosso com ponte móvel de duas casas, campo com três
  patrulhas de fantasmas, minas visíveis e árvores, e o
  salão murado com porta central e três tesouros. Fechar o
  salão exige voltar à margem com os três tesouros.
- A lanterna que atordoa fantasmas próximos, as minas, os
  níveis, a cota de 2/3 salões, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm o tesouro no salão, a rota perigosa cruzando
  o fosso, as patrulhas de fantasmas fora do salão e a
  bomba-relógio que só começa ao pousar do outro lado.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/horror-hall.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `horror-hall.wav` / `horror-hall.cas` | `horror-hall-basic.wav` / `horror-hall-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `horror-hall-mono.wav` / `horror-hall-mono.cas` | `horror-hall-mono-basic.wav` / `horror-hall-mono-basic.cas` |
| SG6 em blocos | `horror-hall-sg6.wav` / `horror-hall-sg6.cas` | `horror-hall-sg6-basic.wav` / `horror-hall-sg6-basic.cas` |

Na CG6, fundo azul, paredes do salão, fantasmas, minas e
ponte vermelhos, jogador, porta e textos amarelos, tesouros,
árvores e fosso verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `horror-hall` | `$3952` |
| `horror-hall-basic` | `$3B30` |
| `horror-hall-mono` | `$38F5` |
| `horror-hall-mono-basic` | `$3AD3` |
| `horror-hall-sg6` | `$38E7` |
| `horror-hall-sg6-basic` | `$3AC5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição, ponte, fantasmas, tesouros e cargas, traça rota
  por busca em largura evitando paredes, árvores, minas,
  fosso fora da ponte e a vizinhança dos fantasmas, e acende
  a lanterna quando um fantasma chega a até 2 casas — fecha
  a cota de 2 salões pelo teclado e um salão pelo joystick
  1, além de Q inerte, lanterna, pausa, cota 3 e derrota por
  afogamento no fosso:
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
