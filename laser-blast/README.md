# Laser Blast — ZX 81 para MC-1000 (sequência 212)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Three
Snake Leaves**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Laser Blast**, de Philip Cole, type-in
para o ZX81 16K em *Sinclair Programs*, agosto de
1983, p. 33 (seção ZX-81 da revista). A descrição
pública da revista: impedir os alienígenas de pousar
na base no planeta Krypton; há seis bases laser, cada
uma acionada pela tecla numérica correspondente, e os
alienígenas não se movem suavemente — saltam. O slug
`laser-blast` e o título estavam livres no catálogo,
no repositório e nas sequências (conferido antes de
fixar, incluindo variantes com e sem hífen; *Laser
Bases*, de Michael Orwin, é outro título); a pasta
reservada `the-three-snake-leaves/` foi renomeada para
`laser-blast/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título e
da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Seis colunas, cada uma com sua base laser no rodapé.
Alienígenas surgem no topo e descem em saltos rumo ao
pouso: quem pousa custa uma vida (3 no total). Atirar
da base da coluna abate o alienígena mais baixo dela.
Cada tiro gasta 5 de combustível (começa com 200);
tiro no vazio também gasta. Tipos de alienígena:
vermelho vale +25, amarelo é bônus de 0 a 100 e verde
devolve +70 de combustível. Sem combustível e sem
alienígena verde em tela, a onda se perde (custa uma
vida e recomeça a onda reabastecido). Abater a cota da
onda fecha a onda (+100, +40 de combustível) e abre
outra, com surgimento e saltos um pouco mais rápidos.

- Cota de 2 ou 3 ondas; bônus final de 100 por vida
  restante e metade do combustível que sobrar.
- Título: **A** muda o nível (cota de abatidos por
  onda e ritmo: fácil 12, normal 16, difícil 20),
  **B** muda a cota (2/3), **H** mostra a ajuda.
- Teclado: **1** a **6** atira da base da coluna
  (como no original); **O/P** escolhe a base e **M**
  atira dela. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: esquerda/direita escolhe a base, fogo
  atira.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, alienígena vermelho, bônus amarelo, combustível e bases verdes, raio amarelo) | `laser-blast.wav/.cas` | `laser-blast-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `laser-blast-mono.wav/.cas` | `laser-blast-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `laser-blast-sg6.wav/.cas` | `laser-blast-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C6B, CG6-BASIC $2E49, RG6
$2C96, RG6-BASIC $2E74, SG6 $2D5F, SG6-BASIC
$2F3D.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então a base escolhida aparece em
vermelho entre as bases azuis.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, Q inerte no
teclado, escolher base com O/P, tiro com M gastando
combustível, piloto que atira com as teclas 1–6 na
coluna do alienígena mais baixo e fecha as duas ondas
da cota, pouso tirando vida até zerar as vidas no
difícil, pausa/recomeçar/título, cota 3 e joystick
(inclusive o "baixo" em Q e onda completa pelo
joystick). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/laser-blast.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
