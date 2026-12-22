# ...and what can be done with them — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 424 da frente ZX 81 - MC 1000. O que
fazer com os objetos úteis da aventura: pegar,
manter a lampareta acesa, abrir a porta com a
chave, subir pela corda, matar a fome, ler a
pista e guardar tudo no saco. O jogador escolhe
a resposta certa entre quatro cartões, antes que
o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Popes Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **...and what can be done with them**, capítulo
  de **Write Your Own Adventure Programs for Your
  Microcomputer**, de **Jenny Tyler** e
  **Les Howarth**, **Usborne**, **1983**,
  página **13**;
- o sumário e o corpo do livro foram conferidos:
  o livro traz a versão ZX81 (Timex 1000) de
  Haunted House nas páginas 39–45, e o capítulo
  segue o “Useful Objects” (p. 12) tratando do
  que pode ser feito com os objetos da aventura:
  pegá-los e carregá-los, usá-los no lugar certo
  (chave na porta, lampareta acesa no escuro,
  corda para subir e descer), comer, ler pistas
  e guardar no inventário.

Anti-duplicado: slug
`and-what-can-be-done-with-them`, título e fonte
livro+ano+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço
e tudo junto — livres. O primeiro substituto
cogitado nesta conversão,
`changing-and-adding-to-the-program`, foi
abandonado ao surgir pasta de outro conversor
com o mesmo slug nesta sequência, conforme a
regra da frente; os capítulos vizinhos do mesmo
livro já convertidos (Useful Objects, Drawing a
Grid, Hiding the Treasures, The Master Plan,
Debugging Your Adventure, Getting into the
Program, Where to Start, Extra Tips and Hints,
What is an adventure game?) não foram reusados.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com o enunciado no quadro (linhas
  10–40): objeto no chão se deve `PEGAR`;
  lampareta no escuro fica `ACESA`; chave abre a
  `PORTA`; corda serve para `SUBIR`; comida mata
  a `FOME`; livro antigo guarda pista para `LER`;
  tudo que se pega vai para o `SACO`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores do próprio tema; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas da fome e do saco.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo sobre o uso dos
  objetos numa aventura em BASIC (com versão
  ZX81 do jogo de exemplo no mesmo livro); virou
  partida solo curta: quiz de 4 cartões sobre o
  capítulo, 7 perguntas girando, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema e os usos perguntados (pegar, lampareta
  acesa, chave na porta, corda, comida, leitura
  da pista e inventário).
- As respostas foram abreviadas para caber no
  quadro e nos cartões (`PEGAR`, `ACESA`,
  `PORTA`, `SUBIR`, `FOME`, `LER`, `SACO`); o
  inventário virou “saco” para caber no cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/and-what-can-be-done-with-them.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `and-what-can-be-done-with-them.wav` / `.cas` | `and-what-can-be-done-with-them-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `and-what-can-be-done-with-them-mono.wav` / `.cas` | `and-what-can-be-done-with-them-mono-basic.wav` / `.cas` |
| SG6 em blocos | `and-what-can-be-done-with-them-sg6.wav` / `.cas` | `and-what-can-be-done-with-them-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `and-what-can-be-done-with-them` | `$2FB2` |
| `and-what-can-be-done-with-them-basic` | `$3190` |
| `and-what-can-be-done-with-them-mono` | `$2FD5` |
| `and-what-can-be-done-with-them-mono-basic` | `$31B3` |
| `and-what-can-be-done-with-them-sg6` | `$3156` |
| `and-what-can-be-done-with-them-sg6-basic` | `$3334` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é a resposta do capítulo,
  move o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
