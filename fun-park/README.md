# Fun Park — ZX81 → CCE MC-1000 (troca declarada)

Preparado por Marcelo Coelho Silva.

Sequência 60 do conjunto **ZX 81 - MC 1000**.

## Troca de título

O título pedido era **Theme Park**. Não se confirmou edição
ZX81: Theme Park (Bullfrog, 1994) saiu para DOS, Amiga e
consoles, sem ZX81, conforme a lista pública de jogos de
gestão de parques. O substituto é **Fun Park ZX81**, de
Jonathan Cauldwell, gestão de parque de diversões para ZX81
com interface Chroma: a descrição pública na página do autor
diz ser a conversão do Fun Park de Spectrum 16K, com mais
brinquedos, visitantes e opções. Resenhas públicas do
original descrevem começar com 1.500, equilibrar pesquisa e
desenvolvimento, publicidade, segurança e atrações — de
tobogã a montanha-russa, cafés, estátuas e árvores —,
caminhos e áreas de fila, visitantes de palitinho e mau
comportamento contido com mais segurança. Conferido sem
duplicata nos 236 slugs já convertidos e nas pastas da
sequência 60 ao reservar esta.

Implementação original em C (z88dk, `+mc1000`) a partir
dessas descrições públicas: nenhuma ROM baixada, nenhum
código, desenho ou texto do original copiado — desenhos,
textos e sons são próprios.

## O jogo

Grade 16×9 com portaria, caminho inicial e árvores. Começa
com caixa de 1.500 e entrada a 5. **Meta: caixa de 6.000 em
30 dias**; caixa negativo é falência e o prazo sem meta
encerra a partida. Cada dia dura cerca de um minuto e fecha
com relatório de receita, custos e caixa.

- **Construir** (cursor + fogo): caminho (10), árvore (20),
  café (150), tobogã (200), carrossel (300), rio (450,
  exige pesquisa 1) e montanha-russa (800, exige pesquisa
  2). Demolir custa 20.
- **Gestão**: pesquisa sobe de nível por 100 (máx. 3) e
  destrava rio e montanha; publicidade e segurança ciclam
  0–3 e custam por dia; preço de entrada ajustável de 1 a
  20.
- **Visitantes** (até 12) entram pela portaria pagando a
  entrada, preferem caminhos, procuram atrações, pagam o
  brinquedo (café 6, tobogã 8, carrossel 10, rio 14,
  montanha 20), ficam mais ou menos felizes conforme a
  atração e o preço, e saem pela portaria. Mais atrações,
  árvores e publicidade atraem mais gente; entrada cara
  afasta.
- **Fim do dia**: manutenção das atrações e custos dos
  níveis de pesquisa, publicidade e segurança. Com
  segurança insuficiente pode haver **vandalismo**: uma
  atração é destruída e o caixa paga 50.

Adaptações: grade e catálogo reduzidos, meta e prazo
fechados, rio e montanha destravados por pesquisa e
vandalismo resumido a um evento por dia.

## Controles

Quem começa escolhe o controle; não misture os dois no meio.

- **M**, espaço ou ENTER no título: teclado. **O/P/I/A**
  move o cursor, **M**/espaço constrói ou confirma,
  **Z/X** escolhe o item da lista.
- **Fogo do joystick 1** no título: joystick — direções
  movem o cursor (Q é o baixo do joystick 1 na matriz),
  fogo constrói. **Z/X** continua escolhendo o item.
- **H**: ajuda. **T** durante o jogo: volta ao título.

O HUD mostra dia, caixa, visitantes e felicidade, e o item
escolhido com custo, entrada e níveis P/S/A (na SG6, forma
curta em letras de bloco).

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS
(`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `fun-park.wav/.cas` | `fun-park-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `fun-park-mono.wav/.cas` | `fun-park-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `fun-park-sg6.wav/.cas` | `fun-park-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem
mistura texto+blocos): placar e mensagens em letras de bloco
3×3 e o parque em blocos 64×48. **O EMU1000 não renderiza
SG6** — essa versão é para hardware/emulador com suporte ao
modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê
Play; na alternativa, `LOAD`, Play e depois `RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois carregadores
com o z88dk local e confere o limite duro de 16 KB (BSS
abaixo de `$4000`) nos seis builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| fun-park.bin | 11634 | $2E72 |
| fun-park-basic.bin | 11387 | $3050 |
| fun-park-mono.bin | 11637 | $2E75 |
| fun-park-mono-basic.bin | 11390 | $3053 |
| fun-park-sg6.bin | 11642 | $2E7A |
| fun-park-sg6-basic.bin | 11395 | $3058 |

Modo de jogo com página reinicializada e placar espelhado,
IRQ própria sem encadear a da ROM (tick 368 Hz), desenho
incremental (só a casa do cursor, do visitante ou construída
é refeita; HUD e mensagem só quando mudam), matriz de
teclado direta via AY com o registrador 7 reescrito a cada
varredura. Sem soma de comparações booleanas em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
num emulador Z80 genérico (requer `z80` e Pillow): título,
ajuda, início pelo teclado, construir tobogã, cursor
O/P/I/A, escolher com Z/X, casa ocupada recusada, rio
recusado sem pesquisa, pesquisa nível 1, rio construído,
preço de entrada, espera por visitantes entrando e pagando,
fim do dia forçado com relatório, dia 2, vitória forçando o
caixa e, em máquina fresca, início pelo fogo do joystick com
I/Q (baixo), Y/1 movendo o cursor e fogo construindo.
Resultado: **36/36 nas três versões** (CG6, RG6 e SG6),
previews `preview*.png` conferidos visualmente. O smoke não
prova carga por fita, cores exatas nem ritmo no hardware —
isso fica para o teste no MAME4droid/hardware.
