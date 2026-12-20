# THE VALLEY — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 28 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Confirmação da edição ZX81

*The Valley* nasceu como listagem na revista *Computing Today*
de abril de 1982 e foi comercializado pela Argus Press Software
(ASP) para vários micros. O manual da ASP (© 1983) lista o
**ZX81** entre as versões e dá os controles dele: os numerais
usados como teclado numérico. As regras abaixo seguem esse
manual e descrições públicas do jogo.

## O jogo

RPG gráfico em tempo real. Escolha uma de cinco classes —
**Mago, Pensador, Bárbaro, Guerreiro ou Clérigo** — cada uma
com tetos próprios de combate, psi e stamina (mago tem mais
psi, bárbaro mais combate etc.). O vale tem um caminho seguro
entre dois **castelos seguros** e símbolos de **floresta**,
**pântano** e **Torre Negra**. Floresta e pântano têm um lago
com ilha no meio: no pântano fica o **Templo de Y'Nagioth**,
na floresta o **covil de Vounim**; entra-se na ilha vindo da
terra (não da água, e atravessar o lago custa stamina) e
sai-se pisando na borda, depois de ficar cerca de 5 turnos no
cenário. A Torre Negra tem vários andares ligados por escadas
nos cantos e portal só no térreo.

Fora do caminho seguro há encontros com monstros (orc,
goblin, harpia, diabrete, lobo, centauro, minotauro, gigante,
kraken, dragão e espectros). Às vezes dá para **atacar ou
recuar**; no combate, em tempo real, golpeie **cabeça (H)**,
**corpo (B)** ou **membros (L)** — hesitar custa um golpe do
monstro. Dano acima de 10 também reduz seu combate. Magias
com **S** + número: **1 Sleepit** (qualquer um, custa 5 de
stamina, experiência pela metade), **2 Psi-Lance** (exige psi
≥ 49 e 1.000 de experiência, só contra monstros mágicos) e
**3 Crispit** (psi > 77 e 5.000 de experiência). Espectros
têm força física zero: só caem com magia, e gastam o próprio
psi atacando até se esgotarem.

A missão: achar o **Amuleto de Alarian** no templo, as **seis
pedras** na Torre Negra (do 3º andar em diante, na ordem e já
com o amuleto), subir o **rating** (0–28, pela experiência e
pelo tesouro; tecla **E** mostra rating e relíquias) até passar
de 25 para o **Elmo de Evanna** aparecer no covil, e voltar
com ele a um castelo. Com o amuleto cheio, uma morte
reencarna uma vez. Num castelo seguro você pode reentrar com
combate e psi restaurados ao nível base, ou deixar o vale e
encerrar a expedição com o rating alcançado. Lugares de poder
e tesouros estão espalhados pelos cenários.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida:

- **Teclado** (começa com `M` ou `ESPAÇO`): `1`–`5` ou `O`/`P`
  escolhem a classe no título; `O`/`P`/`I`/`Q` ou `5`/`8`/`7`/`6`
  movem; no combate `A` ataca, `R` recua, `H`/`B`/`L` golpeiam,
  `S` + `1`/`2`/`3` lança magia; `E` mostra o rating (e no
  castelo reentra restaurado), `L` no castelo deixa o vale,
  `ENTER` pausa, `T` abandona para o título, `H` no título abre
  a ajuda.
- **Joystick 1** (começa com o **fogo**; `Q` é o baixo do
  joystick 1 na matriz): direções movem; no combate, fogo
  ataca/golpeia o corpo, cima golpeia a cabeça, baixo os
  membros, esquerda+fogo recua, direita+fogo lança Sleepit;
  no castelo, fogo reentra e baixo+fogo deixa o vale.

A entrada é lida direto da matriz do teclado pelo AY-3-8910,
com o registrador 7 reescrito a cada varredura. No MAME, o
joystick só entra na matriz com a opção de mapeamento
JOYSTICK A ligada nas configurações da máquina.

## Versões e fitas

Três versões do mesmo fonte (`src/the-valley.c`), cada uma em
modo de jogo (principal, `TLOAD`) e BASIC (alternativa,
`LOAD` + `RUN`), com fitas WAV e CAS geradas com `-Cz--fast`:

| Versão | Modo de vídeo | Gaming (TLOAD) | BASIC (LOAD+RUN) |
| --- | --- | --- | --- |
| Colorida | CG6 128×192, 4 cores, porta `$80=$98` | `the-valley.wav/.cas` | `the-valley-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática, `$80=$9E` | `the-valley-mono.wav/.cas` | `the-valley-mono-basic.wav/.cas` |
| Blocos | SG6 64×48, `$80=$60` | `the-valley-sg6.wav/.cas` | `the-valley-sg6-basic.wav/.cas` |

Tamanhos dos binários e fim do BSS (limite duro de 16 KB,
BSS abaixo de `$4000` conferido no `build.sh`):

| Binário | Bytes | BSS_END |
| --- | ---: | --- |
| `the-valley.bin` | 15377 | `$3D11` |
| `the-valley-basic.bin` | 15130 | `$3EEF` |
| `the-valley-mono.bin` | 15409 | `$3D31` |
| `the-valley-mono-basic.bin` | 15162 | `$3F0F` |
| `the-valley-sg6.bin` | 15292 | `$3CBC` |
| `the-valley-sg6-basic.bin` | 15045 | `$3E9A` |

Na versão SG6 o A/S do MC6847 é global no MC-1000 de fábrica:
não há mistura de texto com blocos célula a célula, então o
placar SG6 usa letras de bloco 3×3 e as telas de texto usam
linhas de bloco. O EMU1000 não renderiza SG6; a versão de
blocos foi conferida pelo datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita (Gerenciador de Arquivos → Cassete), digite
`TLOAD`, aperte Play no Controle da Fita e espere (a tela fica
parada enquanto a máquina escuta). Alternativa BASIC: monte o
WAV `-basic`, digite `LOAD`, Play, depois `RUN`; rebobine
antes de repetir. As fitas usam `-Cz--fast`, pensado para
emulador; para hardware real, recompilar sem esse parâmetro.

## Adaptações e limites

- Cenários em grade 16×20 com movimento livre em pixels e
  desenho incremental, no padrão do conjunto; o original
  desenhava cenários de símbolos em tela de texto.
- Movimento só nos quatro rumos (o original usava numerais
  como teclado numérico, com diagonais).
- Encontros a cada 6 células fora do caminho seguro (no
  original, aleatórios a cada passo fora do caminho), para
  ritmo jogável e teste determinístico.
- Rating escalado: `experiência/400 + tesouro/50`, teto 28;
  o elmo continua exigindo rating > 25, e os requisitos de
  Psi-Lance/Crispit são os do manual.
- Salvar o personagem em fita no castelo não foi
  implementado: deixar o vale encerra a expedição mostrando o
  rating. A reencarnação com o amuleto cheio vale uma vez.
- Nomes de monstros e lugares seguem as descrições públicas;
  desenhos, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000: página de variáveis reinicializada,
  placar (experiência + tesouro) espelhado nas variáveis do
  modo, IRQ da ROM não encadeada, tick próprio de 368 Hz.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico,
simulando AY-3-8910 (com a direção do registrador 7 errada de
propósito) e a porta `$80`, digitando de verdade na matriz
simulada, com o mesmo roteiro nas três versões: título,
escolha de classe, ajuda, início pelo teclado, movimentos e
parede, caminho seguro sem encontro, tesouro, lugar de poder,
encontro e golpe, Sleepit, espectro imune a golpe e morto por
Psi-Lance, Crispit sem requisito, floresta com saída bloqueada
e liberada, pântano, templo e amuleto, Torre Negra com
escadas e pedra, castelo que restaura, rating, pausa, elmo e
vitória, reencarnação, morte, abandono e, em máquina fresca,
início, movimento e combate pelo joystick.

Resultado: **61/61 verificações nas três versões** (CG6, RG6 e
SG6). Os previews `preview.png`, `preview-title.png`,
`preview-mono.png`, `preview-title-mono.png`, `preview-sg6.png`
e `preview-title-sg6.png` foram gerados do framebuffer pelo
próprio smoke test e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a renderização
SG6 no MAME (o EMU1000 não renderiza SG6). Se algo parecer
errado na tela, uma foto ajuda a diagnosticar.
