# Gibson's Revenge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Frogs Who
Desired a King"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula e materiais literários —, por isso ele foi substituído,
conforme a regra da frente, por um type-in ZX81 confirmado
ainda não convertido. (Candidatos descartados por já estarem
convertidos: Jailbreak, de P Carolan, Sinclair Programs,
fevereiro de 1984, p. 61, e Weather Predictor, de Wayne
Phipps, Sinclair Programs, outubro de 1984; os demais títulos
livres das edições conferidas eram de Spectrum.)

- **Gibson's Revenge**, de **J Burnett**, de Camelford,
  Cornwall;
- type-in **ZX81 16K** da seção ZX-81 de *Sinclair Programs*,
  **março de 1984, p. 53** (descrição pública da revista: você
  está no Lancaster e tem de explodir as barragens soltando a
  bomba com a tecla "6"; cada bomba quica três vezes antes de
  explodir, então solte em boa hora para ela acertar a
  barragem).

O slug `gibsons-revenge` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen, variantes de grafia e a fonte revista +
edição + página). A pasta reservada
`the-frogs-who-desired-a-king/` foi renomeada para
`gibsons-revenge/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O **Lancaster** voa pelo céu à esquerda e a **barragem** fica
à direita, sobre a água. Posicione o avião e solte a **bomba**:
ela cai avançando para a direita e **quica até 3 vezes** na
água antes de se perder; se acertar a barragem, ela cai e vale
**100 pontos**. A cada quatro barragens, uma é **de ouro** e
vale **+50** extras.

- As **bombas são limitadas** por barragem (4 / 3 / 2 conforme
  o nível); acabar com elas sem derrubar a barragem custa uma
  das 3 vidas.
- O **combustível** (90 / 75 / 60 conforme o nível) esgotado
  também custa uma vida; ele reabastece a cada barragem nova.
- **Cota: 4 ou 6 barragens** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de combustível restante.
- Na **metade da cota** a barragem fica mais alta e a bomba,
  mais rápida.
- **A** no título muda o nível (fácil / normal / difícil —
  bomba mais rápida, menos bombas e menos combustível); **H**
  mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: no original a bomba é solta com a tecla
"6" e o avião segue o seu curso; aqui o Lancaster voa livre
pelo céu e a bomba sai com o botão, caindo e quicando como na
descrição; bombas limitadas por barragem, combustível, barragem
de ouro, cota e barragem mais alta na metade são acréscimos do
molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** solta a bomba. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem e o botão de fogo solta a
  bomba.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/gibsons-revenge.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `gibsons-revenge.wav` / `gibsons-revenge.cas` | `gibsons-revenge-basic.wav` / `gibsons-revenge-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `gibsons-revenge-mono.wav` / `gibsons-revenge-mono.cas` | `gibsons-revenge-mono-basic.wav` / `gibsons-revenge-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `gibsons-revenge-sg6.wav` / `gibsons-revenge-sg6.cas` | `gibsons-revenge-sg6-basic.wav` / `gibsons-revenge-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `gibsons-revenge` (CG6 gaming) | `$2D7E` |
| `gibsons-revenge-basic` (CG6 BASIC) | `$2F5C` |
| `gibsons-revenge-mono` (RG6 gaming) | `$2DA3` |
| `gibsons-revenge-mono-basic` (RG6 BASIC) | `$2F81` |
| `gibsons-revenge-sg6` (SG6 gaming) | `$2E81` |
| `gibsons-revenge-sg6-basic` (SG6 BASIC) | `$305F` |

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

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, bomba solta contada,
piloto automático voando ao ponto de soltura e derrubando
barragens até cumprir a cota, metade da cota, bônus, derrota
parado no difícil (combustível esgotado), pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive
o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/gibsons-revenge.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
