# Battle at Traitor's Castle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Boasting
Traveler"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Battle at Traitor's Castle**, de **Daniel Isaaman e
  Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 12** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `battle-at-traitors-castle` estava livre no catálogo,
no `repo/` e em todas as pastas `sequencia-*/` (conferido
antes de fixar, com e sem hífen, variantes de grafia e a
fonte livro + ano + página). A pasta reservada
`the-boasting-traveler/` foi renomeada para
`battle-at-traitors-castle/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Você comanda a **catapulta** à esquerda e deve derrubar o
**castelo do traidor**, à direita. Ajuste o **ângulo** e a
**força** (1 a 9 cada um) e atire a pedra: o **alcance é
ângulo + força + vento** e precisa igualar a **distância**
mostrada na tela. A **janela do traidor** aparece no muro:
acertar com o ângulo da janela vale bônus.

- Castelo tomado vale **100 pontos**, mais **10 por tiro
  restante** e repõe **6 de tempo**; a cada três castelos,
  um é **dourado** e vale **+50** extras; a janela do
  traidor vale **+50**.
- Tiro **curto** ou **longo** é avisado na tela; ficar
  **sem tiros** (6 / 5 / 4 conforme o nível) ou o **tempo
  esgotado** (75 / 60 / 45 conforme o nível) custa uma das
  3 vidas.
- **Cota: 4 ou 6 castelos tomados** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** entra o **vento** (+1 ou -1 no
  alcance, mostrado na tela).
- **A** no título muda o nível (fácil / normal / difícil —
  tiros e tempo menores); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: catapulta com ângulo e força de 1 a
9, alcance como soma dos dois mais o vento, janela do
traidor como bônus de ângulo, tiros e tempo por nível,
castelo dourado, vento na metade da cota, cota e bônus são
acréscimos do molde sobre o título/descrição pública
(batalha contra o castelo do traidor).

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** ajustam o ângulo, **A/Z** ajustam a
  força e **M** atira. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** ajustam o ângulo,
  **cima/baixo** ajustam a força e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/battle-at-traitors-castle.c`) gera
três versões de vídeo, cada uma com a fita principal em
modo de jogo (TLOAD) e a fita reserva em BASIC (`LOAD` +
`RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `battle-at-traitors-castle.wav` / `battle-at-traitors-castle.cas` | `battle-at-traitors-castle-basic.wav` / `battle-at-traitors-castle-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `battle-at-traitors-castle-mono.wav` / `battle-at-traitors-castle-mono.cas` | `battle-at-traitors-castle-mono-basic.wav` / `battle-at-traitors-castle-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `battle-at-traitors-castle-sg6.wav` / `battle-at-traitors-castle-sg6.cas` | `battle-at-traitors-castle-sg6-basic.wav` / `battle-at-traitors-castle-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `battle-at-traitors-castle` (CG6 gaming) | `$321B` |
| `battle-at-traitors-castle-basic` (CG6 BASIC) | `$33F9` |
| `battle-at-traitors-castle-mono` (RG6 gaming) | `$323F` |
| `battle-at-traitors-castle-mono-basic` (RG6 BASIC) | `$341D` |
| `battle-at-traitors-castle-sg6` (SG6 gaming) | `$3319` |
| `battle-at-traitors-castle-sg6-basic` (SG6 BASIC) | `$34F7` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **95/95**
- RG6: **96/96** (checagem extra de preto sobre branco)
- SG6: **95/95**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, ajuste de ângulo e força, pedra voando,
tiro curto com marca e gasto de tiro, piloto automático
mirando e tomando os castelos até cumprir a cota, janela
do traidor, metade da cota com vento, bônus, derrota parado
no difícil, pausa com ESPAÇO/ENTER/R/T e partida completa
pelo joystick 1 (mira com direções, inclusive o "baixo" via
Q, e tiro no fogo).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/battle-at-traitors-castle.c`, `tests/smoke_z80.py`, os
6 previews e, para cada um dos 6 builds, executável,
`.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
