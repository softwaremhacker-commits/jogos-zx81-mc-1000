# Shooter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 332 da frente ZX 81 - MC 1000. O alvo aparece
à direita da tela e a seta varre as fileiras à esquerda:
atire quando a seta estiver na mesma fileira do alvo.
São dez tiros por rodada — bata a meta de acertos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goose and
the Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Shooter**, de **John Wilson**, type-in ZX81 16K na
  revista ***ZX Computing***, **outubro/novembro de
  1983**, página **105**;
- o corpo da edição confere a mecânica: o alvo aparece
  à direita da tela e uma coluna de setas à esquerda;
  quando a seta está na mesma fileira do alvo, aperta-se
  a tecla de tiro; são dez tentativas, com o placar de
  acertos em dez ao final.

Anti-duplicado: slug `shooter`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Stopwatch, de Sinclair Programs de
maio/junho de 1982 (no corpo da edição é ZX80), Space
Shootdown e Sharp/Star Shooter (já convertidos) e Crazy
Ballooning (colide com Crazy Balloon, já convertido). A
pasta reservada `cogitado-goose-snake/` foi renomeada
para `shooter/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas vencidas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe
  o controle, sem misturar.
- A seta varre sozinha as **10 fileiras** do campo, de
  cima para baixo em ciclo, e o alvo fica à direita, em
  fileira sorteada a cada tiro. **M** (ou o fogo do
  joystick 1) atira a flecha, que voa para a direita na
  fileira em que a seta estava.
- Cada rodada tem **10 tiros**, como no original. A meta
  é de **5 acertos no fácil, 6 no normal e 7 no
  difícil**; a varredura da seta acelera com o nível.
- Se a seta completar **3 varreduras** sem atirar, o tiro
  conta como erro.
- Acerto vale **100 pontos mais 25 por nível acima do
  fácil**, com **+25** se sair já na primeira varredura;
  vencer a rodada vale **200 mais 50 por acerto acima da
  meta**. São 3 vidas; na metade da cota ganha-se uma
  vida extra, e rodada sem bater a meta custa uma vida.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; as
  linhas de informação mostram tiro e meta
  (`TIRO5/10 META5`) e acertos e tiros restantes
  (`OK 2 RESTAM5`).

## Adaptações declaradas

- Do original vêm o alvo à direita, a coluna de setas à
  esquerda varrendo as fileiras, o tiro no alinhamento e
  os dez tiros com placar de acertos.
- Acréscimos do padrão da frente para partida solo
  curta: campo de 20×10 com 10 fileiras, alvo novo
  sorteado a cada tiro, flecha visível em voo, limite de
  3 varreduras por tiro, nível com velocidade e meta
  5/6/7, cota de 2/3 rodadas vencidas, vidas, vida extra
  na metade da cota, pontos por acerto e bônus de rodada
  e de cota.
- Controles do MC-1000 (M ou fogo do joystick 1 para
  atirar; a seta anda sozinha, como no original).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/shooter.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `shooter.wav` / `shooter.cas` | `shooter-basic.wav` / `shooter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `shooter-mono.wav` / `shooter-mono.cas` | `shooter-mono-basic.wav` / `shooter-mono-basic.cas` |
| SG6 em blocos | `shooter-sg6.wav` / `shooter-sg6.cas` | `shooter-sg6-basic.wav` / `shooter-sg6-basic.cas` |

Na CG6, campo azul, seta amarela, alvo e flecha
vermelhos, rastro verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `shooter` | `$2F8B` |
| `shooter-basic` | `$3169` |
| `shooter-mono` | `$2F2E` |
| `shooter-mono-basic` | `$310C` |
| `shooter-sg6` | `$2F39` |
| `shooter-sg6-basic` | `$3117` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  só atira quando a seta alinha com a fileira do alvo —
  fecha a cota de 2 rodadas pelo teclado e uma rodada
  pelo joystick 1, além de erro, acerto, tiro perdido por
  tempo, pausa, cota 3 e derrota por rodadas sem meta:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
