# Teacher's Pet — ZX 81 para MC-1000 (sequência 209)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Griffin**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Teacher's Pet**, de Alan Richmond,
type-in para o ZX81 16K em *Sinclair Programs*,
dezembro de 1983, p. 63 (seção ZX-81). A descrição
pública da revista: utilitário que converte notas de
exame em percentuais, coloca as notas em ordem e
mostra uma representação gráfica na tela. O slug
`teachers-pet` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-griffin/` foi renomeada para
`teachers-pet/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O utilitário vira jogo de boletim: cada aluno aparece
com nome, nota e total da prova (por exemplo, NOTA
10 DE 25) e o jogador escolhe o percentual certo
entre 4 cartões contra o relógio. Acerto vale 50
mais o tempo restante, enche a barra do gráfico até
o percentual e ganha a maçã da professora. Erro
risca o cartão, custa 5 segundos e pode tentar
outro; repetir cartão riscado não conta. Dois erros
no mesmo aluno, ou o tempo zerado, custam uma vida
(3 no total).

- Cota de 10 ou 20 acertos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (totais e tempo por
  aluno: fácil totais 10/20 e 30s, normal
  20/25/40/50 e 20s, difícil 40/60/80/120 e 12s),
  **B** muda a cota (10/20), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor entre os cartões,
  **A/Z** pula dois cartões, **M** confirma. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo
  confirma.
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
| CG6 colorida (quadro verde, cartões azuis, texto amarelo, maçã vermelha) | `teachers-pet.wav/.cas` | `teachers-pet-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco, cartões pretos com texto branco) | `teachers-pet-mono.wav/.cas` | `teachers-pet-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, desenho esparso sobre fundo preto) | `teachers-pet-sg6.wav/.cas` | `teachers-pet-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3221, CG6-BASIC $33FF, RG6
$3243, RG6-BASIC $3421, SG6 $3589, SG6-BASIC $3767.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. Como
a cor na SG6 é por byte, a cena é desenhada esparsa
sobre fundo preto, para a cor não vazar para a casa
vizinha, e os textos da pergunta têm respiro entre
as linhas.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, nota batendo
com o percentual e opções distintas com a certa, Q
inerte no teclado, cursor nos quatro sentidos
(O/P/A/Z), erro riscando o cartão e custando 5s,
repetir riscado sem contar, piloto acertando o
percentual até fechar a cota de 10, dois erros
perdendo vida no difícil, derrota sem tempo até
zerar as vidas, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q movendo o
cursor). Tudo verde: CG6 72/72, RG6 73/73 (checagem
extra de preto sobre branco), SG6 72/72. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 a
cena é esparsa sobre fundo preto pela cor por byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/teachers-pet.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
