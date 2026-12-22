# Spiderwoman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 346 da frente ZX 81 - MC 1000. Preso na teia da
aranha, descubra a letra secreta que ela pensou oferecendo
palavras: ela só diz se a letra está ou não na palavra.
Chute certo e escape; chute errado, ou idas demais, e você
vira mosca para sempre.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Sheep”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Spiderwoman**, de **Val Robinson**;
- livro ***Creepy Computer Games*** (Usborne, **1983**),
  página **8**;
- o sumário e o corpo do livro conferem: a listagem
  principal de cada programa é a do **ZX81** (com memória
  extra), e as linhas alteradas para Spectrum, BBC, VIC 20,
  Dragon, Oric, TRS-80 e Apple vêm marcadas com símbolos. A
  mecânica do corpo do livro: a aranha escolhe uma letra
  secreta; o jogador oferece palavras de 4 a 8 letras e ela
  diz se a letra está na palavra; tendo a letra, o jogador
  pode chutar a letra — errar vira mosca — ou seguir
  oferecendo palavras; passar de 15 idas é tarde demais e
  também vira mosca; palavra fora de 4–8 letras conta ida
  do mesmo jeito.

Anti-duplicado: slug `spiderwoman`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`spider-woman` e “spider woman” — livres. Os demais
programas do livro (Computer Nightmare, The Number Wizard,
Ghost Guzzler, Gravedigger, Mad House, Ghost Maze e Seance)
já foram convertidos; Spiderwoman era o que faltava. A pasta
reservada `cogitado-goat-sheep/` foi renomeada para
`spiderwoman/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** gira a letra candidata (a régua do alfabeto sob a
  teia mostra onde ela está), **M** (ou fogo) põe a letra na
  palavra, **A** apaga a última letra e **Z** envia a
  palavra. No teclado também dá para **digitar a letra**
  direto, enviar com **ENTER** e apagar com a tecla de
  apagar. No joystick 1, as direções e o fogo fazem o mesmo.
- A palavra tem de **4 a 8 letras**; palavra curta conta uma
  ida do mesmo jeito, como no original. A aranha responde
  **TEM!** ou **NAO TEM ESSA!**, e a teia aperta um fio no
  topo a cada ida, com a mosca subindo rumo à aranha.
- Com a letra na palavra, abre o **chute**: **O/P** escolhe
  a letra e **M**/fogo chuta; **Z** (ou baixo no joystick)
  segue oferecendo palavras sem chutar. Chute errado custa
  uma vida — virou mosca. Estourar o limite de idas também
  custa uma vida.
- **Nível:** limite de **18/15/12 idas** (fácil/normal/
  difícil; 15 é o limite do original). Palavra com a letra
  vale 10 pontos; escapar vale 200 mais 10 por ida restante.
- **Cota:** 3 fugas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram a palavra montada e a letra candidata
  com as idas (`O IDAS 0/18`).

## Adaptações declaradas

- A digitação livre da palavra no original virou montagem
  letra a letra com O/P+M/fogo (no teclado, digitar a letra
  também põe), para o mesmo controle servir ao joystick 1;
  A apaga, Z/ENTER envia, e no chute M/fogo chuta e Z segue
  sem chutar.
- Níveis com limite de idas 18/15/12, cota de 3/5 fugas,
  vidas, pontos, bônus, a teia que aperta a cada ida e a
  mosca que sobe são acréscimos do padrão da frente para
  partida solo curta. Do original vêm a letra secreta, as
  palavras de 4 a 8 letras, o sim/não da aranha, o chute
  opcional com erro fatal, o limite de 15 idas e a palavra
  curta contando ida.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/spiderwoman.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spiderwoman.wav` / `spiderwoman.cas` | `spiderwoman-basic.wav` / `spiderwoman-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spiderwoman-mono.wav` / `spiderwoman-mono.cas` | `spiderwoman-mono-basic.wav` / `spiderwoman-mono-basic.cas` |
| SG6 em blocos | `spiderwoman-sg6.wav` / `spiderwoman-sg6.cas` | `spiderwoman-sg6-basic.wav` / `spiderwoman-sg6-basic.cas` |

Na CG6, teia e textos amarelos e vermelhos sobre fundo azul,
aranha vermelha, casas vazias da palavra verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `spiderwoman` | `$343A` |
| `spiderwoman-basic` | `$3618` |
| `spiderwoman-mono` | `$33D7` |
| `spiderwoman-mono-basic` | `$35B5` |
| `spiderwoman-sg6` | `$33D7` |
| `spiderwoman-sg6-basic` | `$35B5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  letra secreta do estado do jogo, monta palavras com e sem
  a letra, testa palavra curta, seguir sem chutar, chute
  errado, digitação direta e apagar, fecha a cota de 3 fugas
  pelo teclado e uma fuga pelo joystick 1, além de pausa,
  cota 5 e derrota por chutes errados:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
