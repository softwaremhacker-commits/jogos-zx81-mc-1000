# Dodge-it — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da sequência 134 do conjunto ZX 81 - MC 1000.
Nada publicado no GitHub.

## Troca declarada

O cogitado era **Red Light Green Light** (brincadeira de
rua). Não há edição ZX81/TS1000 confirmada nas fontes
consultadas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff): só aparecem a brincadeira e jogos
modernos com esse nome.

Substituto confirmado: **Dodge-it**, da Fawkes Computing,
na fita **Gamestape 1** para ZX81 16K (1983) — catalogado
na Sinclair Library e no Spectrum Computing, com resenhas
na Sinclair User nº 30 e na ZX Computing nº 13. O slug
`dodge-it` estava livre no catálogo, no `repo/` e na
sequência 134 (conferido antes de fixar o substituto e de
novo antes de escrever); é distinto de Dodgems (CDS), já
convertido.

## Mecânica (descrições públicas)

O personagem anda em sentido anti-horário por pistas
concêntricas comendo pontos e deixando migalhas; na volta
pela mesma pista, come as migalhas e deixa pontos de novo.
O único controle é trocar de pista nas aberturas, com as
teclas de cursor. Um monstro anda em sentido horário pelas
pistas e deve ser evitado. Um morango aparece ao acaso e
dá pontos de bônus, mas a brecha deixada por ele pode ser
usada pelo monstro para trocar de pista, dificultando o
jogo a cada bônus. São quatro níveis de velocidade, do
aprendiz ao suicida, com recorde.

## Adaptações declaradas

- Regras recriadas de descrições públicas, em C original;
  sem ROM, código, arte ou textos copiados.
- Textos em pt-BR sem acentos (limite da fonte).
- Quatro pistas retangulares concêntricas, com aberturas
  no meio dos quatro lados; a direção pedida (para dentro
  ou para fora) fica guardada até a próxima abertura.
- Ponto vale 10 e vira migalha; migalha vale 2 e vira
  ponto de novo. Morango vale 100 e aparece periodicamente
  numa pista ao acaso.
- Três vidas; ser pego pelo monstro custa uma vida e
  reposiciona os dois. Recorde guardado na sessão.
- O monstro troca de pista nas aberturas com chance
  crescente a cada morango comido e nos níveis altos ganha
  passos extras.

## Controles

- Título: **V** velocidade (1 aprendiz, 2 normal,
  3 rápido, 4 suicida), **2** som, **H** ajuda,
  **M**/ENTER começa no teclado; fogo do joystick 1
  começa no joystick. Não misture teclado e joystick
  (Q é o baixo do joystick 1, não tecla de jogo).
- Jogo (teclado): **A** cima, **Z** baixo, **O** esquerda,
  **P** direita — a direção indica para onde trocar de
  pista na abertura. **D** desiste, **:** pausa.
- Jogo (joystick 1): direções trocam de pista nas
  aberturas; esquerda+direita pausa/volta.

Modo de jogo do MC-1000, IRQ própria de tick, teclado lido
direto da matriz pelo AY-3-8910 (registrador 7 reescrito a
cada varredura), desenho incremental sem flicker.

## Versões e builds

Três versões, cada uma com a fita principal (gaming,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS (com `.bin`/`.map` ao lado).

| Build | BSS_END |
|---|---|
| `dodge-it` (CG6 colorida) | $2CF5 |
| `dodge-it-basic` | $2ED3 |
| `dodge-it-mono` (RG6 fiel, preto sobre branco) | $2D43 |
| `dodge-it-mono-basic` | $2F21 |
| `dodge-it-sg6` (SG6 em blocos, tela toda) | $2F84 |
| `dodge-it-sg6-basic` | $3162 |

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
nas três versões): **33/33** na CG6, **33/33** na RG6 e
**33/33** na SG6 — título e opções de velocidade/som,
ajuda, início no teclado, jogador andando e comendo
pontos, monstro andando em sentido horário, troca de
pista na abertura, morango aparecendo, pausa,
desistência, recorde, volta ao título, partida inteira na
velocidade suicida até perder as 3 vidas, início e troca
de pista no joystick, pausa por esquerda+direita e AY sem
violação de direção.

O smoke não prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid real são teste de Marcelo;
o SG6 não tem teste em hardware e o EMU1000 não renderiza
SG6.
