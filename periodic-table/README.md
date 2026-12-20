# Periodic Table — ZX 81 para MC-1000 (sequência 209)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Hare
and the Hedgehog**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Periodic Table**, de S Waller, type-in
para o ZX81 16K em *Sinclair Programs*, abril de
1984, p. 24 (seção ZX-81 da revista). A descrição
pública da revista: ao rodar, a tabela periódica
aparece na tela; como ela é maior que a tela, há
rolagem para a esquerda e para a direita com as
teclas 5 e 8, com as abreviaturas dos elementos
químicos, útil para quem estuda química. O slug
`periodic-table` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada
`the-hare-and-the-hedgehog/` foi renomeada para
`periodic-table/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O utilitário vira jogo: a tabela resumida dos grupos
principais (colunas 1A a 8A, na notação da época, 7
períodos, 44 elementos com símbolo e número atômico)
fica na tela e o pedido aparece embaixo — ache o
elemento com o cursor e selecione a casa. Acerto
vale 100 mais o tempo restante e a casa fica marcada;
erro custa 5 segundos; três erros no mesmo elemento,
ou o tempo zerado, custam uma vida (3 no total).
Casa vazia só apita, sem erro.

- Cota de 6 ou 10 elementos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (fácil pede nome e
  símbolo com 45s, normal só o nome com 30s, difícil
  o número atômico com 20s), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** seleciona a casa. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo
  seleciona.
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
| CG6 colorida (fundo verde, casas azuis com símbolo e número amarelos, achado verde, cursor e cabeçalho vermelhos) | `periodic-table.wav/.cas` | `periodic-table-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco, achado em preto com símbolo branco) | `periodic-table-mono.wav/.cas` | `periodic-table-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, símbolo em blocos 3x3 alternando amarelo e azul por coluna, achado verde) | `periodic-table-sg6.wav/.cas` | `periodic-table-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D61, CG6-BASIC $2F3F, RG6
$2D9A, RG6-BASIC $2F78, SG6 $2FAA, SG6-BASIC $3188.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. O
número atômico não cabe na casa SG6, então nessa
versão o nível difícil pede o nome do elemento em
vez do número (adaptação declarada).

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, alvo em casa
cheia e 44 casas cheias, Q inerte no teclado, cursor
nas quatro direções, casa vazia sem erro, piloto que
acha os elementos até fechar a cota de 6, erro
custando 5s no difícil, derrota sem tempo até zerar
as vidas, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q movendo o cursor). Tudo
verde: CG6 72/72, RG6 73/73 (checagem extra de preto
sobre branco), SG6 72/72. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (na SG6 o símbolo é bloco 3x3
sobre fundo preto, pela cor por byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/periodic-table.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
