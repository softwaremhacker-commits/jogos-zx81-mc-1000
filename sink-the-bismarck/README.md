# Sink the Bismarck — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 274 da frente ZX 81 - MC 1000. Jogo de artilharia
naval: em patrulha no Mar do Norte, o Bismarck surge da
neblina à direita e se aproxima; ajuste a elevação e a
velocidade inicial do canhão e afunde-o antes que ele chegue.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Two Bags”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Sink the Bismarck**, tirado do livro *Peek, Poke, Byte
  and RAM — Basic Programming for the ZX-81*, de **Ian
  Stewart e Robin Jones** (Shiva Publishing, 1982);
- revista ***Sinclair Programs***, edição de **maio/junho de
  1982**, página **46**;
- o corpo da edição foi conferido: patrulha de rotina no Mar
  do Norte, da neblina aparece o Bismarck e, ajustando a
  elevação e a velocidade inicial de um canhão, o jogador
  tenta afundá-lo. A edição é ZX80/ZX81 e a listagem usa
  `PRINT AT` — não é type-in de Spectrum.

Anti-duplicado: slug `sink-the-bismarck`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livre. A pasta reservada `the-two-bags/` foi renomeada para
`sink-the-bismarck/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 navios), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **A/Z** ajustam a elevação (1–9), **O/P** a velocidade
  inicial (1–9) e **M** (ou fogo) atira. No joystick 1,
  cima/baixo, esquerda/direita e fogo fazem o mesmo.
- O alcance do obus é **elevação × velocidade / 5** colunas a
  partir do canhão. Acerto direto na **superestrutura** afunda
  na hora e vale **+100**; acerto no **casco** vale **+25** e
  dois acertos no casco afundam com **+50** extras.
- Erro aproxima o Bismarck uma coluna, e ele também se
  aproxima com o tempo; se chegar ao canhão, custa uma vida.
  A mensagem diz se o tiro foi curto ou longo demais.
- Níveis: o Bismarck se aproxima mais rápido do fácil ao
  difícil.
- **Cota:** 4 navios (padrão) ou 6. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, afundados/cota, vidas, distância do
  Bismarck (`D` e a barra), número do navio, elevação,
  velocidade e dano no casco (`BIS n E.. V.. D..`).

## Adaptações declaradas

- A fórmula de alcance discreta (elevação × velocidade / 5),
  a aproximação do Bismarck com o tempo e a cada erro, o dano
  no casco, níveis, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente; o original é ajustar elevação e
  velocidade inicial para afundar o navio que surge da neblina.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sink-the-bismarck.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sink-the-bismarck.wav` / `sink-the-bismarck.cas` | `sink-the-bismarck-basic.wav` / `sink-the-bismarck-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sink-the-bismarck-mono.wav` / `sink-the-bismarck-mono.cas` | `sink-the-bismarck-mono-basic.wav` / `sink-the-bismarck-mono-basic.cas` |
| SG6 em blocos | `sink-the-bismarck-sg6.wav` / `sink-the-bismarck-sg6.cas` | `sink-the-bismarck-sg6-basic.wav` / `sink-the-bismarck-sg6-basic.cas` |

Na CG6, mar azul, canhão e obus amarelos, Bismarck vermelho
e neblina/ondas verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, canhão amarelo, Bismarck vermelho e neblina
azul em blocos sobre fundo preto, com o placar também em
blocos.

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
| `sink-the-bismarck` | `$2F3C` |
| `sink-the-bismarck-basic` | `$311A` |
| `sink-the-bismarck-mono` | `$2F00` |
| `sink-the-bismarck-mono-basic` | `$30DE` |
| `sink-the-bismarck-sg6` | `$2F39` |
| `sink-the-bismarck-sg6-basic` | `$3117` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  elevação/velocidade/posição do Bismarck, resolve a combinação
  de alcance para o acerto direto e afunda a cota pelo teclado
  e um navio pelo joystick 1, além de aproximação com o tempo,
  erros até a chegada, pausa, cota 6 e derrota:
  - CG6: **78/78**;
  - RG6: **79/79** (checagem extra preto sobre branco);
  - SG6: **78/78**.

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
