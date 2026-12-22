# Telephone Directory — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 573 da frente ZX 81 - MC 1000. A agenda chama um
nome e você disca o número certo entre quatro cartões, com o
sino tocando na cabine — e a linha cruzada cruzando para
roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Shadycovemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um clássico/type-in ZX81 confirmado ainda
não convertido:

- **Telephone Directory**, de **Graham Charlton** (Romford),
  programa para **ZX81 16K**;
- publicado na ***ZX Computing***, **agosto/setembro de
  1982**, **p. 36**, na matéria “String along with your
  friends”;
- o corpo da edição confere: cabeçalho “16K Program”, texto
  apresentando utilitários para o ZX81, e a listagem com menu
  (inserir nome e número, buscar, gravar), registros de 32
  caracteres mantidos ordenados numa única cadeia de
  caracteres, busca por prefixo do nome (“SEARCH COMPLETE”)
  e `SAVE "TELEPHONE DIRECTORY"`.

Anti-duplicado: slug `telephone-directory`, título, variantes
com e sem hífen e fonte+edição+página foram conferidos nos
três catálogos, em `repo/` e em todas as pastas `sequencia-*/`
das três faixas — livres. **String Sort**, da mesma
matéria/página, é outro programa da mesma matéria (ordenar
cadeias), já convertido; **Telephone List** é de outra fonte
(livro) e outra mecânica. Candidatos descartados no caminho,
com o corpo da edição conferido: Tourist Trap (ZX80/Spectrum),
Micromouse (colide com Micro-Mouse), Ganeymede II (já
convertido, também como Xylenium Search), Ol’ Faithful (ZX80),
Slogo e Wise Moves e Programmable Sound Generator (Spectrum).
A pasta reservada `cogitado-shadycovemen-apprentice-rat/` foi
renomeada para `telephone-directory/` logo ao decidir o
substituto, como reserva imediata.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 ligações), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada chama um nome da agenda (“LIGUE PARA ANA”),
  mostra a cabine, o poste, a agenda e o sino tocando, e
  **quatro cartões de número** embaixo: um certo e três
  variantes. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** número de 4 dígitos, 30 s por ligação.
  **Normal:** 5 dígitos, 25 s. **Difícil:** 6 dígitos, 20 s.
  São 6 nomes por nível, 18 no total.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  número certo (“ERA …”).
- A **linha cruzada** cruza o topo de tempos em tempos (aviso
  “LINHA CRUZADA!”); se completar a travessia antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 ligações certas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, ligações/cota e vidas, o nome
  chamado e o tempo com as ligações (`TEMPO 25 LIG 2`).

## Adaptações declaradas

- A agenda utilitária do original (inserir, ordenar e buscar
  nomes e números) vira jogo de discar: nomes e números são
  próprios, em pt-BR sem acentos; os números errados dos
  cartões são gerados mudando um dígito, trocando dois
  dígitos e somando um ao último. Do original vêm o tema da
  agenda telefônica ordenada e a busca pelo nome — aqui, o
  nome chamado e o número certo a encontrar.
- Cabine, poste, sino, linha cruzada que rouba tempo, relógio
  por ligação, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/telephone-directory.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `telephone-directory.wav` / `telephone-directory.cas` | `telephone-directory-basic.wav` / `telephone-directory-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `telephone-directory-mono.wav` / `telephone-directory-mono.cas` | `telephone-directory-mono-basic.wav` / `telephone-directory-mono-basic.cas` |
| SG6 em blocos | `telephone-directory-sg6.wav` / `telephone-directory-sg6.cas` | `telephone-directory-sg6-basic.wav` / `telephone-directory-sg6-basic.cas` |

Na CG6, céu azul, cabine vermelha com vidro verde, aparelho e
agenda amarelos, sino e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `telephone-directory` | `$35A0` |
| `telephone-directory-basic` | `$377E` |
| `telephone-directory-mono` | `$352F` |
| `telephone-directory-mono-basic` | `$370D` |
| `telephone-directory-sg6` | `$3533` |
| `telephone-directory-sg6-basic` | `$3711` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a linha cruzada cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  ligações pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
