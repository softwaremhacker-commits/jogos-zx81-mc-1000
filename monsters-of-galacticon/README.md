# Monsters of Galacticon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Old Woman
and the Wine"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Monsters of Galacticon**, de **Daniel Isaaman e Jenny
  Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **p. 14** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `monsters-of-galacticon` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen e variantes de grafia). A pasta
reservada `the-old-woman-and-the-wine/` foi renomeada para
`monsters-of-galacticon/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O pouso em Galacticon foi fácil, mas o planeta tem os
monstros mais feios do universo: **Sulfacidor, Flamgondar,
Balnolotin e Golandor** avançam pela planície contra o seu
grupo de **5 exploradores**. Cada espécie só cai para uma das
três armas — **1 pistola de raios, 2 espada laser, 3
detonador tripton** — e a fraqueza de cada uma é
**embaralhada a cada jogo**: descubra por tentativa e erro e
lembre para os próximos.

- **Arma errada** faz o monstro **avançar 2 casas** e fica
  marcada como tentada naquela espécie; com duas erradas, a
  certa é **revelada** (estrela sobre o monstro).
- Se o monstro **alcança o grupo**, um explorador cai e ele
  recua para tentar de novo.
- Acerto vale **100 pontos** mais **bônus de distância** (5
  por casa que faltava para chegar) e repõe **3 de tempo**; a
  cada cinco monstros um é **dourado** e vale **+50** extras.
- **Cota: 8 ou 12 monstros mortos** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por explorador
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** o avanço dos monstros acelera.
- **A** no título muda o nível (fácil / normal / difícil —
  avanço e tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a planície com o monstro avançando
casa a casa, o avanço extra da arma errada, a marcação das
armas tentadas e a revelação da fraqueza, a perda de um
explorador quando o monstro alcança o grupo, pontos e bônus
de distância, monstro dourado, avanço mais rápido na metade
da cota e cota são acréscimos do molde sobre a descrição
pública (4 espécies, grupo de 5, 3 armas e fraqueza
embaralhada a cada jogo).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** troca de arma, **1/2/3**
  escolhe a arma direto, **M** atira. A tecla **Q** é inerte
  no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita/cima/baixo** troca de
  arma e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/monsters-of-galacticon.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `monsters-of-galacticon.wav` / `.cas` | `monsters-of-galacticon-basic.wav` / `.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `monsters-of-galacticon-mono.wav` / `.cas` | `monsters-of-galacticon-mono-basic.wav` / `.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `monsters-of-galacticon-sg6.wav` / `.cas` | `monsters-of-galacticon-sg6-basic.wav` / `.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `monsters-of-galacticon` (CG6 gaming) | `$38D1` |
| `monsters-of-galacticon-basic` (CG6 BASIC) | `$3AAF` |
| `monsters-of-galacticon-mono` (RG6 gaming) | `$38F5` |
| `monsters-of-galacticon-mono-basic` (RG6 BASIC) | `$3AD3` |
| `monsters-of-galacticon-sg6` (SG6 gaming) | `$395E` |
| `monsters-of-galacticon-sg6-basic` (SG6 BASIC) | `$3B3C` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **95/95**
- RG6: **96/96** (checagem extra de preto sobre branco)
- SG6: **95/95**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, troca de arma por O/P, A/Z e teclas 1/2/3,
arma errada avançando 2 casas, piloto automático por
tentativa e erro lembrando a fraqueza de cada espécie até
cumprir a cota, metade da cota, monstro dourado, bônus,
avanço sozinho, derrota parado no difícil (grupo de 5
zerando), pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/monsters-of-galacticon.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
