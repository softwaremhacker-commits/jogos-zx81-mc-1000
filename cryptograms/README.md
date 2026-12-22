# Cryptograms — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 309 da frente ZX 81 - MC 1000. Uma frase em
português cifrada por substituição simples: cada letra
virou outra letra, e cabe a você descobrir qual é qual.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Eagle”** (fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Cryptograms**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **19**, página
  **58** (o sumário da edição confere o capítulo; o livro
  traz programas para Spectrum e ZX81).

Anti-duplicado: slug `cryptograms`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `cryptogram` e `criptograma` — livres.
`code-breaker` e `blaster-mind`, já convertidos, são
outros jogos (código numérico, não frase cifrada); os
capítulos vizinhos do mesmo livro já convertidos
(Ecological Chain, cap. 12; Beasts on the Steps, cap. 15;
Several Times Knightly, cap. 14) também são outros
puzzles. A pasta reservada `the-lion-and-the-eagle/` foi
renomeada para `cryptograms/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 frases), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A frase aparece em duas linhas por trecho: em cima, a
  letra clara já descoberta (ou `-`); embaixo, a letra
  cifrada. Abaixo da frase, a faixa do alfabeto mostra o
  mapa cifra → clara descoberto até aqui (na SG6, a
  seleção vai na linha de informação).
- **Teclado:** digite a **letra cifrada** e depois a
  **letra clara** do palpite. Digitar a mesma cifra de novo
  cancela a seleção. **ENTER** pede uma dica.
- **Joystick 1:** esquerda/direita anda com o cursor na
  faixa do alfabeto, **fogo** escolhe a cifra,
  esquerda/direita gira a letra candidata e **fogo**
  confirma; **cima** pede dica (sem seleção) e **baixo**
  cancela a seleção.
- Letra certa **trava em toda a frase** e vale **50
  pontos**. Palpite errado conta um erro; estourar o
  limite de erros custa uma vida e troca a frase. Palpite
  com letra clara já usada em outra cifra é recusado sem
  contar erro, assim como escolher letra já descoberta.
- A **dica** revela uma letra (a selecionada, se houver)
  e custa **30 pontos**. Cada frase já começa com as
  letras mais frequentes dadas.
- Nível: **fácil** frase curta, 3 letras dadas, 3 dicas e
  limite de 8 erros; **normal** frase média, 2 dadas, 2
  dicas, 6 erros; **difícil** frase longa, 1 dada, 1 dica,
  5 erros. A cifra é sorteada a cada frase, sem letra fixa
  (nenhuma letra cifra para si mesma).
- Completar a frase vale **300 pontos**, mais **20 por
  erro** que sobrou do limite e **25 por dica** não usada.
- **Cota:** 2 frases (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1 — por isso as frases e a cifra não
  usam a letra Q.
- O placar mostra pontos, frases/cota e vidas; as linhas
  de informação mostram letras resolvidas/distintas,
  erros/limite, seleção e dicas.

## Adaptações declaradas

- Frases em português, sem acentos e sem a letra Q (Q é
  inerte no teclado), provérbios e ditos conhecidos, são
  desta conversão; a cifra por substituição simples sem
  letra fixa é a mecânica do título.
- Digitar cifra + clara no teclado e cursor na faixa do
  alfabeto com candidata girando no joystick são o padrão
  de controle da frente. Letras dadas, dicas pagas, limite
  de erros, níveis, cota de frases, vidas, pontos e bônus
  são acréscimos do padrão da frente para partida solo
  curta.
- Na SG6 não há faixa do alfabeto (não cabe em blocos com
  a frase); a seleção e a candidata aparecem na linha de
  informação.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/cryptograms.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cryptograms.wav` / `cryptograms.cas` | `cryptograms-basic.wav` / `cryptograms-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cryptograms-mono.wav` / `cryptograms-mono.cas` | `cryptograms-mono-basic.wav` / `cryptograms-mono-basic.cas` |
| SG6 em blocos | `cryptograms-sg6.wav` / `cryptograms-sg6.cas` | `cryptograms-sg6-basic.wav` / `cryptograms-sg6-basic.cas` |

Na CG6, fundo azul, letra clara amarela, cifra vermelha e
seleção sublinhada em amarelo. Na RG6, tudo preto sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: a frase e a faixa só são
  redesenhadas quando uma letra é selecionada, travada ou
  revelada; girar a candidata no joystick redesenha só a
  faixa e a linha de informação.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cryptograms` | `$396C` |
| `cryptograms-basic` | `$3B4A` |
| `cryptograms-mono` | `$398E` |
| `cryptograms-mono-basic` | `$3B6C` |
| `cryptograms-sg6` | `$38EA` |
| `cryptograms-sg6-basic` | `$3AC8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  decifra a frase pelo teclado (duas frases, fechando a
  cota de 2) e pelo joystick 1, além de seleção/cancelo,
  letra dada e letra já usada recusadas sem contar erro,
  palpite errado contando erro, dica revelando letra, Q
  inerte, pausa, cota 3 e derrota estourando o limite de
  erros no difícil:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
