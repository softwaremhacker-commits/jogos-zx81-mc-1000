# Change Speed, Stop and Pause — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 395 da frente ZX 81 - MC 1000. O contador da
pausa anda em **SLOW** ou **FAST** — e o **STOP** tem de
cair dentro da margem da meta `PAUSE S*50`.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Watchmaker
and the Rat”** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Change Speed, Stop and Pause**, capítulo 19 de
  **Robin Norman**, em ***ZX81 BASIC Book*** (Newnes,
  1982), páginas **60–65**;
- o corpo da edição confere a mecânica: **FAST** roda
  quatro vezes a velocidade do **SLOW** (40 raízes
  cúbicas em FAST, `STOP`, e `CONT` repete em SLOW), a
  cultura de bactérias dobra a cada meia hora com
  `INPUT` para seguir, o desvio YES/NO e o
  `PAUSE S*50` — 50 quadros de TV por segundo, com
  qualquer tecla interrompendo a pausa.

Anti-duplicado: slug `change-speed-stop-and-pause`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia sem
hífen, com espaço e tudo junto — livres. Candidatos
descartados: *Stopwatch* (Sinclair Programs,
maio/junho de 1982, p. 32, é programa de ZX80 no corpo
da edição) e *Clock*, *Digital Clock* e *Chess Clock*
(já convertidos). A pasta reservada
`cogitado-watchmaker-rat/` foi renomeada para
`change-speed-stop-and-pause/` só após confirmar que o
destino não existia; as irmãs da sequência 395
(cogitados The Perfumer, The Tobacconist e The
Jeweller and the Rat) não colidem com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 pausas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada pede uma pausa de **S segundos** (S de 2
  a 5): a meta é **S×50 quadros** (100 a 250). O
  contador começa em **SLOW** (×1 por quadro).
  **O/A** volta ao SLOW, **P/Z** põe em **FAST** (×4,
  a razão do livro) e **M** (ou fogo) dá o **STOP**.
  No joystick 1, esquerda/cima é SLOW, direita/baixo
  é FAST e o fogo é o STOP.
- Parar **dentro da margem** do nível (12/8/4 quadros)
  acerta: 100 pontos, mais 5 por quadro de folga na
  margem, 1 por quadro rodado em FAST (até 60), 10 por
  pausa da sequência e 50 se parar **exato** na meta.
  Parar **cedo demais** ou deixar **passar** da margem
  custa uma vida. As bactérias da cultura dobram na
  tela a cada 50 quadros contados.
- **Cota:** 6 pausas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, pausas/cota e vidas; as
  linhas de informação mostram rodada, S e margem, a
  meta em quadros, o contador e o modo atual.

## Adaptações declaradas

- Os exemplos soltos do capítulo (FAST/SLOW, bactérias,
  YES/NO, PAUSE) viraram partida: meta `S*50` sorteada
  por rodada, contador ×1/×4, margem por nível, bônus
  de precisão e de quadros em FAST, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm a razão
  FAST = 4× SLOW, o `PAUSE S*50` com 50 quadros por
  segundo, a interrupção da pausa por tecla (o STOP
  cedo) e as bactérias dobrando.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/change-speed-stop-and-pause.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `change-speed-stop-and-pause.wav` / `change-speed-stop-and-pause.cas` | `change-speed-stop-and-pause-basic.wav` / `change-speed-stop-and-pause-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `change-speed-stop-and-pause-mono.wav` / `change-speed-stop-and-pause-mono.cas` | `change-speed-stop-and-pause-mono-basic.wav` / `change-speed-stop-and-pause-mono-basic.cas` |
| SG6 em blocos | `change-speed-stop-and-pause-sg6.wav` / `change-speed-stop-and-pause-sg6.cas` | `change-speed-stop-and-pause-sg6-basic.wav` / `change-speed-stop-and-pause-sg6-basic.cas` |

Na CG6, fundo azul, relógio e textos amarelos, trilho
da pausa com enchimento verde, ponteiros, bactérias e
lâmpada do FAST vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e
  IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o enchimento do trilho, as
  bactérias e as linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `change-speed-stop-and-pause` | `$2C48` |
| `change-speed-stop-and-pause-basic` | `$2E26` |
| `change-speed-stop-and-pause-mono` | `$2C6F` |
| `change-speed-stop-and-pause-mono-basic` | `$2E4D` |
| `change-speed-stop-and-pause-sg6` | `$2D92` |
| `change-speed-stop-and-pause-sg6-basic` | `$2F70` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê meta, contador e margem, acelera em FAST longe da
  meta, volta ao SLOW para o ajuste fino e dá o STOP
  dentro da margem — cumpre a cota de 6 pausas pelo
  teclado e uma pausa pelo joystick 1, além de troca
  SLOW/FAST O/P, passar da margem custando vida,
  pausa, cota 10 e derrota parando cedo:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
