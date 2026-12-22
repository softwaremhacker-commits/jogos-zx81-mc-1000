# Building a Library — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 393 da frente ZX 81 - MC 1000. A **seção da
biblioteca de fitas** do livro original vira partida: a
tela mostra um número **N** de programas e pergunta
**quantas fitas**, **quantas cópias** ou **quantos lados
gravados** a biblioteca pede — um programa por fita C-12,
duas cópias de cada programa em cada lado — e o jogador
escolhe, entre **quatro cartões**, o **total exato** antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Glovemaker
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Building a Library**, seção do livro **Making the
  Most of Your ZX81**, de Tim Hartnell (Reston, **1981**),
  página **15** (sumário, p. 15);
- o corpo da edição confere a mecânica: guardar cada
  programa numa fita C-12 própria, com duas cópias de
  cada programa em cada lado da fita e o nome escrito na
  fita e no encarte, formando a biblioteca lado a lado.

Anti-duplicado: slug `building-a-library`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`building-library`, `buildingalibrary` e `library` (sem
ocorrência como jogo convertido); a página 15 desse livro
estava livre para este título. A pasta reservada
`cogitado-glovemaker-rat/` foi renomeada para
`building-a-library/` só após confirmar que o destino não
existia. As irmãs da sequência 393 reivindicaram em
paralelo `random-numbers`, `russian-roulette` e
`simple-decision-makers`, sem colisão com este título —
este último, cogitado antes por esta frente, foi
reivindicado por outra frente da 393 e abandonado aqui,
conforme a regra da sequência.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 prateleiras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“N = … PROGS”**, a pergunta da vez
  (“QUANTAS FITAS?”, “QUANTAS COPIAS?” ou “QUANTOS
  LADOS?”), as regras (“1 PROGRAMA/FITA”, “2
  COPIAS/LADO”) e **quatro cartões** em grade 2×2 com
  totais (“R=…”) e o cursor “>” no cartão escolhido. Os
  três distratores são o total mais ou menos um passo da
  pergunta (1, 4 ou 2), dois passos e 10 — sempre os
  quatro distintos e positivos, para haver uma só
  resposta certa.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma prateleira
  nova. Erro ou tempo esgotado mostra “ERA OUTRO TOTAL!”,
  zera a sequência e custa **uma vida**.
- **Nível (A):** no fácil, só “quantas fitas” (total = N)
  com N de 2 a 6 e 20 segundos; no normal, as três
  perguntas sorteadas (fitas = N, cópias = 4×N, lados =
  2×N) com N de 3 a 10 e 15 segundos; no difícil, as três
  perguntas com N de 6 a 18 e 10 segundos.
- **Cota:** 6 prateleiras certas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da prateleira, o tempo e
  a sequência de acertos.

## Adaptações declaradas

- O original era uma seção de conselhos sem jogador: ele
  recomendava montar a biblioteca de fitas C-12, um
  programa por fita, duas cópias por lado e nome na fita
  e no encarte. O N sorteado, escolher o total exato
  entre quatro cartões, os distratores por passo da
  pergunta, as três perguntas por nível (fitas, cópias e
  lados, todas derivadas das regras do livro), o tempo
  por prateleira, as vidas, a cota de 6/10 prateleiras,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm o tema da
  biblioteca e as regras de uma fita por programa e duas
  cópias por lado.
- Na SG6 a tela vai em blocos, com pergunta, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/building-a-library.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `building-a-library.wav` / `building-a-library.cas` | `building-a-library-basic.wav` / `building-a-library-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `building-a-library-mono.wav` / `building-a-library-mono.cas` | `building-a-library-mono-basic.wav` / `building-a-library-mono-basic.cas` |
| SG6 em blocos | `building-a-library-sg6.wav` / `building-a-library-sg6.cas` | `building-a-library-sg6-basic.wav` / `building-a-library-sg6-basic.cas` |

Na CG6, fundo azul com fitas e cartões amarelos e os
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `building-a-library` | `$2D7B` |
| `building-a-library-basic` | `$2F59` |
| `building-a-library-mono` | `$2DA7` |
| `building-a-library-mono-basic` | `$2F85` |
| `building-a-library-sg6` | `$2EA7` |
| `building-a-library-sg6-basic` | `$3085` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê N, tipo da pergunta, total, cartões e cursor da
  memória e confere que o total certo bate com a regra
  (fitas = N no fácil; a pergunta da vez no normal), que
  os quatro cartões são distintos e que os distratores
  são o total ±1, ±2 ou ±10 no fácil — movimentos do
  cursor nas quatro direções, Q inerte no teclado, cota
  de 6 prateleiras pelo teclado com vida extra na metade,
  pausa, cota 10, acerto pelo joystick 1 e derrota por
  erros:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
