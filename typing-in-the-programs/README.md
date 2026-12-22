# Typing in the Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 409 da frente ZX 81 - MC 1000. Digite listagens
sem cair nas armadilhas da cópia e escolha, entre quatro
cartões, o número certo de cada regra de digitação.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dyers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
uma seção ZX81 confirmada ainda não convertida:

- **Typing in the programs**, seção da página **3** de
  **Computer Spacegames**, de **Daniel Isaaman e Jenny
  Tyler** (Usborne, **1982**);
- o sumário da edição traz **About this Book** na página 2
  e **Starship Takeoff** na página 4; o corpo da seção, na
  página 3, explica os símbolos das linhas de conversão
  para as outras máquinas (a listagem principal roda no
  ZX81), os seis pontos a lembrar ao digitar, a depuração
  da listagem e o comando RUN para rodar.

Anti-duplicado: slug `typing-in-the-programs`, título e
fonte livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes com e
sem hífen, com espaço e tudo junto — livres. **Typing Test**
já convertido é outro jogo (listagem de Tim Hartnell em
*70 Games for the Timex/Sinclair 1000 and 1500*, p. 182).
Uma irmã da sequência 409 reivindicou `about-this-book`,
sem colisão com este. A pasta reservada
`cogitado-dyers-apprentice-rat/` foi renomeada para
`typing-in-the-programs/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra uma **regra de digitação** numerada
  (10, 20, 30) e **quatro cartões** com números: um é a
  resposta certa e
  três são distratores. **O/P** e **A/Z** movem o cursor entre
  os cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- São **7 formas** em ciclo: os 6 pontos a lembrar (copie
  exato, ENTER no fim), a numeração das linhas (10, 20, 30,
  próxima 40), FOR não é o número 4, TO não é o número 2, a
  letra O não é o zero, as 3 letras do RUN e os 5 grupos de
  símbolos das outras máquinas (VIC/Pet, BBC, TRS-80, Apple
  e Spectrum). A ajuda resume as regras.
- **Nível fácil:** 20 s por rodada e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (as formas O-ou-zero e símbolos dão 50 a mais); errar ou
  deixar o tempo acabar custa uma vida e mostra a resposta certa
  (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número da
  linha, o tempo e a sequência (`LINHA2 T19 SEQ1`).

## Adaptações declaradas

- As sete perguntas e as respostas são próprias, em pt-BR
  sem acentos; da seção original vêm os temas (símbolos de
  conversão, pontos a lembrar, confusões O/zero e FOR/4 e
  TO/2, depuração e RUN).
- Cartões de resposta, relógio por rodada, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/typing-in-the-programs.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `typing-in-the-programs.wav` / `.cas` | `typing-in-the-programs-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `typing-in-the-programs-mono.wav` / `.cas` | `typing-in-the-programs-mono-basic.wav` / `.cas` |
| SG6 em blocos | `typing-in-the-programs-sg6.wav` / `.cas` | `typing-in-the-programs-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, regra e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `typing-in-the-programs` | `$3241` |
| `typing-in-the-programs-basic` | `$341F` |
| `typing-in-the-programs-mono` | `$3264` |
| `typing-in-the-programs-mono-basic` | `$3442` |
| `typing-in-the-programs-sg6` | `$33E5` |
| `typing-in-the-programs-sg6-basic` | `$35C3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência de cada forma,
  acerta até a cota de 6 pelo teclado, pausa/recomeça/título,
  cota 10, nível normal e derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
