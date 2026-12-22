# Cover the Box — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 418 da frente ZX 81 - MC 1000. A caixa
tem os números de 1 a 9 e dois dados decidem o
que cobrir: dados 3 e 5 somam quanto, e cobrir
7 com 1 e mais quanto? O jogador escolhe a
resposta certa entre quatro cartões, antes que
o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Elves Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Cover the Box**, de **John Ellis**, type-in
  ZX81 em **Sinclair Programs**, **julho/agosto
  de 1982**, páginas **42–43**;
- o corpo da edição foi conferido: a descrição
  diz que o jogo toma um pouco menos de 3K de
  memória no ZX-81 e é baseado no antigo jogo
  francês Shut the Box — eliminar os números de
  1 a 9 com o total de dois dados, cobrindo
  qualquer combinação que some o total (3 e 5,
  por exemplo, cobrem combinações que somam 8),
  sem eliminar número duas vezes.

Anti-duplicado: slug `cover-the-box`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Nota:
um primeiro substituto cogitado por este
conversor, `playing-games-with-a-microcomputer`,
surgiu como pasta de outro conversor da mesma
sequência e foi abandonado, conforme a regra; a
pasta reservada tinha sido renomeada para esse
slug e a conversão seguiu nesta pasta nova,
`cover-the-box/`, só após confirmar que o
destino estava livre.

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
  10–40): dados 3 e 5 somam `OITO`, os números
  da caixa vão de 1 até `NOVE`, joga-se com
  `DOIS` dados, o menor número é `UM`, o maior
  é `NOVE`, cobrir 7 com 1 e mais `SEIS` e dois
  dados somam no máximo `DOZE`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores entre os próprios números da
  caixa e dos dados; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra
  a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do maior número e do
  máximo dos dados. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o Shut the Box completo, com
  lançamentos e eliminação dos números 1–9;
  virou partida solo curta: quiz de 4 cartões
  sobre a caixa e os dados, 7 perguntas girando,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o tema — a caixa de
  1 a 9, os dois dados e cobrir combinações que
  somam o total — e os exemplos da descrição
  (3+5 e cobrir 7).
- As respostas foram abreviadas para caber no
  quadro e nos cartões (`OITO`, `NOVE`, `DOIS`,
  `UM`, `SEIS`, `DOZE`).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cover-the-box.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cover-the-box.wav` / `.cas` | `cover-the-box-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cover-the-box-mono.wav` / `.cas` | `cover-the-box-mono-basic.wav` / `.cas` |
| SG6 em blocos | `cover-the-box-sg6.wav` / `.cas` | `cover-the-box-sg6-basic.wav` / `.cas` |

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
| `cover-the-box` | `$2FC1` |
| `cover-the-box-basic` | `$319F` |
| `cover-the-box-mono` | `$2FE4` |
| `cover-the-box-mono-basic` | `$31C2` |
| `cover-the-box-sg6` | `$3165` |
| `cover-the-box-sg6-basic` | `$3343` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é a resposta da caixa, move
  o cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e um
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
