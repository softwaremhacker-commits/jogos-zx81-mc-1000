# Appendix 4: Sample Answers to Exercises — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 730 da frente ZX 81 - MC 1000. Quiz de
4 cartões sobre o apendice 4 do ZX81 Basic Book: escolha o cartão
certo antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era
**“The Jolly Marten Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas.
Pela regra de troca da frente, ele foi substituído
por um clássico/seção ZX81 confirmado ainda não
convertido:

- **Appendix 4: Sample Answers to Exercises**, apendice 4 (Sample Answers to Exercises), p. 148, de ZX81 Basic Book, de Robin Norman (Newnes, 1982).
- Anti-duplicado: slug `appendix-4-sample-answers-to-exercises`, título e variantes
  com e sem hífen (`appendix4sampleanswerstoexercises`) foram
  conferidos no catálogo, em `repo/` e em todas as
  pastas `sequencia-*/` (inclusive faixas paralelas)
  antes da reserva — livres. A pasta
  `sequencia-730/appendix-4-sample-answers-to-exercises/` foi criada como reserva
  só após essa conferência.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública da seção, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo por rodada), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda com a regra, e **ENTER** começa no
  teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra uma pergunta e **4 cartões**;
  um só é o certo. São 7 perguntas sobre
  o apendice 4 do ZX81 Basic Book (autor sobrenome? NORMAN; editora? NEWNES; numero cap? 4; pagina inicio? 148; pagina mais 1? 149; numero mais 1? 5; ano publicacao? 1982).
  Mova o cursor com **O/P/A/Z** (ou as direções do
  joystick 1) e confirme com **M** (ou fogo).
  Acerto vale 100 pontos mais bônus de tempo e de
  sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência.

## Adaptações declaradas

- A seção virou quiz de 4 cartões sobre 7
  perguntas, com níveis, cota 6/10, vidas, pontos
  e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm o título e
  o tema; perguntas e cartões são novos, com
  valores conferidos na fonte citada.
- Textos em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/appendix-4-sample-answers-to-exercises.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `appendix-4-sample-answers-to-exercises.wav` / `appendix-4-sample-answers-to-exercises.cas` | `appendix-4-sample-answers-to-exercises-basic.wav` / `appendix-4-sample-answers-to-exercises-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `appendix-4-sample-answers-to-exercises-mono.wav` / `appendix-4-sample-answers-to-exercises-mono.cas` | `appendix-4-sample-answers-to-exercises-mono-basic.wav` / `appendix-4-sample-answers-to-exercises-mono-basic.cas` |
| SG6 em blocos | `appendix-4-sample-answers-to-exercises-sg6.wav` / `appendix-4-sample-answers-to-exercises-sg6.cas` | `appendix-4-sample-answers-to-exercises-sg6-basic.wav` / `appendix-4-sample-answers-to-exercises-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `appendix-4-sample-answers-to-exercises` | `$3055` |
| `appendix-4-sample-answers-to-exercises-basic` | `$3233` |
| `appendix-4-sample-answers-to-exercises-mono` | `$3078` |
| `appendix-4-sample-answers-to-exercises-mono-basic` | `$3256` |
| `appendix-4-sample-answers-to-exercises-sg6` | `$31F9` |
| `appendix-4-sample-answers-to-exercises-sg6-basic` | `$33D7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  as 7 perguntas, os 4 cartões e a resposta certa
  de cada uma, joga pelo teclado até cumprir a cota
  de 6 (com vida extra na metade), testa pausa/R/T,
  cota 10, Q inerte, e pelo joystick 1 acerta e
  depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto
    sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão,
  use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
