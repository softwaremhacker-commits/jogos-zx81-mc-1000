# Memory Test — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 322 da frente ZX 81 - MC 1000. Uma sequência de
caracteres aparece por poucos segundos e some: repita a
sequência na ordem, escolhendo cada caractere na bandeja,
antes que o tempo ou os erros acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Viper and the
File”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Memory Test** (no corpo da revista, *Memory*), de
  **C I Barnatt**, type-in para o **ZX81** em
  ***Sinclair Programs***, **julho/agosto de 1982, p. 28**.
  O corpo da edição foi conferido: ao rodar, uma série de
  10 caracteres aleatórios, letras e números, é mostrada
  por uns quatro segundos; a tela apaga e o jogador digita
  os caracteres de que se lembra; depois de uns seis
  segundos, os caracteres não digitados reaparecem na tela.

Anti-duplicado: slug `memory-test`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres, e distintos de *Memory* (Sinclair
Programs, novembro/dezembro de 1982) e de *Memory Game*,
já convertidos. Candidatos descartados na conferência do
corpo da edição: *Fire Brigade* do sumário é o *Fire
Escape* do corpo (mesma p. 28), já convertido, e *Cover
the Box* (p. 42) é o *Shut the Box* já convertido. A pasta
reservada `cogitado-viper-file/` foi renomeada para
`memory-test/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 sequências), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra a **sequência de caracteres** nas
  fichas do alto por poucos segundos (**MEMORIZE!**).
  Depois as fichas viram “?” e é hora de **repetir na
  ordem**: **O/P** e **A/Z** movem o cursor na bandeja de
  36 caracteres (**A–Z** e **0–9**) e **M** (ou fogo)
  **escolhe** o caractere da posição atual.
- Caractere certo vale **10 pontos** e avança a posição.
  Caractere errado gasta um dos **erros** da rodada e a
  posição fica. Sem erros, ou com o **tempo esgotado**, a
  sequência é revelada e perde-se uma vida.
- **Nível fácil:** 6 caracteres, mostra 4 s, responde em
  40 s, 3 erros. **Normal:** 8 caracteres, mostra 4 s,
  35 s, 2 erros. **Difícil:** 10 caracteres (como o
  original), mostra 3 s, 30 s, 2 erros.
- Fechar a sequência vale **50 + 25 por nível + 10 por
  erro restante + segundos restantes**, além dos 10 por
  caractere.
- **Cota:** 6 sequências (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Do original vêm o tema e a mecânica central: caracteres
  aleatórios de letras e números mostrados por poucos
  segundos, tela apagada, reprodução de memória e
  revelação do que faltou; o difícil usa os 10 caracteres
  do original.
- Recriação declarada desta conversão, no padrão da
  frente: em vez de digitar os caracteres lembrados (o que
  o joystick não faria), escolhe-se cada caractere numa
  bandeja de 36, na ordem da sequência, com erros e tempo
  por rodada, pontos, vidas, níveis 6/8/10 caracteres e
  cota 6/10.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/memory-test.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `memory-test.wav` / `memory-test.cas` | `memory-test-basic.wav` / `memory-test-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `memory-test-mono.wav` / `memory-test-mono.cas` | `memory-test-mono-basic.wav` / `memory-test-mono-basic.cas` |
| SG6 em blocos | `memory-test-sg6.wav` / `memory-test-sg6.cas` | `memory-test-sg6-basic.wav` / `memory-test-sg6-basic.cas` |

Na CG6, fundo azul, fichas azuis com “?”, posição atual
vermelha, acerto verde e bandeja amarela com cursor
vermelho. Na RG6, fichas brancas de borda preta e posição
atual preta sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as fichas cujo estado muda e a
  célula da bandeja do cursor são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `memory-test` | `$2F40` |
| `memory-test-basic` | `$311E` |
| `memory-test-mono` | `$3020` |
| `memory-test-mono-basic` | `$31FE` |
| `memory-test-sg6` | `$301C` |
| `memory-test-sg6-basic` | `$31FA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a sequência sorteada, erra de propósito gastando erro sem
  avançar a posição, resolve as 6 sequências da cota pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil com 10 caracteres, sequência pelo joystick
  1 e derrota por erros:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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
