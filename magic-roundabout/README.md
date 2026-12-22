# Magic Roundabout — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 394 da frente ZX 81 - MC 1000. A vassoura do
aprendiz de feiticeiro enche o tanque viagem a viagem:
some baldes a W até bater a meta exata, sem derramar
nem uma gota.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hosier and
the Rat”** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Magic Roundabout**, capítulo 12 de **Robin Norman**,
  em ***ZX81 BASIC Book*** (Newnes, 1982), páginas
  **36–39**;
- o corpo da edição confere a mecânica: a vassoura
  enche um tanque de **150 galões**, **4 galões por
  viagem**, em laço com SCROLL imprimindo o total W,
  até o teste `IF W<150` parar o laço — com
  derramamento de 2 galões, pois 150 não é múltiplo
  de 4 e o total salta para 152.

Anti-duplicado: slug `magic-roundabout`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
de grafia com e sem hífen e tudo junto — livres.
Candidatos descartados: Arrays e Simple Decision Makers
(reivindicados por irmãs da mesma sequência 394), Number
Crunching (capítulo já coberto por Maths Demonstration e
Number Juggle), Moon Lander, Number Guess e Bio-Rhythms
(variantes já convertidas: Moonlander, Guess the Number
e Biorhythms). A pasta reservada `cogitado-hosier-rat/`
foi renomeada para `magic-roundabout/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 tanques), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada tanque pede uma **meta exata de 120 a 180
  galões**. **O/P** (ou **A/Z**) troca o balde entre
  **3, 4, 5, 7, 10 e 15 galões** — o de 4 é o balde
  original do livro — e **M** (ou fogo) faz a viagem,
  somando o balde a **W**. No joystick 1, as direções
  trocam o balde e o fogo faz a viagem.
- Bater a meta **exata** fecha o tanque (+100, mais 5
  por segundo restante e 10 por tanque da sequência;
  cada viagem vale 5 pontos). **Passar da meta
  derrama** e custa uma vida, como o tempo esgotado.
  O nível muda o tempo por tanque: 60/45/30 segundos,
  caindo 2 segundos a cada tanque fechado.
- **Cota:** 4 tanques (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, tanques/cota e vidas; as
  linhas de informação mostram tanque, tempo e viagens,
  a meta, o W atual e o balde escolhido, e a mensagem
  diz quantos galões faltam.

## Adaptações declaradas

- O tanque único de 150 galões do original virou metas
  sorteadas de 120 a 180 galões por tanque, e o balde
  fixo de 4 galões ganhou companheiros de 3, 5, 7, 10 e
  15 para a meta exata ser alcançável — no original o
  derramamento de 2 galões era inevitável. Derramar,
  tempo, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm a vassoura, o tanque, os
  150 galões do título, o balde de 4, o total W somado
  viagem a viagem e o derramamento ao passar da meta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/magic-roundabout.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `magic-roundabout.wav` / `magic-roundabout.cas` | `magic-roundabout-basic.wav` / `magic-roundabout-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `magic-roundabout-mono.wav` / `magic-roundabout-mono.cas` | `magic-roundabout-mono-basic.wav` / `magic-roundabout-mono-basic.cas` |
| SG6 em blocos | `magic-roundabout-sg6.wav` / `magic-roundabout-sg6.cas` | `magic-roundabout-sg6-basic.wav` / `magic-roundabout-sg6-basic.cas` |

Na CG6, fundo azul, tanque e textos amarelos, água
verde, vassoura e balde vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o tanque, o nível da água e as
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `magic-roundabout` | `$2ABA` |
| `magic-roundabout-basic` | `$2C98` |
| `magic-roundabout-mono` | `$2ADD` |
| `magic-roundabout-mono-basic` | `$2CBB` |
| `magic-roundabout-sg6` | `$2B81` |
| `magic-roundabout-sg6-basic` | `$2D5F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê meta, W e balde, escolhe o maior balde que não
  inviabiliza a meta exata e viaja até fechar o tanque
  — cumpre a cota de 4 tanques pelo teclado e um tanque
  pelo joystick 1, além de troca de balde O/P, viagem de
  4 galões, pausa, cota 7 e derrota derramando:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
