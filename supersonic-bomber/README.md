# Supersonic Bomber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Lark and Her
Young"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Supersonic Bomber**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 22** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `supersonic-bomber` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, variantes de grafia e a fonte
livro + ano + página). A pasta reservada
`the-lark-and-her-young/` foi renomeada para
`supersonic-bomber/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Cinco **gráficos numerados de 1 a 5** mostram a população de
robôs de cada alvo. O **bombardeiro** só pode atacar um alvo
por passagem: leve-o sobre o gráfico **maior** e solte a
bomba — em empate, vale o de **menor número**. Acertar vale
**100 pontos** e repõe **5 de tempo**; gráfico a um do maior
vale **25**, mas troca a passagem. Erro maior custa **5 de
tempo** e a mensagem diz se o número certo é **maior** ou
**menor**. A cada cinco passagens, uma é **dourada** e vale
**+50** extras.

- O **tempo** (90 / 75 / 60 conforme o nível) esgotado custa
  uma das 3 vidas.
- **Cota: 8 ou 12 alvos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o relógio anda mais depressa.
- **A** no título muda o nível (fácil / normal / difícil —
  menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a escolha do alvo por número vira o
bombardeiro andando sobre os gráficos; o "quase" de 25, o
dourado, a cota, as vidas, o tempo e a dica de número maior
ou menor são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado
e joystick durante a partida.

- **Teclado:** **O/P** alvo anterior/seguinte, **A/Z** também
  anda entre os alvos, **M** solta a bomba. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções andam entre os alvos e o botão de
  fogo solta a bomba.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/supersonic-bomber.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `supersonic-bomber.wav` / `supersonic-bomber.cas` | `supersonic-bomber-basic.wav` / `supersonic-bomber-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `supersonic-bomber-mono.wav` / `supersonic-bomber-mono.cas` | `supersonic-bomber-mono-basic.wav` / `supersonic-bomber-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `supersonic-bomber-sg6.wav` / `supersonic-bomber-sg6.cas` | `supersonic-bomber-sg6-basic.wav` / `supersonic-bomber-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `supersonic-bomber` (CG6 gaming) | `$2E0B` |
| `supersonic-bomber-basic` (CG6 BASIC) | `$2FE9` |
| `supersonic-bomber-mono` (RG6 gaming) | `$2E2B` |
| `supersonic-bomber-mono-basic` (RG6 BASIC) | `$3009` |
| `supersonic-bomber-sg6` (SG6 gaming) | `$2F0E` |
| `supersonic-bomber-sg6-basic` (SG6 BASIC) | `$30EC` |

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

- CG6: **85/85**
- RG6: **86/86** (checagem extra de preto sobre branco)
- SG6: **85/85**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z entre os alvos,
bomba contada, piloto automático levando o bombardeiro ao
maior gráfico até cumprir a cota, metade da cota, bônus,
derrota parado no difícil (tempo esgotado), pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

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
`src/supersonic-bomber.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
