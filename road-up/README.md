# Road Up — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 387 da frente ZX 81 - MC 1000. A rua está em
obras e a bolsa de dinheiro arrebentou: **vinte dólares**
estão espalhados pelo labirinto de ruas, mas o asfalto
está cheio de **buracos cobertos** pela prefeitura. No
início de cada rua os buracos aparecem para memorizar —
depois somem, e cair em um custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cooper and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Road Up**, de **Mike Bell**, type-in ZX81 em
  **ZX Computing**, **agosto/setembro de 1984**, página
  **66**;
- o corpo da edição confere: cabeçalho “ZX81 GAME” e a
  descrição pública — recolher os vinte dólares
  espalhados pelas ruas em obras, com os buracos
  mostrados no início e cobertos um a um, restando
  memorizar as posições; cair em um buraco é fatal.

Anti-duplicado: slug `road-up`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `roadup` e “road up” — livres. Candidatos
descartados na busca: **Pot Shot** e **Slogo** (o corpo
da edição prova que são Spectrum, não ZX81),
**Three-Dimensional Cubes**, **House Names** e
**Auto-Lissajous** (mesma página de programas já
convertidos). A pasta reservada `cogitado-cooper-rat/`
foi renomeada para `road-up/` só após confirmar que o
destino não existia e que as pastas irmãs da sequência
387 (`data-sort`, `dice-rolls`, `overlapping-spirals`)
não reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com labirinto próprio e as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 ruas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada rua é um **labirinto 20×10** de ruas e muros, com
  **20 dólares** e buracos sorteados. Na **prévia** os
  buracos aparecem em destaque (“VEJA OS BURACOS!”);
  **M/fogo pula** a prévia. Depois os buracos somem
  (“RECOLHA OS 20!”) e só a memória salva.
- **O/P/A/Z** (ou o joystick 1) anda pelas ruas. Cada
  dólar vale **25 pontos**; recolher os 20 fecha a rua
  com **200 pontos** mais 2 por segundo restante. Cair
  num buraco ou o tempo acabar mostra o buraco, custa
  **uma vida** e a rua recomeça com prévia nova e
  posições novas.
- Os buracos só são sorteados onde **não isolam dólar
  nenhum**: uma busca em largura (BFS) confere que os 20
  dólares continuam alcançáveis sem pisar em buraco.
- **Nível (A):** 8 buracos, prévia de 6 s e 90 s por rua
  / 12 buracos, prévia de 5 s e 75 s / 16 buracos,
  prévia de 3 s e 60 s (fácil/normal/difícil).
- **Cota:** 2 ruas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, ruas/cota e vidas; a linha de
  informação mostra a rua, os dólares recolhidos e o
  tempo.

## Adaptações declaradas

- No original os buracos eram cobertos **um a um** no
  início e cair era o fim da partida. Aqui a prévia é
  inteira (com fogo para pular), cair ou o tempo acabar
  custa uma de 3 vidas e a rua recomeça com posições
  novas; os níveis de buracos/prévia/tempo, a cota de
  2/3 ruas, os pontos e os bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o labirinto de ruas em obras, os vinte dólares, os
  buracos memorizados e a queda fatal.
- O labirinto é desenho próprio desta conversão (o
  contorno das ruas do original não foi copiado) e os
  buracos passam pela conferência de alcançabilidade
  descrita acima, para a rua nunca ficar impossível.
- Na SG6 a tela vai em blocos, com labirinto, dólares e
  placar também em blocos; cada casa do labirinto ocupa
  uma coluna de blocos inteira, para a cor não vazar
  para a casa vizinha.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/road-up.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `road-up.wav` / `road-up.cas` | `road-up-basic.wav` / `road-up-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `road-up-mono.wav` / `road-up-mono.cas` | `road-up-mono-basic.wav` / `road-up-mono-basic.cas` |
| SG6 em blocos | `road-up-sg6.wav` / `road-up-sg6.cas` | `road-up-sg6-basic.wav` / `road-up-sg6-basic.cas` |

Na CG6, fundo azul com muros e dólares amarelos e o
jogador vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as casas alteradas do
  labirinto (jogador, dólar recolhido, buraco revelado)
  e as linhas de placar/informação são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `road-up` | `$34F5` |
| `road-up-basic` | `$36D3` |
| `road-up-mono` | `$3518` |
| `road-up-mono-basic` | `$36F6` |
| `road-up-sg6` | `$355D` |
| `road-up-sg6-basic` | `$373B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê labirinto, dólares e buracos da memória e traça o
  caminho por BFS desviando dos buracos — prévia pulada
  pelo fogo, Q inerte no teclado, duas ruas recolhidas
  pelo teclado com vida extra na metade, pausa, cota 3,
  rua recolhida pelo joystick 1 e derrota caindo nos
  buracos:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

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
