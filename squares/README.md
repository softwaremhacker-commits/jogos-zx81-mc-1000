# Squares — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 385 da frente ZX 81 - MC 1000. A tabela de
quadrados que **sobe com SCROLL** vira partida: quatro
linhas prontas da tabela e a linha atual
**“N X N = ?”** para completar, escolhendo um de
**quatro cartões**. Cada acerto faz a tabela subir uma
linha (o N cresce); erro — ou tempo esgotado — mostra
o valor certo, sobe a linha mesmo assim e custa uma
vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Grocer and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Squares (demonstrating SCROLL)**, programa do livro
  **Getting Acquainted With Your ZX81**, de Tim Hartnell
  (Creative Computing Press, **1982**), página **10**;
- o corpo da edição confere a mecânica: o programa pede
  o menor e o maior número e imprime a tabela
  “N squared is N×N”, usando `SCROLL` quando a tela
  enche, para a tabela continuar subindo.

Anti-duplicado: slug `squares`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`square`, `wordsquare`, `squareology`, `square-spiral`
e `magic-square` — são outros programas, e a página 10
desse livro estava livre. A pasta reservada
`cogitado-grocer-rat/` foi renomeada para `squares/`
só após confirmar que o destino não existia e que as
pastas irmãs da sequência 385 não reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **quatro linhas prontas** da tabela
  (N−4 até N−1), a **linha atual** “N X N = ?” em
  destaque e **quatro cartões** de resposta em grade
  2×2, com o cursor “>” no cartão escolhido. Os
  distratores são os quadrados vizinhos, (N−1)² e
  (N+1)², e N²−10, embaralhados.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e a tabela **sobe**
  uma linha. Erro ou tempo esgotado mostra “ERA …” com
  o valor certo, zera a sequência, sobe a linha e custa
  **uma vida**.
- **Nível (A):** N inicial sorteado em 4–7 / 7–12 /
  12–19 e tempo por linha de 20/15/10 segundos
  (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da linha, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era uma demonstração do `SCROLL` sem
  jogador: ele só imprimia a tabela entre os números
  pedidos. Completar a linha atual entre quatro cartões,
  os distratores vizinhos, o tempo por linha, os níveis
  de faixa de N, as vidas, a cota de 6/10 acertos, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vem a tabela de
  quadrados subindo linha a linha, aqui com as quatro
  últimas linhas sempre à vista.
- Na SG6 a tela vai em blocos, com tabela, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/squares.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `squares.wav` / `squares.cas` | `squares-basic.wav` / `squares-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `squares-mono.wav` / `squares-mono.cas` | `squares-mono-basic.wav` / `squares-mono-basic.cas` |
| SG6 em blocos | `squares-sg6.wav` / `squares-sg6.cas` | `squares-sg6-basic.wav` / `squares-sg6-basic.cas` |

Na CG6, fundo azul com tabela e cartões amarelos e a
linha atual em vermelho. Na RG6, tudo preto sobre fundo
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
| `squares` | `$2B4B` |
| `squares-basic` | `$2D29` |
| `squares-mono` | `$2B6E` |
| `squares-mono-basic` | `$2D4C` |
| `squares-sg6` | `$2C77` |
| `squares-sg6-basic` | `$2E55` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê N, resposta, cartões e cursor da memória e completa
  as linhas — movimentos do cursor nas quatro direções,
  Q inerte no teclado, cota de 6 acertos pelo teclado
  com vida extra na metade, pausa, cota 10, acerto pelo
  joystick 1 e derrota por erros:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
