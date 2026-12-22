# Higher-Lower — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 335 da frente ZX 81 - MC 1000. Cinco cartas na
mesa, a primeira virada: a próxima é maior ou menor? Acerte
as quatro, receba o prêmio — ou dobre as odds no cara ou
coroa e arrisque tudo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hare and the
Frogs”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Higher-Lower**, type-in **ZX81 16K** de **Neil Streeter**;
- revista ***Sinclair Programs***, edição de
  **janeiro/fevereiro de 1983**, página **41**;
- o corpo da edição confere a mecânica: jogo de adivinhar se
  a próxima carta de uma série de cinco é maior ou menor que
  a anterior, acertando as quatro para vencer a mão; o ás
  vale alto ou baixo, empate de valor decide no naipe, as
  odds sobem quando um valor se repete e a rotina
  Gamble/Collect permite dobrar as odds ou receber, com
  saldo inicial de 100 e aposta de 5 por mão.

Anti-duplicado: slug `higher-lower`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Sticks and Stones, Defenders e Fire Escape (já
convertidos; Fire Escape é o “Fire Brigade” do sumário),
Cover the Box (é o Shut the Box já convertido), Ol'
Faithful, Stopwatch e Mini Bank Raid (o corpo da edição
prova que são de ZX80 — o último usa `RND(n)`). A pasta
reservada `cogitado-hare-frogs/` foi renomeada para
`higher-lower/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** alterna o palpite (**MENOR**/**MAIOR**) e **A/Z**
  fixa menor/maior; **M** (ou fogo) confirma e vira a carta.
  No joystick 1, as direções e o fogo fazem o mesmo. A linha
  de informação mostra saldo e odds (`SALDO 120 O2`) e as
  cartas viradas com naipe (`8C 8P KP ? ?` — E espadas,
  C copas, O ouros, P paus).
- **Ás vale tudo:** se a carta atual ou a próxima é ás, o
  palpite acerta para qualquer lado. **Empate de valor**
  decide no naipe: paus é o maior, depois ouros, copas e
  espadas.
- As **odds** começam em 1 e sobem 1 para cada carta
  anterior de mesmo valor que a recém-virada. Errar um
  palpite perde a mão e debita **aposta × odds** do saldo.
- Acertando as **4 cartas**, abre a fase final: **RECEBE**
  soma aposta × odds ao saldo, ou **DOBRA** joga cara ou
  coroa para dobrar as odds (até 16) — perder a dobra
  debita aposta × odds e encerra a mão.
- **Banca:** saldo inicial **100**, aposta **5** por mão.
  A meta e o limite de mãos vêm do nível: fácil meta **130**
  em **30** mãos, normal **150** em **25**, difícil **175**
  em **20**. Atingir a meta fecha a banca (+500 mais 5 por
  mão restante); saldo zerado ou mãos esgotadas custam uma
  vida.
- **Cota:** 2 bancas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bancas/cota e vidas; as fichas
  verdes sob as cartas acompanham o saldo.

## Adaptações declaradas

- Meta da banca, limite de mãos por nível, cota de 2/3
  bancas, vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta; do original vêm as 5
  cartas, o palpite maior/menor, o ás coringa, o desempate
  por naipe, as odds que sobem com valor repetido, o
  Gamble/Collect, o saldo 100 e a aposta 5.
- A ordem de força dos naipes (paus > ouros > copas >
  espadas) segue os valores de naipe do type-in, declarada
  na ajuda; as odds foram limitadas a 16.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/higher-lower.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `higher-lower.wav` / `higher-lower.cas` | `higher-lower-basic.wav` / `higher-lower-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `higher-lower-mono.wav` / `higher-lower-mono.cas` | `higher-lower-mono-basic.wav` / `higher-lower-mono-basic.cas` |
| SG6 em blocos | `higher-lower-sg6.wav` / `higher-lower-sg6.cas` | `higher-lower-sg6-basic.wav` / `higher-lower-sg6-basic.cas` |

Na CG6, mesa azul, versos vermelhos, frentes amarelas com
naipe verde ou vermelho, fichas verdes e textos amarelos e
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `higher-lower` | `$377C` |
| `higher-lower-basic` | `$395A` |
| `higher-lower-mono` | `$3734` |
| `higher-lower-mono-basic` | `$3912` |
| `higher-lower-sg6` | `$382E` |
| `higher-lower-sg6-basic` | `$3A0C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  valores e naipes das cartas, acerta os palpites, recebe o
  prêmio, tenta a dobra, fecha a cota de 2 bancas pelo
  teclado e uma banca pelo joystick 1, além de palpite
  errado com débito, pausa, cota 3 e derrota por falência:
  - CG6: **110/110**;
  - RG6: **114/114** (checagem extra preto sobre branco);
  - SG6: **110/110**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
