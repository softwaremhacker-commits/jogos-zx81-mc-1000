# Cothello — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The
Walnut Tree"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título —
só a fábula —, por isso ele foi substituído, conforme
a regra da frente, por um type-in ZX81 confirmado
ainda não convertido.

- **Cothello**, de **M. Clarkson**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **novembro de 1984**, **p. 10** (seção ZX-81 do
  sumário, conferido no corpo da edição: "written for
  the 16K ZX-81"). A descrição pública da revista diz
  que é uma versão rápida do conhecido jogo de
  tabuleiro: joga-se uma peça informando coluna e
  fileira, as peças do adversário cercadas entre a
  peça jogada e outra sua viram suas, jogadas ilegais
  são ignoradas e vence quem tiver mais peças no fim.
  Um candidato anterior, Armada/Armida (*Sinclair
  Programs*, agosto de 1984, p. 9), foi descartado por
  já estar convertido.

O slug `cothello` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, e a fonte revista + edição
+ página). A pasta reservada `the-walnut-tree/` foi
renomeada para `cothello/` só depois de confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir da descrição pública
da revista, com as adaptações declaradas abaixo.

## Como jogar

Tabuleiro **8×8** contra o computador. Você joga com
as peças **amarelas** (pretas sólidas na RG6) e começa.
Leve o cursor a uma casa com **dica** (pontinho) e
jogue: as peças do computador cercadas em linha entre
a sua peça e outra sua **viram suas**. Sem jogada
legal, passa a vez; no fim, quem tiver **mais peças**
vence a partida.

- Cada peça virada vale **+10 pontos**; jogar num
  **canto** vale **+50**; vencer a partida vale
  **+300 pontos**. Jogada ilegal é ignorada, como no
  original.
- **Relógio por jogada** conforme o nível: **30/20/12
  segundos** (fácil / normal / difícil, tecla **A** no
  título); estourar custa uma das **3 vidas** e a vez.
  Perder a partida também custa vida; empate repete a
  partida sem custo.
- O nível também muda o computador: no fácil ele joga
  ao acaso, no normal procura virar mais peças e os
  cantos, no difícil pesa bordas e evita entregar
  canto. Na **metade da cota** ele fica um grau mais
  esperto ("METADE CPU ESPERTA").
- **Cota: 2 ou 3 vitórias** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante. **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.

Adaptações declaradas: o cursor com dicas no lugar de
digitar coluna e fileira, os pontos por peça virada e
canto, o relógio por jogada com 3 vidas, a
inteligência do computador por nível, o reforço na
metade da cota e a cota são acréscimos do molde sobre
a descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move o cursor na horizontal,
  **A/Z** na vertical e **M** joga a peça. A tecla
  **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** as **quatro direções** movem o
  cursor e o botão de fogo joga a peça.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/cothello.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` +
`RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `cothello.wav` / `cothello.cas` | `cothello-basic.wav` / `cothello-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `cothello-mono.wav` / `cothello-mono.cas` | `cothello-mono-basic.wav` / `cothello-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `cothello-sg6.wav` / `cothello-sg6.cas` | `cothello-sg6-basic.wav` / `cothello-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o
`.map` na pasta. Compilação com o z88dk `+mc1000`
local do projeto Freeway, `-Cz--audio -Cz--fast`, pelo
`./build.sh`, que confere **BSS_END < $4000** nos seis
builds:

| Build | BSS_END |
| --- | --- |
| `cothello` (CG6 gaming) | `$34F4` |
| `cothello-basic` (CG6 BASIC) | `$36D2` |
| `cothello-mono` (RG6 gaming) | `$353D` |
| `cothello-mono-basic` (RG6 BASIC) | `$371B` |
| `cothello-sg6` (SG6 gaming) | `$357C` |
| `cothello-sg6-basic` (SG6 BASIC) | `$375A` |

Modo de jogo do MC-1000, IRQ própria, matriz de
teclado direta via AY-3-8910 com o registrador 7
reescrito a cada varredura e desenho incremental
(sem redesenhar a tela inteira a cada quadro). Na CG6
o fundo é azul, o tabuleiro verde, as suas peças
amarelas e as do computador vermelhas. Na SG6, como
cada bloco 2×3 tem uma cor só, o tabuleiro vira
blocos coloridos e o placar é desenhado em blocos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas
três versões, tudo verde:

- CG6: **92/92**
- RG6: **93/93** (checagem extra de preto sobre branco)
- SG6: **92/92**

O smoke cobre título, A nível, B cota (2 e 3), H ajuda,
Q inerte no teclado, mover o cursor com O/P/A/Z, jogar
com M virando peça, resposta do computador, jogada
ilegal ignorada, tempo por nível, piloto automático
que joga Othello de verdade (escolhe a melhor jogada
legal pesando cantos, bordas e a resposta do
computador, leva o cursor e joga) até cumprir a cota,
metade da cota, bônus, relógio estourando até perder
as vidas no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo"
via Q descendo o cursor).

O smoke **não** prova carregamento de fita, cores
exatas, ritmo nem leitura real no MAME4droid ou em
hardware. Ressalvas do modo SG6: no MC-1000 o SG6 é
global (tela inteira em blocos, sem mistura célula a
célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast`
(carregamento rápido em emulador); para hardware real
pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/cothello.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.
