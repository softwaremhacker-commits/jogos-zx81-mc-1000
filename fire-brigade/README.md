# Fire Brigade — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 374 da frente ZX 81 - MC 1000. Você é a
brigada de incêndio: as janelas do prédio pegam fogo
uma a uma, e cabe a você posicionar o caminhão, subir
a escada até o andar certo e lançar o jato de água
antes que a janela queime até o fim.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Waggoner
and the Rat”** (fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Fire Brigade**, type-in **ZX81** na revista
  ***Sinclair Programs***, edição de **julho/agosto de
  1982**, página **28**;
- sumário e corpo da edição conferidos: na mesma
  página está *Memory Test*, já convertido, o que
  confirma a seção ZX81 da página; não confundir com
  *Fire* e *Fire Escape*, já convertidos e distintos.

Anti-duplicado: slug `fire-brigade`, título e variantes
(`firebrigade`, `fire brigade`) e a fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
A pasta reservada `cogitado-waggoner-rat/` foi renomeada
para `fire-brigade/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 prédios), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O prédio tem **4 andares e 5 janelas por andar**. As
  janelas pegam fogo uma a uma (até 2/3/4 ao mesmo
  tempo conforme o nível). **O/P** move o caminhão na
  rua, **A/Z** sobe e desce a escada (andar) e **M**
  (ou fogo) lança o jato de água. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Jato alinhado com a janela em chamas apaga o fogo:
  **+50 pontos**. A cada 4º fogo vem um **fogo grande**,
  que pede **2 jatos** e vale **100 pontos**. Jato no
  vazio só perde tempo.
- Janela que queima até o fim custa uma vida e fica
  queimada pelo resto da rodada.
- **Rodada:** apagar **6/8/10 fogos** conforme o nível
  salva um prédio (+200). **Cota:** 2 prédios (padrão)
  ou 3. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, prédios/cota e vidas; as
  linhas de informação mostram fogos ativos, andar da
  escada e apagados/meta (ex.: `FOGOS 1 ANDAR 4`).

## Adaptações declaradas

- Do original vêm o título e o tema dos bombeiros; a
  mecânica de prédio de 4 andares com 5 janelas por
  andar, caminhão e escada posicionáveis, jato alinhado,
  fogo grande a cada 4º pedindo 2 jatos, janela queimada
  custando vida, rodadas de 6/8/10 fogos por nível, cota
  de 2/3 prédios, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/fire-brigade.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fire-brigade.wav` / `fire-brigade.cas` | `fire-brigade-basic.wav` / `fire-brigade-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fire-brigade-mono.wav` / `fire-brigade-mono.cas` | `fire-brigade-mono-basic.wav` / `fire-brigade-mono-basic.cas` |
| SG6 em blocos | `fire-brigade-sg6.wav` / `fire-brigade-sg6.cas` | `fire-brigade-sg6-basic.wav` / `fire-brigade-sg6-basic.cas` |

Na CG6, céu azul, prédio e caminhão vermelhos, janelas,
escada e textos amarelos, rua verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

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
| `fire-brigade` | `$359D` |
| `fire-brigade-basic` | `$377B` |
| `fire-brigade-mono` | `$354F` |
| `fire-brigade-mono-basic` | `$372D` |
| `fire-brigade-sg6` | `$344C` |
| `fire-brigade-sg6-basic` | `$362A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  bombeiro que alinha caminhão e escada no fogo mais
  antigo e lança o jato — fecha a cota de 2 prédios pelo
  teclado e um prédio pelo joystick 1, além de jato no
  vazio, fogo grande, janela queimando custando vida,
  pausa, cota 3 e derrota por janelas queimadas:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
