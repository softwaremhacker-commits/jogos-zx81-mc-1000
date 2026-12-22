# Writing a Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 406 da frente ZX 81 - MC 1000. No quadro,
uma pergunta sobre estruturar um programa: antes de
digitar, faz-se o quê — plano, tecla, lista ou erro?
O jogador escolhe o cartão certo entre quatro, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Porters
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um capítulo ZX81
confirmado ainda não convertido:

- **Writing a Program — Some General Thoughts**,
  capítulo de **Making the Most of Your ZX81**, de
  **Tim Hartnell** (Reston, **1981**), página **26**;
- o sumário da edição confere título e página; é o
  capítulo sobre pensar e estruturar o programa
  antes de digitar as linhas.

Anti-duplicado: slug `writing-a-program`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres (outros capítulos do mesmo livro
já convertidos são títulos distintos, de outras
páginas). As irmãs da 406 reivindicaram em paralelo
`a-few-facts-about-the-zx81`, `let-the-games-begin`
e `series-ac-circuit`, sem colisão com este
substituto. A pasta reservada
`cogitado-porters-apprentice-rat/` foi renomeada
para `writing-a-program/` só após confirmar que o
destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** de
  estrutura de programa, em ciclo, com a pergunta no
  quadro (linhas 10–40): **plano** (antes de digitar
  o programa), **laços** (repetir 10 vezes, que par),
  **sub-rotina** (trecho que se repete), **teste**
  (confere se funciona como), **variável** (valor que
  muda), **ordem** (linhas do BASIC em que) e
  **erro** (programa parou com erro, é o quê).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas e distratores de erro
  comum; **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas variável e erro. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo explicativo sobre como
  escrever e estruturar programas; virou partida
  solo curta: quiz de 4 cartões sobre os fatos do
  tema, 7 temas girando, distratores, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tema — plano
  antes do código — e o espírito de quadro de aula.
- As respostas foram abreviadas para caber nos
  cartões (`F/NXT`, `GOSUB`, `VARIA`, `CRESC`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/writing-a-program.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `writing-a-program.wav` / `.cas` | `writing-a-program-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `writing-a-program-mono.wav` / `.cas` | `writing-a-program-mono-basic.wav` / `.cas` |
| SG6 em blocos | `writing-a-program-sg6.wav` / `.cas` | `writing-a-program-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `writing-a-program` | `$2FAC` |
| `writing-a-program-basic` | `$318A` |
| `writing-a-program-mono` | `$2FCF` |
| `writing-a-program-mono-basic` | `$31AD` |
| `writing-a-program-sg6` | `$3150` |
| `writing-a-program-sg6-basic` | `$332E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e cartões, confere que o cartão certo
  é a resposta do tema, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
