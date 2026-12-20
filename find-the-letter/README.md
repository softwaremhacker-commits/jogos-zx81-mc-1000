# Find the Letter — ZX 81 para MC-1000 (sequência 220)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Bittern and the Hoopoe**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Find the Letter**, de R Banks
(Leigh-on-Sea, Essex), type-in para o ZX81 de 16K
em *Sinclair Programs*, fevereiro de 1984, p. 27
(seção ZX-81). Pela descrição da revista, o jogador
tem 15 segundos para achar a letra que o computador
escolheu, palpitando a letra no teclado. O slug
`find-the-letter` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição + página); a pasta reservada
`the-bittern-and-the-hoopoe/` foi renomeada para
`find-the-letter/`. Um outro conversor da mesma
sequência 220 escolheu `electricity-bill` antes,
por isso esse título não foi usado aqui.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o palpite vira um cursor no
quadro do alfabeto — A–M na fileira de cima, N–Z
na de baixo — e o jogador palpita a letra sob o
cursor antes de o tempo acabar (25/15/10 segundos
conforme o nível; 15 no normal, como no original).
Acerto vale 100 mais o bônus do tempo restante
(até 50) e +50 se for de primeira; a cada quarta
letra ela é dourada e vale o dobro. Erro marca a
letra no quadro, custa 10 pontos e dá a dica
**ANTES** ou **DEPOIS** no alfabeto, com seta na
tela; repetir a mesma letra não conta de novo. O
limite de erros por letra (8/6/4 conforme o nível)
ou o tempo esgotado custa uma vida (3 no total) e
a letra certa é revelada na mensagem. A lupa no
canto do quadro gasta uma das 3 dicas e elimina
as letras longe da escondida.

- Cota de 8 ou 12 letras; bônus de 100 por vida
  restante e 10 por dica que sobrar.
- Título: **A** muda o nível (tempo por letra e
  limite de erros: fácil, normal, difícil), **B**
  muda a cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor, **A/Z** troca de
  fileira, **M** palpita (ou usa a lupa). A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move o cursor,
  cima/baixo troca de fileira, fogo palpita.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (fundo azul, letras e textos amarelos, cursor e letra dourada vermelhos, erradas e lupa verdes) | `find-the-letter.wav/.cas` | `find-the-letter-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `find-the-letter-mono.wav/.cas` | `find-the-letter-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; letras amarelas, cursor vermelho, erradas azuis pela cor por byte) | `find-the-letter-sg6.wav/.cas` | `find-the-letter-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $30E7, CG6-BASIC $32C5, RG6
$3107, RG6-BASIC $32E5, SG6 $30C9, SG6-BASIC
$32A7.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a letra vizinha pode
tingir-se da cor do cursor ou da errada ao lado).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, cursor nas duas fileiras, erro
que marca a letra e dá a dica antes/depois,
repetir sem contar erro, lupa que gasta dica e
elimina as letras longe, piloto que move o cursor
até a letra escondida e palpita até cumprir a cota
de 8 letras e vencer, tempo e limite de erros no
difícil, errar até zerar as vidas, pausa/
recomeçar/título, cota 12 e joystick (inclusive o
"baixo" em Q trocando de fileira e cota completa
pelo joystick). Tudo verde: CG6 76/76, RG6 77/77
(checagem extra de preto sobre branco), SG6
76/76. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/find-the-letter.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
