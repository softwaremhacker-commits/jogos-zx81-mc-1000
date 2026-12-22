# Bumper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 345 da frente ZX 81 - MC 1000. Carrinhos
bate-bate numa arena com postes: acelere com o turbo e
bata no carrinho rival antes que ele bata em você e o
relógio acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and the
Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Bumper**, type-in **ZX81 1K** de **Luuk Hilhorst**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1984**, página **101**, na seção
  **The 1K Corral**;
- o sumário da edição confirma a seção como software para
  o ZX81 sem expansão (“more software to squeeze into your
  unexpanded ZX81”), e o índice de type-ins da revista
  classifica Bumper como jogo ZX81 em BASIC, de Luuk
  Hilhorst, nessa edição e página. Não confundir com
  **Bumper 7** (Axis Software, 1981), já convertido em
  outra sequência: é outro jogo.

Anti-duplicado: slug `bumper`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (só existe
`bumper-7`, jogo distinto). A pasta reservada
`cogitado-cat-horse/` foi renomeada para `bumper/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 batidas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** dirige o carrinho amarelo na arena de 20×10
  entre os postes vermelhos, que bloqueiam a passagem.
  **M segurado** (ou fogo segurado) é o **turbo**: anda
  mais rápido e gasta o medidor de turbo (0 a 10), que
  recarrega devagar com o botão solto.
- **Bater no rival com o turbo ligado** conta uma batida:
  +100 pontos, +2 segundos no relógio e o rival reaparece
  atordoado do outro lado da arena. Sem turbo, encostar
  no rival só rebate — não conta. Se o rival encosta em
  você sem o seu turbo ligado, você perde 1 de **energia**
  (são 3 por vida) e os dois se separam.
- A **estrela** vale +50 pontos, +3 segundos e enche o
  medidor de turbo.
- O **relógio** é de 60/45/30 segundos por vida conforme
  o nível; o rival persegue mais rápido nos níveis altos.
  Energia zerada ou relógio esgotado custa uma vida; as
  batidas já feitas ficam.
- **Cota:** 8 batidas (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300, mais 100 por vida restante e 10 por
  segundo que sobrou no relógio.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, batidas/cota e vidas; as linhas
  de informação mostram batidas e tempo (`BAT 2/8 TEMPO
  62`) e energia e turbo (`ENERG 3 TURBO 7`).

## Adaptações declaradas

- Do type-in original vem o título e a ideia do bate-bate
  em 1K; a arena de 20×10 com postes, o turbo com medidor,
  o rival que persegue e tira energia, a estrela que
  recarrega turbo e relógio, a cota de 8/12 batidas, os
  níveis, as vidas, os pontos e os bônus são acréscimos do
  padrão da frente para partida solo curta, recriados sem
  copiar a listagem.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/bumper.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bumper.wav` / `bumper.cas` | `bumper-basic.wav` / `bumper-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bumper-mono.wav` / `bumper-mono.cas` | `bumper-mono-basic.wav` / `bumper-mono-basic.cas` |
| SG6 em blocos | `bumper-sg6.wav` / `bumper-sg6.cas` | `bumper-sg6-basic.wav` / `bumper-sg6-basic.cas` |

Na CG6, arena azul, carrinho do jogador e estrela
amarelos, rival verde (vermelho quando atordoado), postes
vermelhos e faixas verdes. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bumper` | `$32D6` |
| `bumper-basic` | `$34B4` |
| `bumper-mono` | `$3287` |
| `bumper-mono-basic` | `$3465` |
| `bumper-sg6` | `$3288` |
| `bumper-sg6-basic` | `$3466` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  navega pela arena desviando dos postes (busca em
  largura), coleta a estrela, bate no rival com turbo até
  fechar a cota de 8 pelo teclado e dá uma batida pelo
  joystick 1, além de pausa, cota 12 e derrota por energia
  zerada:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
