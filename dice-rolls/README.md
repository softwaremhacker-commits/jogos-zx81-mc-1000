# Dice Rolls — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 387 da frente ZX 81 - MC 1000. A **tabela de
frequências** do programa original vira partida: o dado
é rolado várias vezes, as contagens das faces **1 a 6**
aparecem na tela e o jogador responde entre **quatro
cartões** — qual face mais saiu, qual menos saiu ou
quantas vezes saiu uma face dada — antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tanner and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Dice Rolls**, programa do livro **Getting Acquainted
  With Your ZX81**, de Tim Hartnell (Creative Computing
  Press, **1982**), página **75** (descrição nas páginas
  74–75);
- o corpo da edição confere a mecânica: o programa pede
  quantas vezes o dado deve ser rolado, mostra a face e
  o número de cada rolagem e monta abaixo a tabela de
  quantas vezes cada número de 1 a 6 apareceu.

Anti-duplicado: slug `dice-rolls`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`dice-roll`, `dicerolls` e “dice rolls” (sem ocorrência)
e os títulos vizinhos `dice-game`, `dice-jack`,
`dice-simulation`, `lucky-dice` e `electronic-dice` — são
outros programas; a página 75 desse livro estava livre.
A pasta reservada `cogitado-tanner-rat/` foi renomeada
para `dice-rolls/` só após confirmar que o destino não
existia; as irmãs da sequência 387 reivindicaram
`data-sort`, `overlapping-spirals` e `road-up`, sem
colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“DADO N VEZES”** e a tabela em duas
  fileiras (“1:0 2:3 3:2” / “4:2 5:3 6:2”), a pergunta
  em destaque (“FACE QUE MAIS SAIU?”, “FACE QUE MENOS
  SAIU?” ou “QUANTAS VEZES O 4?”) e **quatro cartões**
  de resposta em grade 2×2, com o cursor “>” no cartão
  escolhido. A soma das contagens é sempre o número de
  rolagens, e o máximo e o mínimo são sempre únicos por
  desenho, para a pergunta ter uma só resposta certa.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma tabela nova.
  Erro ou tempo esgotado mostra “ERA …” com a resposta
  certa, zera a sequência e custa **uma vida**.
- **Nível (A):** 12/18/24 rolagens por tabela e tempo
  de 20/15/10 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da tabela, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era um utilitário sem jogador: ele só rolava
  o dado o número de vezes pedido e imprimia a tabela de
  frequências. Responder perguntas sobre a tabela entre
  quatro cartões, os três tipos de pergunta, o máximo e o
  mínimo únicos, o tempo por tabela, os níveis de
  rolagens, as vidas, a cota de 6/10 acertos, os pontos
  e os bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vem a tabela de
  quantas vezes cada face do dado saiu.
- Na SG6 a tela vai em blocos, com tabela, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dice-rolls.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dice-rolls.wav` / `dice-rolls.cas` | `dice-rolls-basic.wav` / `dice-rolls-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dice-rolls-mono.wav` / `dice-rolls-mono.cas` | `dice-rolls-mono-basic.wav` / `dice-rolls-mono-basic.cas` |
| SG6 em blocos | `dice-rolls-sg6.wav` / `dice-rolls-sg6.cas` | `dice-rolls-sg6-basic.wav` / `dice-rolls-sg6-basic.cas` |

Na CG6, fundo azul com tabela e cartões amarelos e as
contagens em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tabela,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dice-rolls` | `$30BD` |
| `dice-rolls-basic` | `$329B` |
| `dice-rolls-mono` | `$30E0` |
| `dice-rolls-mono-basic` | `$32BE` |
| `dice-rolls-sg6` | `$31E9` |
| `dice-rolls-sg6-basic` | `$33C7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê contagens, rolagens, tipo de pergunta, face alvo,
  cartões e cursor da memória e confere que a soma das
  contagens é o número de rolagens e que a resposta
  confere com a tabela (máximo/mínimo únicos) —
  movimentos do cursor nas quatro direções, Q inerte no
  teclado, cota de 6 acertos pelo teclado com vida extra
  na metade, pausa, cota 10, acerto pelo joystick 1 e
  derrota por erros:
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
