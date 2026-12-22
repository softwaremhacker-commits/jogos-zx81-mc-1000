# When the Computer Gets Full — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 449 da frente ZX 81 - MC 1000.
Quando o computador enche: o ZX81 de 1K
fica sem memória, o relatório de erro 4
aparece, o arquivo de tela cresce com cada
PRINT e a cura é apagar linhas ou encaixar
o RAM pack de 16K. O jogador faz as contas
da memória e escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Publishers Apprentice and the Rat”** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **When the Computer Gets Full**, capítulo
  **23**, página **147**, de **ZX81 BASIC
  Programming**, de **Steven Vickers**
  (Sinclair Research, 2ª edição, **1981**);
- é o capítulo da memória que enche: o sinal
  usual é o relatório de erro 4, o arquivo de
  tela só ocupa o que já foi impresso (linhas
  de até 32 caracteres), listagens começam a
  sumir e o RAM pack de 16K dá dezesseis
  vezes a memória do ZX81 sem expansão — não
  type-in só de Spectrum nem de ZX80.

Anti-duplicado: slug
`when-the-computer-gets-full`, título e fonte
livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen — livres (calculator-emulator,
bill-calculator e area-calculator são outros
títulos e outras fontes; os capítulos 1, 2, 3
e 24 do mesmo manual já foram convertidos
com outros slugs). A pasta reservada
`cogitado-publishers-apprentice-rat/` foi
renomeada para `when-the-computer-gets-full/`
só após confirmar que o destino não existia.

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
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40), no estilo de
  listagem BASIC: programa mais tela em KB;
  linhas vezes caracteres (células do arquivo
  de tela); KB por pacote; RAM livre (total
  menos uso); RAM pack de quantos KB vale
  quantas vezes a base de 1K; elementos de
  DIM A mais DIM B; e o quadro A por A.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do RAM pack e do
  quadro. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina o que acontece
  quando a memória do ZX81 enche; virou partida
  solo curta: quiz de 4 cartões de contas de
  memória (KB de programa e tela, células,
  pacotes, RAM livre, RAM pack sobre a base
  de 1K, DIM e quadro), 7 perguntas girando
  com valores sorteados — contas abstratas de
  KB, nem sempre nos tamanhos reais de 1K/16K
  —, distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do capítulo vêm o tema, o erro 4, o
  arquivo de tela e o RAM pack de 16K.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/when-the-computer-gets-full.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `when-the-computer-gets-full.wav` / `.cas` | `when-the-computer-gets-full-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `when-the-computer-gets-full-mono.wav` / `.cas` | `when-the-computer-gets-full-mono-basic.wav` / `.cas` |
| SG6 em blocos | `when-the-computer-gets-full-sg6.wav` / `.cas` | `when-the-computer-gets-full-sg6-basic.wav` / `.cas` |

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
| `when-the-computer-gets-full` | `$34FB` |
| `when-the-computer-gets-full-basic` | `$36D9` |
| `when-the-computer-gets-full-mono` | `$351E` |
| `when-the-computer-gets-full-mono-basic` | `$36FC` |
| `when-the-computer-gets-full-sg6` | `$369F` |
| `when-the-computer-gets-full-sg6-basic` | `$387D` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa da conta, confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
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
