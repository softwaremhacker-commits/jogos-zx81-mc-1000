# Anagrams Against the Clock — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 311 da frente ZX 81 - MC 1000. As letras de
uma palavra vêm embaralhadas em fichas, com uma dica de
tema: monte a palavra letra a letra, na ordem, contra o
relógio — cinco palavras por rodada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion, the
Mouse and the Fox”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Anagrams Against the Clock**, type-in **ZX81** de
  **Ian Stewart e Robin Jones**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), **capítulo 17**,
  página **51** — o sumário do livro lista o capítulo
  entre Solitaire (cap. 16, p. 48) e Hidden Words
  (cap. 18, p. 54), este já convertido em sequência
  anterior, como os demais capítulos do livro usados
  pela frente.

Anti-duplicado: slug `anagrams-against-the-clock`, título
e fonte livro+capítulo+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
É distinto do **Anagram** já convertido (type-ins de
Sinclair Programs/Sinclair User, outra mecânica: digitar
a palavra inteira). A pasta reservada
`the-lion-the-mouse-and-the-fox/` foi renomeada para
`anagrams-against-the-clock/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada são **5 palavras** sorteadas de uma lista
  de **24** em português sem acentos, sem repetir a
  anterior. A tela mostra a dica do tema (`DICA ANIMAL`,
  `FRUTA`, `CASA` ou `NATUREZA`), as casas da palavra
  (letra posta ou `.`) e as **fichas embaralhadas**.
- **O/P** (ou **A/Z**) escolhe a ficha — o `V` marca a
  escolhida — e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo. Ficha usada vira
  `.` e o cursor pula para a próxima livre.
- Letra certa na ordem: **10 pontos** e avança a casa.
  Palavra completa: **50 pontos**. Letra fora da ordem:
  gasta uma tentativa e perde **5 segundos**.
- Completar as 5 palavras vence o relógio da rodada:
  **300 pontos** mais **1 por segundo** restante, e as
  ampulhetas da cena marcam as palavras certas.
- **Nível:** fácil 120 s e 4 tentativas, normal 90 s e
  3, difícil 60 s e 2. Acabar o tempo ou as tentativas
  custa uma vida.
- **Cota:** 2 rodadas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota, vidas e tempo
  restante.

## Adaptações declaradas

- Do original vem a ideia de anagramas contra o relógio
  no ZX81; as palavras, as dicas de tema, a montagem
  letra a letra por fichas e toda a partida (níveis,
  tentativas, relógio, vidas, cota, pontos e bônus) são
  acréscimos do padrão da frente para partida solo curta.
- As 24 palavras são novas, em português sem acentos,
  de 5 a 7 letras, em quatro temas de seis palavras. O
  embaralhamento nunca devolve a palavra já montada.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/anagrams-against-the-clock.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `anagrams-against-the-clock.wav` / `anagrams-against-the-clock.cas` | `anagrams-against-the-clock-basic.wav` / `anagrams-against-the-clock-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `anagrams-against-the-clock-mono.wav` / `anagrams-against-the-clock-mono.cas` | `anagrams-against-the-clock-mono-basic.wav` / `anagrams-against-the-clock-mono-basic.cas` |
| SG6 em blocos | `anagrams-against-the-clock-sg6.wav` / `anagrams-against-the-clock-sg6.cas` | `anagrams-against-the-clock-sg6-basic.wav` / `anagrams-against-the-clock-sg6-basic.cas` |

Na CG6, fundo azul, quadro e textos amarelos, fichas e
dica vermelhas, mesa verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 e as linhas de texto alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `anagrams-against-the-clock` | `$38E8` |
| `anagrams-against-the-clock-basic` | `$3AC6` |
| `anagrams-against-the-clock-mono` | `$3813` |
| `anagrams-against-the-clock-mono-basic` | `$39F1` |
| `anagrams-against-the-clock-sg6` | `$3851` |
| `anagrams-against-the-clock-sg6-basic` | `$3A2F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a palavra sorteada e as fichas, monta as palavras
  letra a letra e fecha a cota de 2 rodadas pelo teclado
  e uma rodada pelo joystick 1, além de letra errada com
  tentativa e 5 s gastos, pausa, cota 3 e derrota por
  tentativas no difícil:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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
- Pasta completa com 40 itens.
