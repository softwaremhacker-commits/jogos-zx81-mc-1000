# ZX-Scramble — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 587 da frente ZX 81 - MC 1000.
A nave voa por uma caverna fortificada que
rola sem parar: caças inimigos vêm pela
direita numa das cinco faixas de altura e
fortalezas avançam pelo chão da caverna.
Atire nos caças alinhados e bombardeie as
fortalezas na zona, ao longo de 3 fases.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Estacadamen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **ZX-Scramble**, jogo para **ZX81 16K** em
  código de máquina, um dos 8 jogos da
  **Cassette 4** de **Michael Orwin**;
- anunciado em ***Sinclair User*** nº **7**,
  **outubro de 1982** (anúncio repetido no
  nº 8, novembro de 1982), com a descrição:
  “com 3 fases; bombardeie e atire o caminho
  pelas cavernas fortificadas”;
- o corpo do anúncio confere: “Cassette 4 —
  8 games for 16k ZX81” e “ZX-SCRAMBLE
  (machine code) with 3 stages”. É material
  do ZX81, não de Spectrum nem de ZX80;
- distinto do Scramble da Mikro-Gen e do
  QS Scramble, já convertidos na frente.

Anti-duplicado: título, slug `zx-scramble`,
variantes com e sem hífen, com espaço e tudo
junto, e fonte+edição+seção da cassete foram
conferidos nos três catálogos da frente
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas
as pastas `sequencia-*/` — livres. Um primeiro
substituto cogitado nesta conversão,
`planet-lander`, foi abandonado ao surgir slug
igual de outro conversor na mesma sequência;
a pasta reservada foi então renomeada para
`zx-scramble/` como reserva imediata, e as
pastas das sequências 587 e 588 foram
reconferidas antes de finalizar, sem slug
igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública do anúncio, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda a velocidade do
  avanço), **B** alterna a cota (8 ou 12
  alvos), **H** abre a ajuda e **ENTER**
  começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o
  controle, sem misturar teclado e joystick
  na mesma partida.
- A nave voa numa das **5 faixas** numeradas
  da caverna, que rola da direita para a
  esquerda. Os alvos alternam: **caça** numa
  faixa e **fortaleza** no chão.
- Mudar de faixa: **A/Z** ou **O/P**; no
  joystick 1, sobe/desce ou esquerda/direita.
  **M** (ou o fogo) atira e solta a bomba.
  **Q** é inerte no teclado (é o “baixo” do
  joystick 1).
- Caça: alinhe a nave na faixa dele e atire.
  Fortaleza: solte a bomba com ela na **zona**
  à frente da nave. Alvo destruído vale
  **100 pontos**; tiro ou bomba fora do alvo
  trava a arma por um instante.
- Caça que alcança a nave na mesma faixa, ou
  fortaleza que chega e atira, custa **1
  vida**; são **4 vidas**. Caça que passa por
  outra faixa só quebra a sequência.
- A cada 3 alvos a **fase** sobe (até a 3ª) e
  o avanço acelera um pouco. Na metade da
  cota, **vida extra**. Cumprir a cota paga
  bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- Da descrição pública constam as 3 fases, o
  bombardeio e o tiro pelas cavernas
  fortificadas; as 5 faixas de altura, a
  alternância caça/fortaleza, a zona da bomba,
  a trava da arma no erro e as 4 vidas são a
  recriação desta conversão.
- Nível (A), cota 8/12 (B), vida extra na
  metade, bônus 300 + 100/vida, pausa e ajuda
  seguem o padrão da frente.
- O marcador de faixas numerado e o joystick 1
  seguem o padrão de controle da frente.

## Versões e arquivos

Mesmo fonte C (`src/zx-scramble.c`), três
versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

| Versão | TLOAD (gaming) | BASIC (LOAD+RUN) |
|---|---|---|
| CG6 colorida | `zx-scramble.wav` / `.cas` | `zx-scramble-basic.wav` / `.cas` |
| RG6 fiel preto sobre branco (`-DMONO`) | `zx-scramble-mono.wav` / `.cas` | `zx-scramble-mono-basic.wav` / `.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `zx-scramble-sg6.wav` / `.cas` | `zx-scramble-sg6-basic.wav` / `.cas` |

Na CG6, caverna azul com paredes amarelas e
nave e alvos vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o
placar também em blocos.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só a nave, o alvo, o feixe, as
paredes da caverna e o HUD mudam por quadro).
`./build.sh` recompila os seis builds e confere
`BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título
`preview-title*.png`, conferidos visualmente.

## Testes

Smoke sem pokes em `tests/smoke_z80.py`
(python do venv com `z80` + `pillow`), verde
nas três versões — CG6 92/92, RG6 93/93
(checagem extra preto sobre branco) e SG6
92/92 — cobrindo título, nível, cota, ajuda,
Q inerte, mudança de faixa O/P, bomba na
fortaleza e tiro no caça, metade da cota com
vida extra, bônus, fortaleza custando vida,
pausa/R/T, cota 12, joystick 1, derrota e
`BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2E12`,
CG6 BASIC `$2FF0`, RG6 `$2E2F`, RG6 BASIC
`$300D`, SG6 `$2F9E`, SG6 BASIC `$317C` —
todos abaixo de `$4000`.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização
  em hardware real ou no MAME4droid.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar
  vai em blocos. O EMU1000 não renderiza SG6;
  para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa
  opção.

Pasta final com exatamente 40 itens, sem
`__pycache__`.
