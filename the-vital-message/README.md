# The Vital Message — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Oxen and
the Wheels"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **The Vital Message**, de **Daniel Isaaman e Jenny
  Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 6** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `the-vital-message` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, variantes de grafia e a fonte
livro + ano + página). A pasta reservada
`the-oxen-and-the-wheels/` foi renomeada para
`the-vital-message/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você é o **operador de comunicações a laser**: intercepta a
**mensagem vital** dos robôs e a repete ao **QG**. O código
de letras aparece por **pouco tempo** (o sinal atravessa a
tela); memorize e repita letra a letra. O código começa com
**4 / 5 / 6 letras** conforme o nível e **cresce 1 por
mensagem**, até **10** (a faixa de dificuldade 4 a 10 do
original).

- Letra certa vale **10 pontos**; mensagem completa vale
  **100** e repõe **6 de tempo**; a cada três mensagens, uma
  é **urgente** e vale **+50** extras.
- Letra errada custa **3 de tempo**; **3 erros** numa
  mensagem ou o **tempo esgotado** (75 / 60 / 45 conforme o
  nível) custa uma das 3 vidas.
- **Cota: 4 ou 6 mensagens repetidas** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** entra **interferência**: o código
  fica visível por menos tempo.
- **A** no título muda o nível (fácil / normal / difícil —
  código inicial maior, flash e tempo menores); **H** mostra
  a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: crescimento do código de 4/5/6 até
10, pontos por letra e por mensagem, custo de tempo do erro,
3 erros por mensagem, mensagem urgente, interferência na
metade da cota, cota e bônus e alfabeto sem a letra Q são
acréscimos do molde sobre a descrição pública (operador que
intercepta a mensagem, vê um grupo de letras por pouco tempo
com dificuldade de 4 a 10 e o repete ao QG).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** aperte as **letras** do código, na ordem. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1 — por isso o código nunca usa a letra Q.
- **Joystick 1:** **cima/baixo** giram a letra escolhida
  (esquerda/direita giram de 5 em 5) e o botão de fogo
  confirma a letra.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/the-vital-message.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `the-vital-message.wav` / `the-vital-message.cas` | `the-vital-message-basic.wav` / `the-vital-message-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `the-vital-message-mono.wav` / `the-vital-message-mono.cas` | `the-vital-message-mono-basic.wav` / `the-vital-message-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `the-vital-message-sg6.wav` / `the-vital-message-sg6.cas` | `the-vital-message-sg6-basic.wav` / `the-vital-message-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `the-vital-message` (CG6 gaming) | `$31C5` |
| `the-vital-message-basic` (CG6 BASIC) | `$33A3` |
| `the-vital-message-mono` (RG6 gaming) | `$31E9` |
| `the-vital-message-mono-basic` (RG6 BASIC) | `$33C7` |
| `the-vital-message-sg6` (SG6 gaming) | `$32C3` |
| `the-vital-message-sg6-basic` (SG6 BASIC) | `$34A1` |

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

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, flash do código com o sinal, letra errada
com marca e custo, letra certa, piloto automático repetindo
os códigos até cumprir a cota, crescimento do código, metade
da cota com interferência, bônus, derrota parado no difícil,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(girando a letra com cima/baixo, inclusive o "baixo" via Q, e
confirmando no fogo).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/the-vital-message.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
