# Fighter Pilot — CCE MC-1000

Clássico confirmado: **Fighter Pilot** (Digital
Integration, Sinclair ZX81 16K, 1982), primeiro programa
da casa, de David Marshall. Nas descrições públicas
(Sinclair User, nov/1982): simulação de voo **só por
instrumentos, sem gráficos** — uma série de caixas com
leituras (rumo, velocidade, altura, potência) e duas
opções no início: decolar, voar em volta e pousar na
base, ou tentar pousar na pista. Voo cego, só pelos
instrumentos. A versão famosa com gráficos, combate e
quatro bases é a do ZX Spectrum (1983) e **não** é a
convertida aqui.

Implementação original a partir dessas descrições:
nenhuma ROM foi baixada e nenhum código, desenho ou som
do original foi copiado; painel, valores, física
simplificada e sons foram criados para o MC-1000.
Adaptações declaradas: a CG6 ganha uma faixa de
horizonte colorida (a fiel RG6 mantém o painel de
caixas em preto sobre branco, como no ZX81); no
circuito há um farol para contornar antes do pouso;
pontos, patente e níveis são desta conversão.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Sequência 14 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Painel de instrumentos em caixas: **RUMO** (graus),
**VEL** (nós), **ALT** (pés), **V/S** (pés/min),
**POT** (%), **DIST** ao alvo (m), **LAT** (desvio
lateral da pista, m) e **COMB** (%). A pista corre
norte-sul (rumo 000), com 2.000 m.

- **1 — Circuito:** decole rumo 000 (potência máxima e
  nariz para cima acima de ~130 nós), suba a 1.700 pés,
  contorne o farol (a DIST cai) e volte para pousar.
- **2 — Pouso:** começa na aproximação final, trem
  baixo, a 1.250 pés e 5,2 km da pista.

Toque válido: trem baixo, |LAT| até 45 m, dentro da
pista, rumo a 25° do 000, descida até 950 pés/min,
velocidade entre 95 e 185 nós e banco até 12°. Fora
disso é acidente, com o motivo na tela. Depois do
toque, freie até parar. Velocidade baixa demais entra
em **STALL** e o avião afunda; sem combustível, a
potência zera e só resta planar.

Valores desta conversão: **decolagem 100, farol 200,
toque 100–550** conforme a suavidade e o centro da
pista, **sobra de combustível ×2**. Patente de cadete a
ace pela pontuação. Pouso cumprido sobe o nível: farol
mais longe e vento lateral empurrando para leste.
Acidente volta ao nível 1. Recorde mantido entre
partidas, um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `fighter-pilot.wav/.cas`, `fighter-pilot-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `fighter-pilot-sg6.wav/.cas`, `fighter-pilot-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `fighter-pilot-mono.wav/.cas`, `fighter-pilot-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
céu azul, solo verde, pista e painel amarelos, avião
vermelho. A **monocromática RG6** é a fiel ao ZX81,
painel de caixas preto sobre branco. A **SG6** é a
leitura em blocos sobre fundo preto, com os
instrumentos em linhas de texto de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
o horizonte herda a cor das células vizinhas. O
**EMU1000 não renderiza SG6**: a versão foi testada em
harness próprio que decodifica o SG6
(`tests/smoke_z80.py fighter-pilot-sg6`) e ainda não
foi conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **1** circuito e **2** pouso pelo teclado,
**H** ajuda, **fogo** começa o circuito pelo joystick
(não misture no meio do voo; a tecla 9 divide a linha
do fogo).

- Teclado: **Q/A** potência, **O/P** banco (inclinação
  que vira o rumo), **I/K** nariz sobe/desce (o nariz
  segura o trim até mexer de novo), **G** trem de
  pouso, **F** flaps (0–2), **M/espaço** freio no solo.
- Joystick 1: esquerda/direita banco, para trás nariz
  sobe e para frente nariz desce, como manche; toque
  no **fogo** avança a potência em degraus de 25%
  (100 volta a 0) e segurar o fogo no solo freia.
  **G/F** continuam no teclado.

## Construção e testes

Fonte único em `src/fighter-pilot.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, física em subpassos
de 30 Hz medidos nos ticks, matriz lida direto pelo
AY-3-8910, desenho incremental com cache dos valores
do painel). `./build.sh` recompila as três versões nas
duas fitas. Sem soma de comparações booleanas no fonte
(o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
< `$4000`): CG6 gaming 14105 bytes / `$3819`, CG6 BASIC
13858 / `$39F7`; mono gaming 14130 / `$3832`, mono
BASIC 13883 / `$3A10`; SG6 gaming 13332 / `$3514`, SG6
BASIC 13085 / `$36F2`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões):
título, ajuda e volta, modo pouso na aproximação,
potência Q/A, banco O/P com rumo, nariz I/K com razão
de subida, trem G, flaps F, stall e saída, freio sem
efeito no ar, toque suave com pontos e placar
espelhado, rolagem freando até o pouso cumprido com
nível e recorde, acidente sem trem, circuito com
decolagem pontuada, farol contornado abrindo o retorno
e joystick (fogo começa, manche banca e levanta o
nariz, fogo gira a potência até zero e segurado freia
no solo). **37/37 verificações em cada versão** (CG6,
SG6 e mono RG6).

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.
