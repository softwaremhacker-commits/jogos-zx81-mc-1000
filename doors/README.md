# Doors — ZX 81 para MC-1000 (sequência 191)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Fox
and the Geese**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é o conto 86 dos Grimm (a
raposa e os gansos), sem jogo ZX81 localizado com
esse nome.

Substituto: **Doors**, type-in para o ZX81 de Raymond
Mitchell em *Sinclair Programs*, outubro de 1983,
p. 54 (lista The Type Fantastic dos type-ins da
revista, seção ZX80/81; a mesma lista registra outro
Doors, de Darren Wombwell, junho de 1983, p. 27). O
slug `doors` estava livre no catálogo
(`CATALOGO-ZX81.md`), no repositório e na sequência
191 (conferido antes de fixar); a pasta reservada
`the-fox-and-the-geese/` foi renomeada para `doors/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(portas), com as adaptações declaradas abaixo. Textos
em pt-BR sem acentos.

## Como jogar

Você é o porteiro do hotel, com a bandeja no saguão,
em frente a 7 portas. Das portas caem chaves: apanhar
uma vale +10, e a chave dourada vale +30. Chave que
bate no chão soma perda — com 5 perdas, perde uma
vida (3 no total). De vez em quando cai um vaso de
flores: apanhá-lo custa uma vida, mas com o
guarda-chuva aberto ele rebate (+5) e a chave
escorrega sem contar perda (também sem pontuar).
Você tem 3 campainhas: tocar uma recolhe toda chave
que está no ar (+5 cada, sem contar na cota).

- Cota de 12 ou 20 chaves apanhadas; bônus de 100
  por vida restante e 20 por campainha que sobrar.
- Título: **A** muda o nível (ritmo da queda:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move, **A** ou **M** toca a
  campainha, **Z** abre o guarda-chuva (segurar). A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move, cima ou fogo
  toca a campainha, baixo abre o guarda-chuva.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (saguão verde, portas amarelas com batente azul, vaso e chave dourada vermelhos) | `doors.wav/.cas` | `doors-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `doors-mono.wav/.cas` | `doors-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `doors-sg6.wav/.cas` | `doors-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BC7, CG6-BASIC $2DA5, RG6
$2BF6, RG6-BASIC $2DD4, SG6 $2B10, SG6-BASIC $2CEE.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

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
teclado, movimento, campainha, guarda-chuva aberto e
fechado, piloto que se posiciona sob a chave e desvia
de vaso até fechar a cota de 12, derrota parado no
nível difícil, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q abrindo o
guarda-chuva). Tudo verde: CG6 64/64, RG6 65/65
(checagem extra de preto sobre branco), SG6 64/64. Os
6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews de jogo foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware real e o EMU1000 não
renderiza SG6.

## Arquivos

- `src/doors.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
