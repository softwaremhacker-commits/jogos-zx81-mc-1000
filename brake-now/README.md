# Brake Now — ZX 81 para MC-1000 (sequência 179)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Three Little Men
in the Wood**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, The Type Fantastic): é o
conto dos irmãos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Brake Now**, de Leo Sullivan, type-in ZX81 em
*Sinclair Programs*, janeiro de 1985, p. 55 (índice The Type
Fantastic, lista de type-ins ZX80/81 da revista). O slug
`brake-now` estava livre no catálogo, no repositório e na
sequência 179 (conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-three-little-men-in-the-wood/`
foi renomeada para `brake-now/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Pista de 10 faixas, seu carro na fileira de baixo e três carros
do tráfego descendo ao seu encontro. A velocidade (1 a 5) sobe
sozinha com o tempo: quanto mais rápido, mais depressa o tráfego
desce e mais depressa a distância rende postos de controle
(+100 cada). Bater num carro custa uma vida (3 no total).
Passar raspando (faixa vizinha) rende +25; pegar o galão de
reserva rende +50 e esfria o freio.

O freio forte derruba a velocidade para 1 na hora, mas esquenta:
segurar demais zera o freio frio (F no placar) e custa uma vida.
Soltar o freio deixa ele esfriar de novo.

- Cota de 6 ou 10 postos; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo do tráfego e da aceleração:
  fácil/normal/difícil), **B** muda a cota (6/10), **H** mostra a
  ajuda.
- Teclado: **O/P** esterça, **A** acelera, **Z** reduz, **M**
  freia forte. A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita esterça, cima acelera, baixo
  reduz, fogo freia forte.
- Quem começa a partida escolhe o controle (ENTER/M = teclado;
  fogo ou direção do joystick = joystick). Não misture os dois
  no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao
  título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas
WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (pista azul, carro amarelo, tráfego vermelho) | `brake-now.wav/.cas` | `brake-now-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `brake-now-mono.wav/.cas` | `brake-now-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `brake-now-sg6.wav/.cas` | `brake-now-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`): CG6 $2BDD,
CG6-BASIC $2DBB, RG6 $2C06, RG6-BASIC $2DE4, SG6 $2B03,
SG6-BASIC $2CE1.

Na SG6, o modo semigráfico do MC-1000 é global (porta $80): a
tela toda é de blocos, sem mistura de texto com blocos célula a
célula — por isso o placar e as mensagens também são desenhados
em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de
`mc1000.zip`, inicie a máquina até o prompt BASIC, monte e
rebobine a fita no Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e aguarde. Na reserva
BASIC, monte a fita `-basic`, digite `LOAD`, aperte Play e
depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões:
opções de nível/cota, ajuda, Q inerte no teclado, esterço nas
duas direções, acelerar/reduzir/frear (com o freio esquentando),
piloto que desvia do tráfego até fechar a cota de 6, derrota
batendo nos carros, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 66/66, RG6 67/67
(checagem extra de preto sobre branco), SG6 66/66. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e os três de
título) saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita, cores exatas,
ritmo e leitura do teclado/joystick no MAME4droid real são teste
de Marcelo. A versão SG6 não tem teste em hardware e o EMU1000
não renderiza SG6.

## Arquivos

- `src/brake-now.c` — fonte C original (z88dk +mc1000), modo de
  jogo, IRQ própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
