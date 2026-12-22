# Prime Numbers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 320 da frente ZX 81 - MC 1000. Quatro cartas com
números na tela e só uma delas guarda um número primo:
ache a carta certa antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tortoise and
the Ducks”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Prime Numbers** (no corpo, *Prime Number Calculator*),
  de **Mark Colson**, type-in para o **ZX81** em
  ***Sinclair Programs***, **julho/agosto de 1982, p. 37**.
  O corpo da edição foi conferido: é uma calculadora rápida
  de primos — ao rodar, a série de números primos vai sendo
  impressa na parte de baixo da tela, com os anteriores
  rolando para cima, até apertar BREAK; com o ajuste
  indicado na revista, ela acha o primeiro primo de sete
  dígitos em cerca de 13 segundos.

Anti-duplicado: slug `prime-numbers`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados na conferência do
corpo das edições: *Paintpad*, *Clearance* e *Generate*
(Sinclair Programs, setembro/outubro de 1982) são programas
de **Spectrum**; *Cover the Box* (julho/agosto de 1982,
p. 42) é o *Shut the Box* já convertido; *Ol' Faithful*
(p. 41) é programa de **ZX80**; *Fire Brigade* do sumário
é o *Fire Escape* do corpo, já convertido. A pasta
reservada `cogitado-tortoise-ducks/` foi renomeada para
`prime-numbers/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 primos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra **4 cartas** com números; **só uma**
  tem número **primo** (divisível apenas por 1 e por ele
  mesmo; o 1 não é primo). **O/P** e **A/Z** movem o cursor
  entre as cartas e **M** (ou fogo) **escolhe** a carta.
- Escolher um composto **risca a carta**, mostra a
  **fatoração** dele na tela (por exemplo, `51=3X17`) e
  gasta uma tentativa: são **3 tentativas** por rodada
  (2 no difícil). Carta riscada não gasta tentativa de
  novo. Sem tentativa, ou com o **tempo esgotado**, o
  primo certo é revelado e perde-se uma vida.
- **Nível fácil:** primos até 47 (compostos até 50), 30 s e
  a dica “DIVIDE POR 1” na tela. **Normal:** primos de 53
  a 149, 25 s. **Difícil:** primos de 151 a 397, 20 s e
  2 tentativas.
- Primo certo vale **50 + 25 por nível + 10 por tentativa
  restante + segundos restantes**.
- **Cota:** 8 primos (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Do original vêm o tema — calcular e exibir números
  primos no ZX81 — e a ideia de uma ferramenta rápida de
  primos, aqui virada em desafio de reconhecimento.
- Recriação declarada desta conversão, no padrão da
  frente: as 4 cartas com um único primo, a fatoração
  mostrada no erro, as faixas por nível (até 47, 53–149 e
  151–397), tentativas, tempo por rodada, pontos, vidas e
  cota 8/12. O crivo por divisão de tentativa roda no
  próprio jogo para sortear primo e compostos distintos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/prime-numbers.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `prime-numbers.wav` / `prime-numbers.cas` | `prime-numbers-basic.wav` / `prime-numbers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `prime-numbers-mono.wav` / `prime-numbers-mono.cas` | `prime-numbers-mono-basic.wav` / `prime-numbers-mono-basic.cas` |
| SG6 em blocos | `prime-numbers-sg6.wav` / `prime-numbers-sg6.cas` | `prime-numbers-sg6-basic.wav` / `prime-numbers-sg6-basic.cas` |

Na CG6, fundo azul, cartas amarelas com números azuis,
carta do cursor verde e carta riscada vermelha. Na RG6,
cartas brancas de borda preta e cursor preto sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as cartas cujo estado muda são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `prime-numbers` | `$30C2` |
| `prime-numbers-basic` | `$32A0` |
| `prime-numbers-mono` | `$3174` |
| `prime-numbers-mono-basic` | `$3352` |
| `prime-numbers-sg6` | `$3149` |
| `prime-numbers-sg6-basic` | `$3327` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o índice e o valor do primo, confere a primalidade e a
  faixa por nível, erra de propósito gastando tentativa e
  riscando a carta, resolve os 8 primos da cota pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 12,
  nível difícil, primo pelo joystick 1 e derrota por erros:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
