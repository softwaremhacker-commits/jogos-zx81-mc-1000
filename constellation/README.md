# Constellation — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da sequência 135 do conjunto ZX 81 - MC 1000.
Nada publicado no GitHub.

## Troca declarada

O cogitado era **Capture the Flag** (brincadeira de rua).
Não há edição ZX81/TS1000 confirmada nas fontes consultadas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers,
zx81stuff): o jogo de computador desse nome consta para
Atari 8-bit e VIC-20 (Sirius Software, 1983) e para DOS
(1993), além da brincadeira tradicional.

Substituto confirmado: **Constellation**, da Bug-Byte, para
ZX81 (1981), catalogado pelo Centre for Computing History
como programa para traçar as estrelas acima do observador a
qualquer hora e em qualquer lugar. O slug `constellation`
estava livre no catálogo, no `repo/` e na sequência 135
(conferido antes de fixar o substituto e de novo antes de
escrever; a pasta reservada `capture-the-flag/` foi
renomeada para `constellation/`).

## Mecânica

O programa de astronomia vira jogo de identificação: uma
constelação é desenhada no céu estrelado e o jogador
escolhe o nome certo entre três opções, contra o relógio
(barra de tempo). São 10 rodadas; 3 erros (incluindo tempo
esgotado) encerram a partida. Acerto vale 100 pontos mais
bônus pelo tempo restante. Oito constelações: Orion, Cruz
do Sul, Ursa Maior, Escorpião, Leão, Touro, Cisne e
Cassiopeia. Recorde guardado na sessão.

Níveis (tecla V no título): 1 com linhas ligando as
estrelas e tempo folgado, 2 com linhas e tempo curto,
3 sem linhas.

## Adaptações declaradas

- Regras recriadas a partir da descrição pública do
  programa; C original, sem ROM, código, arte ou textos
  copiados.
- Formas das constelações simplificadas, com coordenadas
  próprias desenhadas de memória; não é carta celeste
  precisa nem reproduz a tela do original.
- Textos em pt-BR sem acentos (limite da fonte).
- A resposta certa é revelada após cada rodada.

## Controles

- Título: **V** nível (1 com linhas, 2 rápido, 3 sem
  linhas), **2** som, **H** ajuda, **M**/ENTER começa no
  teclado; fogo do joystick 1 começa no joystick. Não
  misture teclado e joystick (Q é o baixo do joystick 1,
  não tecla de jogo).
- Jogo (teclado): **O**/**P** escolhem o nome, **M**
  confirma. **D** desiste, **:** pausa.
- Jogo (joystick 1): esquerda/direita escolhem, fogo
  confirma; esquerda+direita pausa/volta.

Modo de jogo do MC-1000, IRQ própria de tick, teclado lido
direto da matriz pelo AY-3-8910 (registrador 7 reescrito a
cada varredura), desenho incremental sem flicker.

## Versões e builds

Três versões, cada uma com a fita principal (gaming,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS (com `.bin`/`.map` ao lado).

| Build | BSS_END |
|---|---|
| `constellation` (CG6 colorida) | $228D |
| `constellation-basic` | $246B |
| `constellation-mono` (RG6 fiel, preto sobre branco) | $22AE |
| `constellation-mono-basic` | $248C |
| `constellation-sg6` (SG6 em blocos, tela toda) | $2517 |
| `constellation-sg6-basic` | $26F5 |

Todos com BSS_END < $4000 (cabem em 16 KB). `./build.sh`
recompila os seis com o z88dk `+mc1000` local do projeto
do Freeway e confere o limite. No MC-1000 o SG4/SG6 é
global (porta $80), sem mistura de texto e blocos célula a
célula; no SG6 o placar vai em blocos.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`,
conferidos visualmente (mono preto sobre branco).

## Smoke

Smoke Z80 sem pokes (`tests/smoke_z80.py`, mesmo roteiro
nas três versões): **34/34** na CG6, **34/34** na RG6 e
**34/34** na SG6 — título e opções de nível/som, ajuda,
início no teclado, constelação desenhada, escolha com P,
acerto pontuando, segunda rodada, erro contando, terceira
rodada, pausa, desistência, recorde, volta ao título,
partida inteira encerrando com 3 erros, início/escolha/
confirmação no joystick, pausa por esquerda+direita e AY
sem violação de direção.

O smoke não prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid real são teste de Marcelo;
o SG6 não tem teste em hardware e o EMU1000 não renderiza
SG6.
