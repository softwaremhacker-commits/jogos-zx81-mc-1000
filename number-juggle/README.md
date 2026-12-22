# Number Juggle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 391 da frente ZX 81 - MC 1000. **Dois
jogadores** pensam um número e fazem malabarismo com
ele: o jogador 1 **dobra, soma 5 e tira 7**; o jogador 2
**soma 6, multiplica por 3 e tira 4**. Calcule o
resultado, escolha o cartão certo e o computador
**revela o número pensado** pela fórmula inversa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Engraver and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Number Juggle**, programa do livro **Making the Most
  of Your ZX81**, de Tim Hartnell (Reston, **1981**),
  páginas **23–25**, no capítulo Number Crunching;
- o corpo da edição confere a mecânica: dois jogadores
  pensam um número; o primeiro dobra, soma 5, tira 7 e
  digita o resultado, e o computador revela o número
  pensado pela fórmula inversa; o segundo soma 6,
  multiplica por 3, tira 4 e digita o resultado, com a
  mesma revelação.

Anti-duplicado: slug `number-juggle`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`numberjuggle` e `number juggle` (sem ocorrência);
*Word Juggler* é outro jogo já convertido, e *Maths
Demonstration*, da página 22 do mesmo capítulo,
reivindicado por uma irmã da sequência 391, é outro
programa; as páginas 23–25 desse livro estavam livres.
Também foram descartados candidatos do mesmo livro por
colisão ou por serem capítulo, não programa: Hot Sauce,
Cave Master, Nine Lives, Turning the Tables, Lost in
Space, Hunting on a Grid, Flipping a Coin, Pattern
Makers e Designs on your VDU (já convertidos) e Strings
and Ladders (capítulo). A pasta reservada
`cogitado-engraver-rat/` foi renomeada para
`number-juggle/` só após confirmar que o destino não
existia; as irmãs da sequência 391 reivindicaram
`maths-demonstration`, `missile-launcher` e `shuffler`,
sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra o jogador da vez (**J1** ou **J2**), o
  tempo, o número pensado (“PENSE n”) e as operações.
  **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  **4 cartões** de resultado; **M** (ou fogo) **digita**
  o cartão escolhido.
- Acerto revela “NUMERO ERA n!” pela fórmula inversa e
  vale **100 pontos** mais 1 por segundo restante; a vez
  passa ao outro jogador. Erro ou tempo esgotado revela
  o número e o resultado, zera a sequência e custa **uma
  vida**.
- **Nível (A):** número pensado de 2–9, 3–15 ou 6–25 e
  tempo de 60/45/30 segundos (fácil/normal/difícil); no
  difícil as constantes das operações variam a cada
  rodada. Nos demais níveis valem as constantes do
  original (J1: +5/−7; J2: +6/×3/−4).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- No original, cada jogador pensava o número em segredo e
  digitava o resultado das operações. Aqui o computador
  sorteia o número pensado, mostra as operações e o
  jogador escolhe o resultado entre 4 cartões; a
  revelação pela fórmula inversa, a alternância dos dois
  jogadores e as operações com as constantes originais
  vêm do livro. O tempo por rodada, os níveis, as vidas,
  a cota de 6/10 acertos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
- Na SG6 a tela vai em blocos, com operações, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/number-juggle.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `number-juggle.wav` / `number-juggle.cas` | `number-juggle-basic.wav` / `number-juggle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-juggle-mono.wav` / `number-juggle-mono.cas` | `number-juggle-mono-basic.wav` / `number-juggle-mono-basic.cas` |
| SG6 em blocos | `number-juggle-sg6.wav` / `number-juggle-sg6.cas` | `number-juggle-sg6-basic.wav` / `number-juggle-sg6-basic.cas` |

Na CG6, fundo azul com textos amarelos e destaques em
vermelho. Na RG6, tudo preto sobre fundo branco. Na SG6,
a tela em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só os cartões, a informação e o
  placar alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `number-juggle` | `$2DA6` |
| `number-juggle-basic` | `$2F84` |
| `number-juggle-mono` | `$2DC9` |
| `number-juggle-mono-basic` | `$2FA7` |
| `number-juggle-sg6` | `$2ED2` |
| `number-juggle-sg6-basic` | `$30B0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o número pensado, o resultado, o jogador, as
  constantes e os cartões da memória e confere que a
  fórmula de cada jogador bate — movimentos do cursor
  nas quatro direções, Q inerte no teclado, acerto do
  jogador 1, alternância para o jogador 2 com a fórmula
  dele, cota de 6 acertos pelo teclado com vida extra na
  metade, pausa, cota 10, acerto pelo joystick 1 e
  derrota por erros:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
