# Potaball — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 359 da frente ZX 81 - MC 1000. Encaçape a bola
alvo numa das seis caçapas da mesa, sem derrubar a branca.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hunter and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Potaball**, type-in **ZX81 16K** da ***Sinclair
  Programs***, **fevereiro de 1985**, **p. 8** (lista ZX80/81
  do The Type Fantastic; a Sinclair Library registra o título
  como ZX81 16K, gênero arcade);
- a descrição detalhada do original não foi localizada no OCR
  da edição, por isso a mecânica foi recriada a partir do
  título (*pot a ball* = encaçapar a bola), com as adaptações
  declaradas abaixo.

Anti-duplicado: slug `potaball`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `cogitado-hunter-dog/` foi
renomeada para `potaball/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada.

## Como jogar

- **O/P** gira a mira em 8 direções (os pontos amarelos
  mostram a linha da tacada); **A/Z** ajusta a força de 1 a
  5; **M** dá a tacada. No joystick 1: esquerda/direita gira
  a mira, cima/baixo ajusta a força e o fogo dá a tacada.
  Quem começa (teclado ou joystick) joga até o fim, sem
  misturar; **Q** é inerte no teclado (é o “baixo” do
  joystick 1).
- A branca anda força × 3 casas; ao bater na bola alvo,
  transfere o resto do impulso para ela. Bola alvo na caçapa
  vale **100 + 25 por nível + segundos restantes**.
- Errar a tacada, encaçapar a branca ou estourar o tempo
  custa uma vida. São **3 vidas**.
- No título: **A** nível (fácil/normal/difícil — bloqueios na
  mesa e tempo por tacada de 20/16/13 s), **B** cota (**6 ou
  10** bolas encaçapadas), **H** ajuda, **ENTER** joga.
- Na metade da cota ganha **vida extra**; fechar a cota dá
  bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T título).

## Adaptações declaradas

Mesa de 20×10 casas com 6 caçapas, uma bola alvo por tacada
em posições alternadas já alinhadas a uma caçapa, mira em 8
direções com pontos-guia, força 1–5, bloqueios conforme o
nível (0/2/4, nunca sobre a linha da tacada), tempo por
tacada, pontos, vidas e cota 6/10 são adaptações desta
conversão ao padrão da frente, recriadas do título do
original.

## Versões e fitas

Mesmo fonte C (`src/potaball.c`), três variantes, cada uma
com fita principal gaming/TLOAD e reserva BASIC (LOAD+RUN) —
6 builds, 12 fitas WAV/CAS:

| Variante | Gaming | BASIC |
|---|---|---|
| CG6 colorida | `potaball.wav` / `.cas` | `potaball-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `potaball-mono.wav` / `.cas` | `potaball-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `potaball-sg6.wav` / `.cas` | `potaball-sg6-basic.wav` / `.cas` |

`./build.sh` recompila tudo com o z88dk local do Freeway
(`+mc1000`, `-Cz--audio -Cz--fast`) e confere BSS < $4000.

## Técnica

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito, desenho incremental
(só as casas que mudam). Textos em pt-BR sem acentos.

| Build | BSS_END |
|---|---|
| potaball | $3428 |
| potaball-basic | $3606 |
| potaball-mono | $347E |
| potaball-mono-basic | $365C |
| potaball-sg6 | $34E6 |
| potaball-sg6-basic | $36C4 |

## Previews e testes

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png` e os de título
`preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`.

Smoke sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 **96/96**, RG6 **97/97** (com a checagem extra
preto sobre branco) e SG6 **96/96**. O piloto gira a mira,
ajusta a força, encaçapa até fechar a cota de 6 pelo teclado
(com vida extra na metade), estoura o tempo, pausa/R/T,
confere cota 10 e o difícil, e pelo joystick 1 encaçapa e
depois erra até perder as vidas.

## Ressalvas

- Na SG6 a tela é toda em blocos (não mistura texto e blocos
  célula a célula): o placar e os textos são desenhados em
  blocos, e a mesa aparece como feltro verde com branca
  amarela e alvo vermelho.
- Sem teste em hardware real nem no MAME4droid nesta
  conversão; a validação foi o smoke em emulador Z80.
