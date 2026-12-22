# Staff: Teacher and Tester — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 441 da frente ZX 81 - MC 1000.
Educação musical: uma nota sorteada na pauta
em clave de sol, e o jogador escolhe o nome
certo entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Keepers Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Staff: Teacher and Tester**, type-in
  TS1000/ZX81 de **Aker** (Zardetto Aker) na
  revista **SYNC**, vol. 3, nº 6,
  novembro/dezembro de **1983**, páginas
  **38–41**;
- no sumário, “Staff learning in music
  education”; catalogado no Timex/Sinclair
  Computers — não é programa só de Spectrum
  nem de ZX80. A descrição pública diz: nota
  na pauta em clave de sol, da linha
  suplementar abaixo à de cima, para nomear
  a nota; no original, 20 notas sorteadas e
  3 tentativas por nota, com modo professor
  e variante em clave de fá.

Anti-duplicado: slug `staff-teacher-and-tester`,
título e fonte revista+edição+páginas foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (SYNC v3n6
pp. 38–41 sem uso anterior; Wind Chimes, da
mesma edição, pp. 32–36, é outro título).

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
- Cada rodada sorteia uma das **13 posições**
  da pauta, do DO central (linha suplementar
  abaixo) ao LA agudo (linha suplementar
  acima), marcada com `O` nas linhas da pauta;
  a dica diz se a nota é grave ou média.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com nomes de nota (DO RE MI FA SOL
  LA SI) embaralhados e distratores vizinhos;
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a nota certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas notas médias e nas mais agudas.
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

- O programa original é de educação musical:
  modo teste com 20 notas sorteadas, 3
  tentativas por nota e resposta digitada,
  modo professor em ordem e variante em clave
  de fá, com som opcional pelo ZON X-81.
  Virou partida solo curta: quiz de 4 cartões
  com o nome da nota, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm a pauta
  em clave de sol, a faixa de notas da linha
  suplementar abaixo à de cima e o objetivo
  de nomear a nota.
- A pauta é desenhada com linhas e a nota
  marcada com `O`; a fileira e a coluna do
  marcador variam com a posição sorteada.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/staff-teacher-and-tester.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `staff-teacher-and-tester.wav` / `.cas` | `staff-teacher-and-tester-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `staff-teacher-and-tester-mono.wav` / `.cas` | `staff-teacher-and-tester-mono-basic.wav` / `.cas` |
| SG6 em blocos | `staff-teacher-and-tester-sg6.wav` / `.cas` | `staff-teacher-and-tester-sg6-basic.wav` / `.cas` |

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
| `staff-teacher-and-tester` | `$3101` |
| `staff-teacher-and-tester-basic` | `$32DF` |
| `staff-teacher-and-tester-mono` | `$3124` |
| `staff-teacher-and-tester-mono-basic` | `$3302` |
| `staff-teacher-and-tester-sg6` | `$32A5` |
| `staff-teacher-and-tester-sg6-basic` | `$3483` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a posição da nota na pauta,
  recalcula o nome certo, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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
