# Quote Unquote — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 573 da frente ZX 81 - MC 1000. Uma frase conhecida aparece entre aspas, com as letras trocadas por estrelas; chute qual é a frase entre quatro cartões — cada chute errado revela uma letra aleatória ainda oculta, como no original, e o objetivo é acertar com o menor número de tentativas.

## Origem e troca declarada

O cogitado reservado da sequência era **"Prospectmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Quote Unquote**, type-in **ZX81 1K** de **Mark Allan**, revista ***Popular Computing Weekly***, vol. 1, n. 9, **17 de junho de 1982**, página **16** (seção Open Forum);
- o corpo da edição confere a mecânica: jogo para dois ou mais jogadores, à la forca; o jogador A digita uma citação ou provérbio conhecido e todas as letras são trocadas por estrelas, com a frase entre aspas (o exemplo da revista é "VENI, VIDI, VICI"); o jogador B chuta a frase inteira ou passa; se o chute está errado, uma letra aleatória é revelada; isso se repete até a frase ser acertada, quando o número de tentativas é mostrado — o objetivo é acertar com o menor número de chutes. É material do ZX81, não de Spectrum nem de ZX80.

Anti-duplicado: slug `quote-unquote`, variante sem hífen (`quoteunquote`), título e fonte revista+edição+página foram conferidos nos três catálogos (principal, faixa B e faixa C), em `repo/` e em todas as pastas `sequencia-*/` das três faixas — livres (The 'S-Quote' Section e The 'Quote Code' Section são outros itens). Candidatos descartados: Mind Reader (colisão declarada: outro conversor da sequência 573 reservou o slug antes), Labyrinth e Alien Attack (já convertidos) e Magic Squares (variante do Magic Square já convertido). A pasta reservada `cogitado-prospectmen-apprentice-rat/` foi renomeada para `quote-unquote/` logo ao decidir o substituto, e as pastas de `sequencia-573/` e `sequencia-574/` foram reconferidas antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 frases), **H** abre a ajuda e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada sorteia uma de **14 frases** (provérbios curtos em português, mais o "VENI VIDI VICI" do exemplo da revista), mostrada entre aspas com as letras em estrelas e os espaços visíveis, junto do contador de letras reveladas. Abaixo, **4 cartões** com frases candidatas: a certa e três vizinhas da lista, em ordem girada.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` pela lista de cartões, um passo por toque; **M** (ou fogo) chuta a frase do cartão. Chute errado marca o cartão com **X**, conta uma tentativa e **revela todas as ocorrências de uma letra aleatória ainda oculta** — a mensagem diz qual letra saiu. **3 erros na mesma frase** ou o fim do tempo custam uma vida, e a mensagem mostra a frase certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 2 por segundo restante, menos 15 por tentativa, com 50 extras se acertar de primeira. **Cota:** 6 frases (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e tentativas da rodada (`ROD2 T19 TENT1`).

## Adaptações declaradas

- O original é para dois ou mais jogadores, com um digitando a frase; aqui é partida solo contra 14 provérbios sorteados em ciclo, e o chute da frase inteira vira escolha entre 4 cartões candidatos. Do original vêm o título, a frase entre aspas com letras em estrelas, a letra aleatória revelada a cada chute errado, a contagem de tentativas e o objetivo de acertar com o menor número de chutes; a letra revelada mostra todas as ocorrências dela.
- Níveis de tempo, 3 erros por vida, vidas, cota, pontos e bônus são do padrão da frente.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/quote-unquote.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `quote-unquote.wav` / `.cas` | `quote-unquote-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `quote-unquote-mono.wav` / `.cas` | `quote-unquote-mono-basic.wav` / `.cas` |
| SG6 em blocos | `quote-unquote-sg6.wav` / `.cas` | `quote-unquote-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (frase, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `quote-unquote` | `$344E` |
| `quote-unquote-basic` | `$362C` |
| `quote-unquote-mono` | `$3474` |
| `quote-unquote-mono-basic` | `$3652` |
| `quote-unquote-sg6` | `$35F2` |
| `quote-unquote-sg6-basic` | `$37D0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a frase e os cartões da memória, confere estrelas entre aspas, cartões distintos e resposta única, chuta errado e confere a letra revelada e a tentativa contada, move o cursor nos quatro sentidos, acerta até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por 3 erros em cada frase:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
