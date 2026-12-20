# Leap Frog — ZX81 → CCE MC-1000

Sequência 129 do conjunto ZX 81 - MC 1000. Código C original
(z88dk `+mc1000`), regras recriadas de descrições públicas do
gênero; sem ROM, código, arte ou textos copiados do original.
Textos em pt-BR sem acentos nas telas.

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Hungry Hungry Hippos** (jogo de festa). Não há
edição ZX81/TS1000 confirmada nas listas consultadas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff): é jogo
de tabuleiro, com adaptações no ZX Spectrum (Zampabolas, da
System 4, e Piggy Punks, inspirado no tabuleiro). Por isso foi
substituído, com a troca declarada aqui e no cabeçalho do fonte.

Substituto: **Leap Frog**, edição ZX81 16K registrada na
Sinclair Library e anunciada para TS1000/ZX81 em boletim de
usuários Sinclair/Timex de 1983; editora e autor não constam
das listas consultadas. O slug `leap-frog` estava livre no
catálogo, no `repo/` e na sequência 129, conferido antes de
fixar o substituto e de novo antes de escrever. Distinto dos
Frogger/Froggy/Frogs/Croaka-Crawla/Hopper já convertidos: aqui
são 3 faixas de pista, 3 de rio com troncos que carregam o
sapo e 4 tocas para encher por fase.

## Como se joga

O sapo parte da margem de baixo. Atravesse 3 faixas de pista
(2 carros por faixa, sentidos alternados), descanse no
canteiro e cruze o rio sobre troncos que o carregam (a faixa
de cima tem troncos mais curtos). Água mata, carro mata e sair
da tela levado pelo tronco também. Chegar a uma toca livre
vale 100 pontos mais o tempo restante; cada fileira nova rumo
ao topo vale 10. Encher as 4 tocas fecha a fase (+500) e a
seguinte anda mais rápido. São 3 vidas; o relógio é por sapo
(20/40/60 s conforme a opção) e zerar também tira uma vida.
Meta de 1000 pontos para a vitória ao fim das vidas.

## Controles e opções

Título: `A` nível (1-3, velocidade dos carros e troncos),
`Z` tempo por sapo (20/40/60), `2` som ligado/mudo, `H`
ajuda, `M`/ENTER começa no teclado, fogo do joystick 1 começa
no joystick. Não misture teclado e joystick na mesma partida
(Q é o baixo do joystick 1).

Jogo no teclado: `A` salta para cima, `Z` para baixo, `O`/`P`
para os lados, `M` também salta para cima, `D` desiste, `:`
pausa. No joystick 1: direções saltam, fogo salta para cima,
esquerda+direita juntas pausam e voltam. Ao fim: `M` nova
partida, `T` título (teclado).

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido
direto da matriz pelo AY-3-8910 com o registrador 7 reescrito
a cada varredura, desenho incremental sem apagar a cena.

## Versões e fitas

Três versões, cada uma com fita principal (gaming/`TLOAD`) e
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida ($98, margem verde, rio azul, pista vermelha) | `leap-frog` | `leap-frog-basic` | $2A16 / $2BF4 |
| RG6 fiel monocromática ($9E, pretas sobre branco) | `leap-frog-mono` | `leap-frog-mono-basic` | $2A94 / $2C72 |
| SG6 em blocos ($60, tela toda em blocos, placar em blocos) | `leap-frog-sg6` | `leap-frog-sg6-basic` | $2C42 / $2E20 |

Todos os BSS_END abaixo de $4000 (cabem em 16 KB). Cada build
tem `.bin` e `.map` ao lado das fitas `.wav`/`.cas`.
`./build.sh` recompila os seis e confere o limite.

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
e os de título `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`, conferidos visualmente (mono pretas
sobre branco; SG6 em blocos com faixas alinhadas aos blocos
de 2x3, sprites de cor única porque cada bloco SG6 tem uma
cor só; no MC-1000 o SG4/SG6 é global pela porta $80, sem
mistura de texto e blocos célula a célula).

## Adaptações declaradas

- As regras detalhadas do Leap Frog original não constam das
  descrições públicas consultadas; o núcleo (pista, rio com
  troncos, tocas, vidas, tempo por sapo) foi recriado do
  gênero e declarado aqui.
- 2 carros por faixa e 2 troncos por faixa, salto discreto de
  4 unidades, meta de 1000 pontos e bônus de fase são escolhas
  desta conversão para caber em 16 KB nas três versões.
- Sem tartarugas que mergulham, sem mosca bônus, sem jacaré e
  sem sapo acompanhante: a faixa superior do rio usa troncos
  curtos no lugar.
- Sons curtos pelo AY; sem música.

## Smoke test

`tests/smoke_z80.py <binário>` roda o mesmo roteiro sem pokes
nas três versões: opções do título, ajuda, início limpo,
travessia completa até encher uma toca, pausa e volta,
desistência, nova partida, carro acertando, água matando,
tempo esgotado encerrando e joystick 1 (saltos nas quatro
direções, fogo e pausa esquerda+direita), com conferência do
modo de vídeo, do desenho, do BSS e do registrador 7 do AY.
Resultado: **37/37 verificações em cada versão** (CG6, RG6 e
SG6). Os previews saem desse roteiro.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é teste
de Marcelo no aparelho. A versão SG6 não tem hardware de
referência nesta conversão e o EMU1000 não renderiza SG6;
ela foi conferida só no emulador Z80 do smoke.
