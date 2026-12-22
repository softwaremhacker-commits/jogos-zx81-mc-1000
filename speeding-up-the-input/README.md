# Speeding up the Input — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 399 da frente ZX 81 - MC 1000. Um número
secreto de 1 a 99 espera atrás do teclado: digite dois
números e o chute sai na hora, sem apertar ENTER —
INKEY$ lê a tecla, VAL vira número e a resposta é
“suba, é maior” ou “desça, é menor”, com o intervalo
estreitando a cada chute.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Coopers
Apprentice and the Rat”** (conto/fábula clássica). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente, ele
foi substituído por um capítulo ZX81 confirmado ainda
não convertido:

- **Speeding up the Input**, capítulo 22 do livro
  **ZX81 BASIC Book**, de **Robin Norman** (Newnes,
  **1982**), páginas **73-76**;
- o corpo da edição confere a mecânica: o capítulo
  apresenta o INKEY$, que lê a tecla instantaneamente
  sem parar o programa nem apertar NEWLINE, guardar o
  caractere para uso permanente, montar textos de
  tamanho fixo, o VAL que transforma texto em número e
  o STR$ que faz o caminho inverso; o exercício 22.1
  pede o jogo de adivinhar um número de 1 a 99, dizendo
  se o chute foi baixo, alto ou certo, com cerca de
  oito chutes na memória de 1K.

Anti-duplicado: slug `speeding-up-the-input`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres.
As irmãs da 399 reivindicaram em paralelo `flowcharts`,
`in-glorious-array` e `loops-within-loops`, sem colisão
com este. A pasta reservada
`cogitado-coopers-apprentice-rat/` foi renomeada para
`speeding-up-the-input/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 segredos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada sorteia um **segredo de 1 a 99**. No
  teclado, **digitar dois números já chuta** (INKEY$ +
  VAL, sem ENTER); **M** chuta um número só, e a tecla
  de apagar corrige o dígito. Chute fora do intervalo
  conhecido não consome tentativa.
- **O/P** escolhe dezena ou unidade (a posição editada
  aparece em outra cor, sublinhada), **A/Z** sobe/desce
  o dígito e **M** chuta o número editado — ou as
  direções e o fogo do joystick 1.
- Chute errado diz **SUBA! E MAIOR** ou **DESCA! E
  MENOR** e estreita o intervalo mostrado na tela
  (`ENTRE 1 E 98`), com o último chute e os chutes
  restantes; o teclado desenhado acende uma tecla a
  cada chute. Esgotar os chutes ou o tempo custa uma
  vida e revela o segredo.
- **Nível:** fácil dá 90 s por segredo, mostra o
  intervalo e sugere o meio dele; normal dá 75 s, com
  intervalo e sem sugestão; difícil dá 60 s, só 6
  chutes e sem intervalo — só maior ou menor. Nos
  demais níveis são 8 chutes, como no exercício do
  livro.
- Acerto vale 100 pontos, mais 20 por chute restante,
  2 por segundo restante e 10 por acerto da sequência.
  **Cota:** 6 segredos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD1 T85 SEQ0`).

## Adaptações declaradas

- O capítulo do livro é um tutorial de INKEY$, VAL e
  STR$ com exercícios; virou partida solo curta: o
  exercício de adivinhar o número de 1 a 99 com cerca
  de 8 chutes é a mecânica central, com digitação
  instantânea sem ENTER, intervalo na tela, teclado
  desenhado, níveis, tempo, vidas, cota, pontos e
  bônus do padrão da frente.
- Controles do MC-1000 (dígitos, O/P/A/Z e M, ou
  joystick 1 editando dezena e unidade).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/speeding-up-the-input.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `speeding-up-the-input.wav` / `speeding-up-the-input.cas` | `speeding-up-the-input-basic.wav` / `speeding-up-the-input-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `speeding-up-the-input-mono.wav` / `speeding-up-the-input-mono.cas` | `speeding-up-the-input-mono-basic.wav` / `speeding-up-the-input-mono-basic.cas` |
| SG6 em blocos | `speeding-up-the-input-sg6.wav` / `speeding-up-the-input-sg6.cas` | `speeding-up-the-input-sg6-basic.wav` / `speeding-up-the-input-sg6-basic.cas` |

Na CG6, fundo azul, textos e teclado amarelos e
destaques vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (intervalo,
  dica, chute, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `speeding-up-the-input` | `$30B6` |
| `speeding-up-the-input-basic` | `$3294` |
| `speeding-up-the-input-mono` | `$30D9` |
| `speeding-up-the-input-mono-basic` | `$32B7` |
| `speeding-up-the-input-sg6` | `$31BE` |
| `speeding-up-the-input-sg6-basic` | `$339C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê segredo e intervalo, digita chutes de dois números
  sem ENTER, confere apagar, chute inválido sem
  consumir tentativa, dica maior/menor estreitando o
  intervalo, acerta até fechar a cota de 6 pelo teclado
  e um acerto pelo joystick 1 editando os dígitos, além
  de Q inerte, pausa, cota 10 e derrota sem chutes:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
