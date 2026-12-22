# Opcode B0: OR B — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 627 da frente ZX 81 - MC 1000, fila A. Quiz de
4 cartões sobre a instrução OR B do Z80: acerte o cartão
com a resposta certa antes que o tempo da pergunta acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hudson Men /
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é título gerado, sem jogo
ZX81 localizado. Pela regra de troca da frente, ele foi substituído
por uma seção ZX81 confirmada ainda não convertida:

- **Opcode B0: OR B**, seção do opcode B0 (OR B) do
  capítulo 8, *A Dictionary of Machine Code*, de
  ***Mastering Machine Code on Your ZX81***, de **Toni
  Baker** (Interface, **1981**; 1ª edição de agosto/1981);
- o corpo da edição confere: livro para ZX81/ZX80, e o
  capítulo 8 é o dicionário de todas as instruções do Z80
  do ZX81 (não é seção Spectrum nem só ZX80). O OR B
  é o opcode B0 hex (176 decimal), instrução de 1 byte
  e 4 ciclos T: faz o OR lógico de A com o registro B,
  com o resultado em A; flags S/Z conforme o resultado,
  H=0, P/V = paridade, N=0 e C=0.

Anti-duplicado rigoroso: slug `opcode-b0-or-b`, título,
variantes com e sem hífen (`opcodeb0orb`) e fonte+seção
foram conferidos no catálogo principal
(`CATALOGO-ZX81.md`), nos catálogos das faixas B e C
(`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/`
e em todas as pastas `sequencia-*/`, incluindo as pastas
já reservadas nas sequências 627 e 628 do lote — livres.
Candidatos descartados: Cover the Box e Alphabetical
Sorting (já convertidos; este último é o “Alphabet Sort”
do sumário da *Sinclair Programs* de setembro/outubro de
1982, p. 46), Ol'Faithful (o corpo da edição de
julho/agosto de 1982, p. 41, prova que é programa para
ZX80), Clearance, Generate/Graphic Generator, Pattern
Maker e Rainbow (Spectrum no corpo da edição).
Nota de colisão: o primeiro substituto cogitado,
`opcode-ae-xor-ind-hl`, surgiu reservado por outro
conversor na sequência 627 durante a conferência e foi
abandonado. A pasta reservada
`cogitado-hudsonmen-apprentice-rat/` foi então renomeada
para `opcode-b0-or-b`, e o slug foi reconferido nas
sequências 627 e 628 logo após renomear e antes de
finalizar, sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: o quiz
foi recriado a partir do título/seção, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou direções do joystick 1) move o cursor
  entre os 4 cartões e **M** (ou fogo) confirma o cartão
  marcado.
- São **7 perguntas em ciclo** sobre o OR B: decimal
  do código (176), dígito inicial do hex B0, o B (11),
  bytes da instrução (1), ciclos T (4), capítulo do
  dicionário (8), ano do livro (1981) e decimal do opcode
  anterior AF XOR A (175). Os outros
  3 cartões trazem valores vizinhos.
- Acerto vale **100 mais o tempo restante** da pergunta.
  Errar o cartão ou deixar o tempo acabar custa **1 vida**
  (são 3) e a mensagem mostra a resposta certa.
- **Nível (A):** tempo por pergunta de 45/30/20 segundos
  (fácil/normal/difícil).
- **Cota (B):** 6 acertos (padrão) ou 10. Na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram o tempo restante e a pergunta.

## Adaptações declaradas

- A seção do livro virou um quiz de 4 cartões com as 7
  perguntas acima, cursor, tempo por pergunta, níveis,
  vidas, cota, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Da fonte vêm o opcode
  B0, o OR B, o capítulo 8 do dicionário e o ano de
  1981.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/opcode-b0-or-b.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `opcode-b0-or-b.wav` / `opcode-b0-or-b.cas` | `opcode-b0-or-b-basic.wav` / `opcode-b0-or-b-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `opcode-b0-or-b-mono.wav` / `opcode-b0-or-b-mono.cas` | `opcode-b0-or-b-mono-basic.wav` / `opcode-b0-or-b-mono-basic.cas` |
| SG6 em blocos | `opcode-b0-or-b-sg6.wav` / `opcode-b0-or-b-sg6.cas` | `opcode-b0-or-b-sg6-basic.wav` / `opcode-b0-or-b-sg6-basic.cas` |

Na CG6, fundo azul, cartões amarelos com números verdes,
cursor e textos de informação vermelhos, placar amarelo.
Na RG6, desenhos pretos sobre fundo branco, cartões pretos
com números brancos. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `opcode-b0-or-b` | `$2F93` |
| `opcode-b0-or-b-basic` | `$3171` |
| `opcode-b0-or-b-mono` | `$2F5B` |
| `opcode-b0-or-b-mono-basic` | `$3139` |
| `opcode-b0-or-b-sg6` | `$2FEB` |
| `opcode-b0-or-b-sg6-basic` | `$31C9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a pergunta e os cartões, marca o cartão da resposta
  certa até cumprir a cota de 6 pelo teclado (com erro no
  meio, metade com vida extra e bônus), pausa, cota 10 e
  derrota por 3 erros pelo joystick 1:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
