# Shootout — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Wasp and
the Snake"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Shootout**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 8** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

Candidato cogitado antes e descartado por colisão: **Battle
at Traitor's Castle** (mesmo livro, p. 12) já tinha pasta de
outro conversor na sequência 241 quando conferido, e foi
abandonado conforme a regra anti-colisão.

O slug `shootout` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, variantes de grafia como `shoot-out` e a fonte
livro + ano + página; *Alien Shootout*, já convertido, é
outro jogo, de outra fonte). A pasta reservada
`the-wasp-and-the-snake/` foi renomeada para `shootout/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Duelo de cowboys na rua do velho oeste: de costas um para o
outro, vocês dão os **dez passos** (marcados no chão),
esperam... e ao **sinal de sacar**, quem atira primeiro
vence. Atirar **antes do sinal** ou **tarde demais** custa
uma das 3 vidas.

- No sinal aparece o **ponto fraco** do rival: **1** chapéu,
  **2** peito, **3** cintura, **4** bota. Ajuste a mira e
  atire dentro da janela de reação.
- Acerto vale **100 pontos** mais **bônus de rapidez** (2 por
  quadro que sobrar da janela) e repõe **3 de tempo**; a cada
  cinco duelos o rival é **dourado** e vale **+50** extras.
- Tiro com a **mira errada** custa 3 de tempo; o **segundo
  erro** no mesmo duelo faz o rival atirar primeiro.
- **Cota: 6 ou 10 duelos vencidos** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e
  2 por unidade de tempo restante.
- Na **metade da cota** a janela de reação encolhe.
- **A** no título muda o nível (fácil / normal / difícil —
  janela de reação e tempo menores); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: rua com os dois pistoleiros e passos
marcados no chão, ponto fraco revelado no sinal com mira
ajustável, mudança de posição, custo do tiro com mira
errada, pontos e bônus de rapidez, rival dourado, janela
menor na metade da cota e cota são acréscimos do molde sobre
a descrição pública (duelo de costas, dez passos, espera,
sinal de sacar e atirar cedo ou tarde demais perdendo).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** muda de posição, **A/Z** ajusta a mira,
  **M** atira. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** muda de posição,
  **cima/baixo** ajusta a mira e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/shootout.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `shootout.wav` / `shootout.cas` | `shootout-basic.wav` / `shootout-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `shootout-mono.wav` / `shootout-mono.cas` | `shootout-mono-basic.wav` / `shootout-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `shootout-sg6.wav` / `shootout-sg6.cas` | `shootout-sg6-basic.wav` / `shootout-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `shootout` (CG6 gaming) | `$349B` |
| `shootout-basic` (CG6 BASIC) | `$3679` |
| `shootout-mono` (RG6 gaming) | `$34BE` |
| `shootout-mono-basic` (RG6 BASIC) | `$369C` |
| `shootout-sg6` (SG6 gaming) | `$34F6` |
| `shootout-sg6-basic` (SG6 BASIC) | `$36D4` |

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

- CG6: **93/93**
- RG6: **94/94** (checagem extra de preto sobre branco)
- SG6: **93/93**

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q
inerte no teclado, posição e mira, os dez passos, o sinal de
sacar, tiro com mira errada, piloto automático esperando o
sinal, ajustando a mira e vencendo até cumprir a cota,
metade da cota, rival dourado, bônus, tiro cedo demais e
derrota parado no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/shootout.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
