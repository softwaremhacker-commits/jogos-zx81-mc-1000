# Movie Mogul — ZX81 → CCE MC-1000 (troca declarada)

Preparado por Marcelo Coelho Silva.

Sequência 65 do conjunto **ZX 81 - MC 1000**.

## Troca de título

O título pedido era **Chrono Trigger**. Não se
confirmou edição ZX81: nas descrições públicas
consultadas é jogo da Square lançado originalmente
em 1995 para Super Nintendo (depois PlayStation, DS,
celular e PC), sem ZX81. O substituto é **Movie
Mogul** (Carnell Software, ZX81, no ZX Compendium
de 1983; resenha da Sinclair User de 1982 já o
descreve ao lado de Wumpus Adventure): gestão com
orçamento limitado em que você compra um roteiro,
decide o tipo de filme, contrata diretor, ator e
atriz, decide a cada dia de filmagem quanto gastar
nas opções vendo o orçamento cair e, ao terminar,
recebe o placar final como lucro ou prejuízo do
filme. A resenha cita ainda equilibrar filmagem em
locação e estúdio, a moda entre os cinéfilos e
imprevistos como a briga entre o ator e a atriz
principal. Conferido sem duplicata nos 256 slugs já
convertidos e nas pastas da sequência 65 ao reservar
esta.

Implementação original em C (z88dk, `+mc1000`) a
partir dessa descrição pública: nenhuma ROM baixada,
nenhum código, desenho ou texto do original copiado.

## O jogo

Temporada de **5 filmes** com caixa comum (no
título, **Z/X** escolhe o caixa inicial:
300/200/150). Em cada filme, em menus com cursor:

1. **Roteiro** — simples, bom ou premiado
   (10/30/60, qualidade 15/40/70).
2. **Gênero** — ação, comédia, terror ou romance; o
   gênero da moda do filme (mostrado na tela) rende
   +25 de qualidade.
3. **Diretor** — novato, seguro ou gênio
   (10/30/60, qualidade 10/30/55).
4. **Ator** e 5. **Atriz** — novo, famoso ou estrela
   (5/25/55, qualidade 5/25/50 cada).
6. **5 dias de filmagem** — a cada dia, economia,
   estúdio, locação ou efeitos (0/15/35/60,
   qualidade 2/10/20/32), com imprevistos sorteados:
   briga no set (−8 de qualidade e −10 de caixa),
   chuva na locação (−5) ou cena perfeita (+10).

Gasto acima do caixa é recusado. Na **estreia**, a
bilheteria é quadrática na qualidade total
(qualidade²/160) vezes o público sorteado
(70–130%); lucro ou prejuízo volta ao caixa. Caixa
abaixo do roteiro mais barato (10) é falência. No
fim da temporada, tela final com filmes, sucessos,
caixa, lucro e recorde.

Adaptações declaradas: temporada de 5 filmes com
caixa comum em vez de um filme isolado, menus
gráficos com cursor, gênero da moda visível, 5 dias
de filmagem por filme, imprevistos sorteados e a
fórmula de bilheteria acima.

## Controles

Quem começa escolhe o controle; não misture os dois
no meio.

- **M**, espaço ou ENTER no título: teclado. **I/A**
  sobe/desce o cursor, **O/P** também gira,
  **M**/espaço confirma.
- **Fogo do joystick 1** no título: joystick —
  direções movem o cursor (Q é o baixo do joystick 1
  na matriz), fogo confirma.
- **H**: ajuda. **T** durante o jogo: volta ao título.

O HUD mostra filme, caixa, qualidade e gasto do
filme (na SG6, forma curta em letras de bloco).

## Versões e fitas

Três versões, cada uma com fita principal (modo de
jogo, `TLOAD`) e alternativa (BASIC `LOAD` + `RUN`),
em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `movie-mogul.wav/.cas` | `movie-mogul-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `movie-mogul-mono.wav/.cas` | `movie-mogul-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `movie-mogul-sg6.wav/.cas` | `movie-mogul-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é
global, sem mistura texto+blocos): placar e mensagens
em letras de bloco 3×3 e os menus em blocos 64×48.
**O EMU1000 não renderiza SG6** — essa versão é para
hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD`
e dê Play; na alternativa, `LOAD`, Play e depois
`RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois
carregadores com o z88dk local e confere o limite
duro de 16 KB (BSS abaixo de `$4000`) nos seis
builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| movie-mogul.bin | 8859 | $239B |
| movie-mogul-basic.bin | 8612 | $2579 |
| movie-mogul-mono.bin | 8889 | $23B9 |
| movie-mogul-mono-basic.bin | 8642 | $2597 |
| movie-mogul-sg6.bin | 9805 | $274D |
| movie-mogul-sg6-basic.bin | 9558 | $292B |

Modo de jogo com página reinicializada e placar
espelhado, IRQ própria sem encadear a da ROM (tick
368 Hz), desenho incremental (só o painel da fase,
o cursor, HUD e mensagem quando mudam), matriz de
teclado direta via AY com o registrador 7 reescrito
a cada varredura. Sem soma de comparações booleanas
em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões num emulador Z80 genérico (requer `z80` e
Pillow): título, ajuda, dificuldade Z/X, início pelo
teclado, cursor A/I/P/O, compra do roteiro, gênero
da moda, diretor, ator, atriz, gasto sem dinheiro
recusado, 5 dias de filmagem, estreia com
bilheteria e lucro conferidos, fim de temporada
forçando o filme 5, falência forçando caixa baixo e,
em máquina fresca, início pelo fogo do joystick com
Y/1/Q/I movendo o cursor e fogo confirmando o
roteiro. Resultado: **35/35 nas três versões**
(CG6, RG6 e SG6), previews `preview*.png` conferidos
visualmente. O smoke não prova carga por fita, cores
exatas nem ritmo no hardware — isso fica para o
teste no MAME4droid/hardware.
