# Conversation — ZX 81 para MC-1000 (sequência 221)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Bridegroom**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Conversation**, de Simon Parker
(Leeds), type-in para o ZX81 16K em
*Sinclair Programs*, agosto de 1983, p. 48.
Pela descrição da revista, o jogador conversa
com o computador, que responde às perguntas
digitadas, inclusive pontos filosóficos. O slug
`conversation` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição + página); a pasta
reservada `the-bridegroom/` foi renomeada para
`conversation/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o computador faz uma
pergunta ("COMO VAI VOCE?", "E O TEMPO HOJE?"...)
e o jogador, um balão de fala num quadro de
16×9 casas, junta as 5 palavras da resposta
(F A L O U, +100 cada) e as entrega no terminal
na borda direita, pelo portão de 3 fileiras que
só abre com as 5 palavras — conversa completa
vale +200 e bônus do tempo restante (até 50).
O apagar (3 cargas no início) afasta a
interferência que surge no quadro depois de
alguns segundos e caça o jogador (afastá-la
vale +50); se ela encosta ou o tempo acaba
(75/62/50 segundos conforme o nível), perde-se
uma vida (3 no total) e a conversa recomeça.
Cafés (3 por conversa) valem +25 e recarregam
um apagar; casas de estática atrasam o jogador;
cabos enrolados espalhados pelo quadro
bloqueiam a passagem.

- Cota de 3 ou 5 conversas completas;
  bônus de 100 por vida restante e 10 por carga
  de apagar que sobrar.
- Título: **A** muda o nível (velocidade da
  interferência e tempo da conversa: fácil,
  normal, difícil), **B** muda a cota (3/5),
  **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce o balão, **M** apaga. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o balão, fogo apaga.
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
| CG6 colorida (quadro azul, balão e textos amarelos, palavras e interferência vermelhas, café e cabos verdes) | `conversation.wav/.cas` | `conversation-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `conversation-mono.wav/.cas` | `conversation-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; balão amarelo, palavras vermelhas e quadro azul pela cor por byte) | `conversation-sg6.wav/.cas` | `conversation-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $36F5, CG6-BASIC $38D3, RG6
$371E, RG6-BASIC $38FC, SG6 $3554, SG6-BASIC
$3732.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a palavra pode tingir
a casa vizinha).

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
inerte no teclado, mover o balão nas quatro
direções, apagar com M, piloto que junta as
5 palavras de cada conversa (apagando se a
interferência chega perto), entrega no terminal
até cumprir a cota de 3 conversas e vencer,
tempo curto no difícil, interferência pegando o
jogador até zerar as vidas, pausa/recomeçar/
título, cota 5 e joystick (inclusive o "baixo"
em Q e cota completa pelo joystick). Tudo verde:
CG6 68/68, RG6 69/69 (checagem extra de preto
sobre branco), SG6 68/68. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/conversation.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
