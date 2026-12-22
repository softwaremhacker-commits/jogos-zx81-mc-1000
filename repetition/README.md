# Repetition — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 575 da frente ZX 81 - MC 1000. Um número aparece
na tela e some; você repete. Outro número entra na sequência
e você repete os dois — e assim por diante, número a número,
até fechar a cota sem tropeçar na memória.

## Origem e troca declarada

O cogitado reservado da sequência era **“Wolfcreekmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Repetition**, de **Ian Shelley** (Beaminster, Dorset),
  type-in para **ZX81 1K**;
- publicado na ***Sinclair Programs*** de **julho de 1983**,
  **p. 26**, na seção ZX-81 do sumário;
- o corpo da edição foi conferido no texto digitalizado: é
  um programa de teste de memória para o 1K ZX-81 — um número
  é exibido e desaparece, o jogador o digita; outro número é
  exibido e some, e ele digita o primeiro e depois o segundo;
  isso continua até **12 números**.

Anti-duplicado: slug `repetition`, título, autor e fonte
(revista + edição + página) foram conferidos nos três
catálogos da frente, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Candidatos descartados na busca: **1K Defenders** (já
convertido como **Defenders**, Sinclair Programs,
janeiro/fevereiro de 1983, p. 14 — o corpo da edição prova
que é o mesmo type-in de Simon Cox), **Sewer Rat** e **Mince
Pounce** (já convertidos, mesma edição de janeiro/fevereiro
de 1983), **Ol' Faithful** (o corpo da edição prova que é
programa ZX80), **Cover the Box** (já convertido), **Inca
Tomb** (é o **Aztec Tomb** já convertido) e **Star Score**
(é o **Star Dodge** já convertido). A pasta reservada
`cogitado-wolfcreekmen-apprentice-rat/` foi renomeada para
`repetition/` logo após confirmar que o destino estava livre,
e as pastas das sequências 575 e 576 foram reconferidas antes
de finalizar, sem colisão com os outros conversores do lote.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do programa, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A sequência é exibida **um número por vez**, grande no
  centro da tela, com um intervalo em branco entre eles.
  Depois aparece o **“?”** e é a sua vez: repita a sequência
  inteira, desde o primeiro número, escolhendo os dígitos no
  **painel 0–9** embaixo. **O/P** e **A/Z** movem o cursor e
  **M** (ou fogo) confirma o dígito. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Fechando um tamanho, entra **mais um número** na sequência
  e ela é exibida de novo, desde o começo. As casas coloridas
  no alto marcam os tamanhos já fechados e o atual; a barra
  embaixo marca o progresso dentro da sequência.
- **Nível fácil:** cada número fica 1,5 s na tela e o relógio
  da resposta é de 30 s + 2 s por número. **Normal:** 1 s por
  número, relógio de 22 s + 2 s por número. **Difícil:** 0,6 s
  por número, relógio de 15 s + 2 s por número.
- Cada dígito certo vale **10 + 5 por nível**; fechar o
  tamanho dá **25 por número + segundos restantes**. Errar um
  dígito ou deixar o tempo acabar custa uma vida, mostra o
  dígito certo (“ERA …”) e a sequência é exibida de novo.
- **Cota:** 6 números (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, tamanhos/cota e vidas; a linha de
  informação mostra a fase (MEMORIZE/REPITA), o tamanho, o
  progresso e o tempo (`TAM 3 0/3 T35`).

## Adaptações declaradas

- Do original vêm a mecânica inteira: número exibido que some,
  repetição acumulativa desde o primeiro, um número a mais a
  cada rodada, até o limite de 12 (aqui a cota de 6 ou 10
  fecha o jogo antes).
- Em vez de **digitar** os números no teclado, o jogador os
  escolhe num **painel 0–9 com cursor**, para o joystick 1
  jogar em igualdade com o teclado.
- Relógio por resposta, pontos, vidas, cota, vida extra na
  metade e bônus são acréscimos do padrão da frente; o nível
  (A) muda o tempo de exibição e o relógio.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/repetition.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `repetition.wav` / `repetition.cas` | `repetition-basic.wav` / `repetition-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `repetition-mono.wav` / `repetition-mono.cas` | `repetition-mono-basic.wav` / `repetition-mono-basic.cas` |
| SG6 em blocos | `repetition-sg6.wav` / `repetition-sg6.cas` | `repetition-sg6-basic.wav` / `repetition-sg6-basic.cas` |

Na CG6, céu azul, número exibido e painel amarelos, pilares e
casas vermelhos, acertos e o “?” verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e o
painel em fonte de blocos 3×5.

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
| `repetition` | `$32B9` |
| `repetition-basic` | `$3497` |
| `repetition-mono` | `$326A` |
| `repetition-mono-basic` | `$3448` |
| `repetition-sg6` | `$32AC` |
| `repetition-sg6-basic` | `$348A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e próximo dígito certo, fecha os tamanhos de 1 a 6
  pelo teclado (com um erro de propósito no tamanho 2 e a
  vida extra da metade), deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
