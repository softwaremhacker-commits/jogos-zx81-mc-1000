# Alien Snipers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Thrush and
the Fowler"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Alien Snipers**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **p. 16** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `alien-snipers` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte livro + ano + página). A pasta
reservada `the-thrush-and-the-fowler/` foi renomeada para
`alien-snipers/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Seu cruzador interestelar, com um motor de hiperespaço
danificado, entrou numa **área proibida**. Os **snipers
alienígenas** atacam usando um interferidor que faz o radar
dar leituras falsas: o radar mostra uma **letra falsa** e um
**número-código**. Some o código à letra no alfabeto e tecle
a letra certa para disparar o laser — por exemplo, **M + 4 =
Q** e **C + 2 = E**. Seja rápido: eles não ficam parados.

- O nível **A** fixa o máximo a somar: **4** (fácil), **7**
  (normal) ou **10** (difícil) — a dificuldade de 1 a 10 do
  original.
- O sniper **se move** e **foge** se o tempo dele acabar
  (contador **U** no placar); erro ou fuga custa uma das
  **3 vidas**.
- Acerto vale **100 pontos** mais **10 por unidade do
  código** e repõe **3 de tempo**; a cada três snipers um é
  **dourado** e vale **+50** extras.
- **Cota: 6 ou 10 acertos** (tecla **B** no título; os 10 do
  original). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** a interferência encurta o tempo do
  sniper.
- **H** no título mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: faixa do alfabeto A–Z na tela (na SG6,
a letra do cursor em blocos), sniper que se move e foge,
erro/fuga custando vida, pontos por código, sniper dourado,
interferência na metade da cota e cota são acréscimos do
molde sobre a descrição pública (radar falso com letra e
código, soma no alfabeto, dificuldade 1 a 10 como máximo a
somar, 10 snipers por jogo, contra o relógio). A letra certa
nunca é **Q**, porque Q é inerte no teclado (é o "baixo" do
joystick 1).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** tecle a **letra certa** (a soma) para disparar
  o laser. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** move o cursor na faixa
  do alfabeto, **cima/baixo** salta 13 letras (fileira) e o
  botão de fogo dispara na letra do cursor.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/alien-snipers.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `alien-snipers.wav` / `alien-snipers.cas` | `alien-snipers-basic.wav` / `alien-snipers-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `alien-snipers-mono.wav` / `alien-snipers-mono.cas` | `alien-snipers-mono-basic.wav` / `alien-snipers-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `alien-snipers-sg6.wav` / `alien-snipers-sg6.cas` | `alien-snipers-sg6-basic.wav` / `alien-snipers-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `alien-snipers` (CG6 gaming) | `$3447` |
| `alien-snipers-basic` (CG6 BASIC) | `$3625` |
| `alien-snipers-mono` (RG6 gaming) | `$346F` |
| `alien-snipers-mono-basic` (RG6 BASIC) | `$364D` |
| `alien-snipers-sg6` (SG6 gaming) | `$34AE` |
| `alien-snipers-sg6-basic` (SG6 BASIC) | `$368C` |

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

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q
inerte no teclado, radar inicial C+4=G, letra errada custando
vida, piloto automático somando o código e teclando a letra
certa até cumprir a cota, metade da cota, sniper dourado,
bônus, sniper fugindo no difícil, derrota errando, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (cursor
na faixa do alfabeto, inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/alien-snipers.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
