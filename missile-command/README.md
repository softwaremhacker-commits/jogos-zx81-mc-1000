# Missile Command — ZX81 → CCE MC-1000

Sequência 24 do conjunto **ZX 81 - MC 1000**.

Preparado por Marcelo Coelho Silva.

## Confirmação da edição ZX81

Busca pública confirmou registros de *Missile Command* para Sinclair ZX-81
(inclusive listagem em base pública de jogos, *Missile Defense* ZX81 16K de
1983 e *Missile Command — Chroma Extension* ZX81 16K). Portanto o título foi
mantido, sem substituição. Esta é uma recriação original, escrita do zero a
partir das descrições públicas das regras: nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Como jogar

Defenda **6 cidades** e **3 bases antimísseis** dos mísseis balísticos que
descem mirando o solo.

- Mova a mira com **Q** (cima), **A** (baixo), **O** (esquerda) e **P**
  (direita) — ou **5 6 7 8**.
- **M** ou **espaço** atira da base viva mais próxima com munição
  (10 tiros por base em cada onda). O míssil explode na mira e a nuvem,
  que cresce e encolhe, destrói os mísseis inimigos que a tocarem —
  explosões encadeiam.
- Míssil que atinge o solo destrói a cidade ou base do ponto de impacto.
- Fim da onda: bônus de 100 por cidade sobrevivente e 5 por tiro restante;
  bases e munição são restauradas, cidades perdidas não voltam.
- Ondas seguintes têm mais mísseis e descida mais rápida; do nível 3 há
  MIRV (míssil que se divide em voo). Pontos: 25 × nível por míssil abatido.
- O jogo termina quando as 6 cidades caem. **H** abre a ajuda no título,
  **ENTER** pausa/retoma e **T** abandona para o título.

Quem começa escolhe o controle: **M/espaço/ENTER** começa no teclado;
o **fogo do joystick** começa no joystick (direções e fogo pelo manche).
Não misture os dois no meio da partida — as linhas do joystick 1 são as
mesmas da matriz do teclado.

## Versões (mesmo fonte, três modos de vídeo)

| Versão | Modo | Fita principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192, 4 cores (céu azul, solo verde) | `missile-command.wav` / `.cas` | `missile-command-basic.*` |
| Fiel monocromática | RG6/HGR 256×192 | `missile-command-mono.wav` / `.cas` | `missile-command-mono-basic.*` |
| Blocos | SG6 64×48 elementos | `missile-command-sg6.wav` / `.cas` | `missile-command-sg6-basic.*` |

A versão SG6 usa o A/S global da porta $80 (tela inteira em blocos, sem
misturar texto com blocos; placar em letras de bloco). Ressalva: o EMU1000
não renderiza SG6 — ela é testada no harness próprio do smoke test, sem
teste em hardware real.

Todas cabem em **16 KB** (BSS abaixo de $4000, conferido no `build.sh`).

## Carregando

Principal (modo de jogo): copie o `.wav` para a pasta `roms` ao lado de
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte Play no
Controle da Fita. A tela fica parada depois do `TLOAD` enquanto a máquina
escuta — é esperado.

Alternativa: monte o `-basic.wav`, digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo). As fitas foram geradas com
`-Cz--fast`, boas para emulador; para hardware real, recompilar sem essa
opção.

## Técnica

z88dk `+mc1000`, modo de jogo do MC-1000 (`-subtype=gaming`, página de
variáveis reinicializada, placar espelhado, IRQ da ROM não encadeada, tick
próprio de 368 Hz), matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura, desenho incremental (rastros
ponto a ponto; só mira, cabeças e explosões são apagadas). Sem soma de
comparações booleanas. `./build.sh` recompila as três versões nas duas
fitas; `tests/smoke_z80.py` joga o mesmo roteiro nas três versões
(teclado e joystick) num emulador Z80 e gera os previews.

O smoke test não prova carga por fita, cores exatas, ritmo nem leitura de
teclado no aparelho — isso fica para o teste no MAME4droid.
