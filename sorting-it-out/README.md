# Sorting It Out — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 545 da frente ZX 81 - MC 1000. Jogo de ordenar números
por inserção: a lista já está em ordem crescente, um número novo
aparece e você o insere no lugar certo antes que o tempo acabe.

## Origem e troca declarada

O cogitado da sequência era **Beavermen Apprentice Rat**, sem edição
ZX81/TS1000 confirmada nas buscas. Pela regra da frente, foi
convertido um type-in ZX81 confirmado ainda não convertido, com a
troca declarada aqui e no cabeçalho do fonte:

- **Sorting It Out**, de Anne Marshall, programa para ZX81 de 1K em
  *ZX Computing*, edição de agosto/setembro de 1982, p. 73, na seção
  de programas de 1K do ZX81. O corpo da edição foi conferido: o
  programa lê uma lista de números e os devolve em ordem crescente
  (ordenação por inserção). Não é Spectrum nem ZX80.
- Anti-duplicado rigoroso de título, slug e variantes com/sem hífen
  (`sorting-it-out` livre) e de fonte+edição+página no
  `CATALOGO-ZX81.md`, no `repo/` e em todas as `sequencia-*/`.
  Títulos próximos já convertidos são distintos em fonte e mecânica
  (Alphabetical Sorting ordena palavras por trocas vizinhas; Data
  Sort escolhe sempre o maior restante; Alphasort é de letras).
- Candidatos descartados por não serem ZX81 no corpo da edição
  (ZX80): Tourist Trap, Mars Landing, Hit the Deck, Peg Solitaire,
  Klingon Capture, Horsing About, Streets of London, Final Frontier
  e Wheeler Dealer. Descartados por já convertidos em variantes:
  Horse Race, Micro-Mouse e Weather Report. Permutating colide com
  Combinations and Permutations, já convertido.
- A pasta reservada `cogitado-beavermen-apprentice-rat/` foi
  renomeada para `sorting-it-out/` só depois de confirmar o destino
  livre, sem colisão com as pastas paralelas da sequência.
- Sem ROM, código, arte ou listagem copiados; a mecânica foi
  recriada a partir do corpo da edição, com as adaptações abaixo.

## Como jogar

- A lista começa com 3 cartões já ordenados (barras com o número
  embaixo; a altura acompanha o valor).
- Um número novo aparece em cima, com o tempo restante (T).
- **O/P** (ou A/Z) move o cursor de inserção entre os cartões;
  **M** insere. No joystick 1: esquerda/direita (ou cima/baixo)
  move e o fogo insere. Quem começa escolhe o controle, sem
  misturar; **Q é inerte no teclado** (é o "baixo" do joystick 1).
- Inserção certa: o cartão entra na lista e vale 10 pontos mais
  bônus pelo tempo restante. Lista com **8 cartões** fecha uma
  lista (+100) e outra começa.
- Posição errada ou tempo esgotado: perde uma vida e o número é
  descartado (a lista fica como está). São 3 vidas.
- **A** no título: nível fácil/normal/difícil — faixa dos números
  1–30, 1–60 ou 1–99 e tempo por número maior no fácil.
- **B** no título: cota de **2 ou 3 listas**. Na metade da cota
  ganha uma vida extra; cumprir a cota rende bônus de 300 mais
  100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa: ENTER volta, R recomeça, T título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

O original é um utilitário de 1K que ordena a lista digitada. Nesta
conversão ele vira jogo em tempo real: a ordenação por inserção é
feita pelo jogador, cartão a cartão, com lista de 8, cota de 2/3
listas, faixa e tempo por nível, vidas, pontos e bônus. Desenho,
fonte 3x5 e sons são próprios do conjunto MC-1000.

## Versões e fitas

Mesmo fonte C (`src/sorting-it-out.c`), três versões, cada uma com
build gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin` e `.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sorting-it-out` | `sorting-it-out-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `sorting-it-out-mono` | `sorting-it-out-mono-basic` |
| SG6 em blocos (`-DSG6`) | `sorting-it-out-sg6` | `sorting-it-out-sg6-basic` |

## Técnica

- z88dk `+mc1000`, `-Cz--audio -Cz--fast`, máquina de 16 KB.
- Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
  via AY-3-8910 com registrador 7 reescrito a cada varredura.
- Desenho incremental: a arena só é redesenhada quando muda
  (cursor, lista, número novo); placar e linhas de informação só
  quando o conteúdo muda. Na SG6 o placar também é em blocos.
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:
  CG6 gaming `$2987`, CG6 BASIC `$2B65`, RG6 gaming `$2983`,
  RG6 BASIC `$2B61`, SG6 gaming `$2A5E`, SG6 BASIC `$2C3C`.

## Previews e smoke

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que calcula a
posição certa de inserção a partir da lista e do número novo,
joga pelo teclado até cumprir a cota, joga pelo joystick, testa
erro com perda de vida, pausa ENTER/R/T, Q inerte, vida extra na
metade e bônus:

- CG6: **89/89**
- RG6: **90/90** (checagem extra preto sobre branco)
- SG6: **89/89**

## Ressalvas

- SG6 é tela cheia em blocos; os números sob as barras são em
  blocos 3x3, legíveis mas grosseiros, como no restante do conjunto.
- As fitas usam `-Cz--fast`; em hardware real, se a carga falhar,
  usar a reserva BASIC ou regravar em velocidade normal.
- Pasta final com 40 itens, sem `__pycache__`.
