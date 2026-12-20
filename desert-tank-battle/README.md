# Desert Tank Battle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Gnat and
the Lion"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Desert Tank Battle**, de **Daniel Isaaman e Jenny
  Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 10** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

Candidato cogitado antes e descartado na conferência:
Supersonic Bomber (mesmo livro, p. 22) já tinha pasta de
outro conversor na sequência 239 quando foi conferido, e foi
abandonado sem escrita. O slug `desert-tank-battle` estava
livre no catálogo, no `repo/` e em todas as pastas
`sequencia-*/` (conferido antes de fixar, com e sem hífen,
variantes de grafia e a fonte livro + ano + página). A pasta
reservada `the-gnat-and-the-lion/` foi renomeada para
`desert-tank-battle/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O **tanque** à esquerda tem **5 mísseis** por **castelo robô
escondido** nas ruínas do deserto. Ajuste a **direção**
(-90 a +90) e a **elevação** (0 a 90), em passos de 10 graus,
e dispare: o míssil voa em arco até o ponto de impacto
marcado pela mira. Destruir o castelo vale **100 pontos** e
repõe **6 de tempo**; a cada três castelos, um é **dourado**
e vale **+50** extras.

- Erro deixa **cratera**, avisa **CURTO** ou **LONGO** e custa
  **3 de tempo**. Ficar **sem mísseis** ou **sem tempo**
  (75 / 60 / 45 conforme o nível) custa uma das 3 vidas.
- **Cota: 4 ou 6 castelos destruídos** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** entra **vento** que desvia o impacto
  de uma coluna (mostrado como V na linha de mira).
- **A** no título muda o nível (fácil / normal / difícil —
  menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: direção e elevação em passos de 10
graus com mira no ponto de impacto, míssil em arco, dicas
curto/longo, cratera, custo de tempo do erro, castelo
dourado, vento na metade da cota, cota e bônus são acréscimos
do molde sobre a descrição pública (5 mísseis, direção de
-90 a +90 e elevação de 0 a 90 para destruir o reduto robô
escondido).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** direção esquerda/direita, **A/Z**
  elevação sobe/desce, **M** dispara. A tecla **Q** é inerte
  no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita ajustam a direção,
  cima/baixo a elevação e o botão de fogo dispara.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/desert-tank-battle.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `desert-tank-battle.wav` / `desert-tank-battle.cas` | `desert-tank-battle-basic.wav` / `desert-tank-battle-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `desert-tank-battle-mono.wav` / `desert-tank-battle-mono.cas` | `desert-tank-battle-mono-basic.wav` / `desert-tank-battle-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `desert-tank-battle-sg6.wav` / `desert-tank-battle-sg6.cas` | `desert-tank-battle-sg6-basic.wav` / `desert-tank-battle-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `desert-tank-battle` (CG6 gaming) | `$310A` |
| `desert-tank-battle-basic` (CG6 BASIC) | `$32E8` |
| `desert-tank-battle-mono` (RG6 gaming) | `$312F` |
| `desert-tank-battle-mono-basic` (RG6 BASIC) | `$330D` |
| `desert-tank-battle-sg6` (SG6 gaming) | `$320D` |
| `desert-tank-battle-sg6-basic` (SG6 BASIC) | `$33EB` |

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

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, direção por O/P, elevação por A/Z, impacto
previsto, erro curto com cratera e míssil gasto, piloto
automático ajustando direção/e elevação até cumprir a cota,
metade da cota com vento, bônus, derrota parado no difícil,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/desert-tank-battle.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
