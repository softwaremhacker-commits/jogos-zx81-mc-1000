# Tricky Calculations — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 548 da frente ZX 81 - MC 1000. Contas com pegadinha de
precedência: a multiplicação vem antes da soma e da subtração, e
um dos cartões errados é justamente o resultado de quem soma
primeiro.

## Origem e troca declarada

O cogitado da sequência era **Forestgrovemen Apprentice Rat**, sem
edição ZX81/TS1000 confirmada nas buscas. Pela regra da frente, foi
convertido um type-in ZX81 confirmado ainda não convertido, com a
troca declarada aqui e no cabeçalho do fonte:

- **Tricky Calculations**, de **Nick Godwin**, type-in para ZX81 da
  **Home Computing Weekly nº 33, 18/10/1983, p. 23**, conforme o
  índice de type-ins da revista compilado no fórum World of
  Spectrum (data, edição, página, autor e máquina ZX81; não é
  Spectrum nem ZX80).
- Anti-duplicado rigoroso de título, slug e variantes com/sem hífen
  (`tricky-calculations` livre) e de fonte+edição+página no
  `CATALOGO-ZX81.md`, no `repo/` e em todas as `sequencia-*/`.
- A pasta reservada `cogitado-forestgrovemen-apprentice-rat/` foi
  renomeada para `tricky-calculations/` só depois de confirmar o
  destino livre, sem colisão com as pastas paralelas da sequência.
- Sem ROM, código, arte ou listagem copiados; a mecânica foi
  recriada a partir do título, com as adaptações abaixo.

## Como jogar

- Arena de 20x10: o lápis corre até um dos 4 cartões de resposta
  nos cantos e encosta no valor certo da conta mostrada no topo
  (ex.: `6 + 7 X 4 = ?` vale 34; o cartão 52 é a pegadinha de quem
  soma antes de multiplicar). Acerto vale **100 + tempo restante**.
- **O/P/A/Z** move o lápis; **M** pede a dica "X PRIMEIRO" por
  **-30 pontos**, uma vez por conta. No joystick 1: direções movem
  e o fogo pede a dica. Quem começa escolhe o controle, sem
  misturar; **Q é inerte no teclado** (é o "baixo" do joystick 1).
- Cartão errado ou tempo esgotado custa uma vida. São 3 vidas.
- **A** no título: nível fácil/normal/difícil — tempo por conta de
  90/60/40 e operandos maiores nos níveis altos; no difícil uma
  borracha persegue o lápis e o toque custa uma vida.
- **B** no título: cota de **8 ou 12 acertos**. Na metade da cota
  ganha uma vida extra; cumprir a cota rende bônus de 300 mais
  100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa: ENTER volta, R recomeça, T título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

Do original constam título, autor, edição, página e máquina no
índice da revista. Nesta conversão a arena, o lápis, os 4 cartões
com a pegadinha de precedência, o tempo por conta, a dica paga, a
borracha do difícil, a cota de 8/12 acertos, os níveis, vidas,
pontos e bônus são adaptações declaradas do conjunto. Desenho,
fonte 3x5 e sons são próprios do conjunto MC-1000.

## Versões e fitas

Mesmo fonte C (`src/tricky-calculations.c`), três versões, cada uma
com build gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12
fitas WAV/CAS, com `.bin` e `.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tricky-calculations` | `tricky-calculations-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `tricky-calculations-mono` | `tricky-calculations-mono-basic` |
| SG6 em blocos (`-DSG6`) | `tricky-calculations-sg6` | `tricky-calculations-sg6-basic` |

## Técnica

- z88dk `+mc1000`, `-Cz--audio -Cz--fast`, máquina de 16 KB.
- Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
  via AY-3-8910 com registrador 7 reescrito a cada varredura.
- Desenho incremental: a arena só é redesenhada quando algo muda
  (lápis, cartões, borracha); placar e linhas de informação só
  quando o conteúdo muda. Na SG6 o placar também é em blocos e os
  números dos cartões são desenhados em fonte 3x5 de elementos
  para ficarem legíveis.
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:
  CG6 gaming `$3269`, CG6 BASIC `$3447`, RG6 gaming `$328C`,
  RG6 BASIC `$346A`, SG6 gaming `$32B6`, SG6 BASIC `$3494`.

## Previews e smoke

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que encosta no
cartão certo até cumprir a cota, pede a dica, joga pelo joystick,
testa a derrota encostando nos cartões errados até zerar as vidas,
pausa ENTER/R/T, Q inerte, vida extra na metade e bônus:

- CG6: **86/86**
- RG6: **87/87** (checagem extra preto sobre branco)
- SG6: **86/86**

## Ressalvas

- SG6 é tela cheia em blocos; placar e textos são em blocos 3x3,
  legíveis mas grosseiros, como no restante do conjunto.
- As fitas usam `-Cz--fast`; em hardware real, se a carga falhar,
  usar a reserva BASIC ou regravar em velocidade normal.
- Pasta final com 40 itens, sem `__pycache__`.
