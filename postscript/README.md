# Postscript — ZX81/TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 457 da frente ZX 81 - MC 1000.
A nota final que fecha o livro do TS1000:
diante de um cartão sobre o livro que a
nota encerra, o jogador escolhe o número
certo entre quatro, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Scythemen Apprentice and the Rat"**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um título
ZX81/TS1000 confirmado ainda não convertido:

- **Postscript**, página **197**, de **Mastering
  Your Timex Sinclair 1000 Personal
  Computer**, de **Tim Hartnell** e **Dilwyn
  Jones** (Bantam Books, **1983**);
- é a nota final do livro do TS1000 (clone do
  ZX81), depois do apêndice e antes do índice
  da página 199 — não é item só de Spectrum
  nem de ZX80.

Anti-duplicado: slug `postscript`, título e
fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen (`post-script`) — livres. Outros
capítulos e seções do mesmo livro já
convertidos são outros títulos/fontes. (Um
primeiro substituto, Foreword, p. xi, foi
abandonado porque outro conversor da mesma
sequência 457 renomeou a pasta dele para
`postscript` primeiro.)

Nenhuma ROM, código, arte, listagem ou texto
foi copiado: a mecânica foi recriada a partir
do título e da descrição pública (sumário do
livro), com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 situações**,
  em ciclo, com o cartão no quadro (linhas
  10–40): a página da **nota final** (197);
  a página do **índice** (199); o número de
  **capítulos** (18); o número de **autores**
  (2); o ano da edição **Bantam** (1983,
  cartão 83); a página do **apêndice** (183);
  e o romano **XI** da página do prefácio
  (11).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e
  distratores vizinhos; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida, e a mensagem mostra o número certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas situações do ano e do romano XI. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A nota original é texto de encerramento;
  virou partida solo curta: quiz de 4 cartões
  sobre sete números do livro que ela fecha
  (páginas, autores, ano e capítulos do
  sumário público), com distratores, níveis,
  tempo, vidas, cota, pontos e bônus do padrão
  da frente. Da nota vêm o tema e a página
  197, entre apêndice e índice.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/postscript.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `postscript.wav` / `.cas` | `postscript-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `postscript-mono.wav` / `.cas` | `postscript-mono-basic.wav` / `.cas` |
| SG6 em blocos | `postscript-sg6.wav` / `.cas` | `postscript-sg6-basic.wav` / `.cas` |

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
| `postscript` | `$319E` |
| `postscript-basic` | `$337C` |
| `postscript-mono` | `$31C1` |
| `postscript-mono-basic` | `$339F` |
| `postscript-sg6` | `$3342` |
| `postscript-sg6-basic` | `$3520` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a situação, recalcula o número
  certo, confere distratores distintos e na
  faixa, move o cursor 2×2 nos quatro sentidos,
  confirma o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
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
