# French Vocabulary — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 291 da frente ZX 81 - MC 1000. Uma palavra na
tela, quatro cartões embaixo e o relógio correndo em
Paris: escolha a tradução certa antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Eagle”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **French Vocabulary**, listagem ZX81 de **Tim Hartnell**
  em *Making the Most of Your ZX81* (Reston, 1981),
  página **93**, na seção “The ZX81 as Teacher” — treino
  de vocabulário francês.

Anti-duplicado: slug `french-vocabulary`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. Dois candidatos do mesmo
livro, Hunting on a Grid (p. 40) e Lost in Space (p. 46),
surgiram como pastas de outros conversores da própria
sequência 291 e foram abandonados, conforme a regra da
frente. A pasta reservada `the-lion-and-the-eagle/` foi
renomeada para `french-vocabulary/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da seção do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra uma palavra e **4 cartões** de
  resposta. **O/P** e **A/Z** movem a escolha entre os
  cartões e **M** (ou fogo) responde. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Fácil:** palavra em português, cartões em francês,
  20 segundos. **Normal:** francês para português,
  15 segundos. **Difícil:** a direção alterna a cada
  pergunta, 10 segundos e os cartões errados tendem a
  começar com a mesma letra da resposta certa.
- São **28 pares** de palavras do dia a dia (casa/maison,
  gato/chat, obrigado/merci, bom dia/bonjour...), sem
  acentos, como no padrão da frente.
- Acerto vale **100 + 5 por segundo restante + 50 por
  nível**; a cada **3 acertos seguidos**, bônus de 50.
  Errar ou deixar o tempo acabar **custa uma vida** e
  revela o cartão certo.
- **Cota:** 8 acertos (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de cima mostra a direção e os segundos restantes.

## Adaptações declaradas

- O treino de vocabulário do original virou partida solo
  curta no padrão da frente: 4 cartões de múltipla
  escolha, relógio por pergunta, níveis com direção e
  tempo próprios, distratores de mesma inicial no
  difícil, sequência de acertos com bônus, vidas, cota
  8/12 e bônus final.
- Os 28 pares português/francês foram escolhidos para
  esta conversão, sem acentos nas duas línguas
  (école vira ECOLE, fenêtre vira FENETRE).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) e
  textos em português, sem acentos.

## Versões e fitas

O mesmo fonte C (`src/french-vocabulary.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `french-vocabulary.wav` / `french-vocabulary.cas` | `french-vocabulary-basic.wav` / `french-vocabulary-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `french-vocabulary-mono.wav` / `french-vocabulary-mono.cas` | `french-vocabulary-mono-basic.wav` / `french-vocabulary-mono-basic.cas` |
| SG6 em blocos | `french-vocabulary-sg6.wav` / `french-vocabulary-sg6.cas` | `french-vocabulary-sg6-basic.wav` / `french-vocabulary-sg6-basic.cas` |

Na CG6, céu azul, torre e textos amarelos, telhados e
cartões vermelhos, cartão escolhido amarelo e o certo
revelado em verde. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 e os cartões alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `french-vocabulary` | `$35A4` |
| `french-vocabulary-basic` | `$3782` |
| `french-vocabulary-mono` | `$3547` |
| `french-vocabulary-mono-basic` | `$3725` |
| `french-vocabulary-sg6` | `$34F6` |
| `french-vocabulary-sg6-basic` | `$36D4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a posição do cartão certo, move a escolha pelos 4
  cartões, erra de propósito, fecha a cota de 8 pelo
  teclado (com bônus de sequência e vida extra na
  metade), confere pausa, cota 12, direção e tempo de
  cada nível, acerta pelo joystick 1 e perde zerando as
  vidas:
  - CG6: **110/110**;
  - RG6: **111/111** (checagem extra preto sobre branco);
  - SG6: **110/110**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
