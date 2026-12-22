# Universal Patterner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 320 da frente ZX 81 - MC 1000. Um desenho
simétrico nasce de dois números — o número do desenho
e o comprimento da corda. Memorize os dois, depois
recorde-os ajustando os mostradores até o desenho
voltar, antes que o tempo e as tentativas acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Thief and
the Innkeeper”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Universal Patterner**, de **W. S. Hearn**;
- revista ***Sinclair Programs***, nº 1, edição de
  **maio/junho de 1982**, página **13**;
- o corpo da edição confere a mecânica: programa para
  usuários de **ZX-81 com 16K** que produz desenhos ao
  acaso; o autor afirma que mais de **dois milhões de
  desenhos** podem ser impressos na tela; cada desenho
  tem **número e comprimento da corda impressos
  embaixo**, para poder ser **recordado e ajustado**
  com esses números — respondendo N à pergunta do
  desenho aleatório e digitando os números.

Anti-duplicado: slug `universal-patterner`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres. *Pattern I* e *Pattern II* (Home
Computing Weekly nº 2, 1983) e *Pattern Makers*
(livro de Tim Hartnell, 1981) são outros programas,
de outras fontes, já convertidos. A pasta reservada
`cogitado-thief-innkeeper/` foi renomeada para
`universal-patterner/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 desenhos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **Fase de vista:** o desenho simétrico de **16×8**
  aparece com **N** (número) e **C** (comprimento da
  corda) impressos na linha de informação, como no
  original — memorize os dois números. A vista dura
  **6/5/4 segundos** conforme o nível.
- Depois o desenho some e os mostradores começam em
  **N0 C2**: **O/P** ajusta o número, **A/Z** ajusta
  a corda e **M** (ou fogo) confirma. O desenho do
  mostrador é redesenhado a cada ajuste, como ao
  digitar os números no original. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Confirmar com número e corda certos fecha o
  desenho: **100 pontos**, mais **2 por segundo**
  restante, **25 por tentativa** restante e até 30
  pelo número de ajustes poupados.
- Confirmar errado gasta uma das **3 tentativas** e
  dá a dica (**N MAIOR/MENOR/CERTO**, **C
  MAIOR/MENOR/CERTA**). Gastar as 3 tentativas ou
  deixar o tempo acabar custa uma vida e revela o
  desenho certo com os números dele.
- **Níveis (A):** fácil N0–15, C2–5, tempo 60 s;
  normal N0–31, C2–7, tempo 45 s; difícil N0–63,
  C2–9, tempo 30 s.
- **Cota:** 6 desenhos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, desenhos/cota e vidas; as
  linhas de informação mostram número, corda e tempo
  (`N5 C4 T60`) e tentativas/ajustes (`TENT 3
  AJUST 6`).

## Adaptações declaradas

- O gerador de desenhos do original virou **jogo de
  memória solo**: vista cronometrada do desenho com
  N e C, mostradores para recordar os dois números,
  dicas de maior/menor, tentativas, tempo, níveis,
  vidas, cota, pontos e bônus — acréscimos do padrão
  da frente. Do original vêm o desenho ao acaso
  gerado pelo número e pelo comprimento da corda, os
  dois números impressos junto ao desenho e a
  recordação/ajuste digitando esses números.
- O desenho é simétrico nos dois eixos (16×8, com
  blocos, losangos e cruzes) e cada par número+corda
  gera um desenho próprio na faixa do nível.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/universal-patterner.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `universal-patterner.wav` / `universal-patterner.cas` | `universal-patterner-basic.wav` / `universal-patterner-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `universal-patterner-mono.wav` / `universal-patterner-mono.cas` | `universal-patterner-mono-basic.wav` / `universal-patterner-mono-basic.cas` |
| SG6 em blocos | `universal-patterner-sg6.wav` / `universal-patterner-sg6.cas` | `universal-patterner-sg6-basic.wav` / `universal-patterner-sg6-basic.cas` |

Na CG6, fundo azul, blocos e textos de destaque
vermelhos, losangos, moldura e textos amarelos,
cruzes verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da
  cena 20×10 são redesenhadas, e a grade só é
  reconstruída quando número, corda ou fase mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `universal-patterner` | `$31F8` |
| `universal-patterner-basic` | `$33D6` |
| `universal-patterner-mono` | `$31D7` |
| `universal-patterner-mono-basic` | `$33B5` |
| `universal-patterner-sg6` | `$3278` |
| `universal-patterner-sg6-basic` | `$3456` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que memoriza número e corda, erra três vezes com
  dicas, recorda os mostradores e fecha a cota de 6
  desenhos pelo teclado (com vida extra na metade) e
  um desenho pelo joystick 1, além de simetria do
  desenho, tempo esgotado, pausa, cota 10, nível
  difícil e derrota por tentativas:
  - CG6: **112/112**;
  - RG6: **113/113** (checagem extra preto sobre
    branco);
  - SG6: **112/112**.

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
