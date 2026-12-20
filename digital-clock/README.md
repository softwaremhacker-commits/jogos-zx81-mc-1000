# Digital Clock — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 288 da frente ZX 81 - MC 1000. O relógio digital
corre acelerado e o alarme está marcado: calibre o ritmo do
tick e toque o alarme na hora certa, nem cedo nem tarde
demais.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Frogs and the
Well”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Digital Clock**, programa **ZX81 1K** de ***The ZX81
  Pocket Book***, de **Trevor Toms**, Phipps Associates,
  **1981**, página **59** (nome de fita “CLOCK”);
- o corpo da edição confere a mecânica: um relógio digital
  que mostra a hora continuamente, atualizando a cada tick
  de 5,12 segundos, com o tamanho do tick ajustável pelo
  usuário para calibrar o ritmo do relógio.

Anti-duplicado: slug `digital-clock`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-frogs-and-the-well/` foi renomeada para
`digital-clock/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 alarmes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada sorteia uma hora de partida e um **alarme**
  14–25 segundos depois. O relógio corre acelerado: um
  segundo do mostrador passa a cada **8/6/4 quadros**
  conforme o nível, e a barra amarela embaixo esvazia até a
  hora do alarme.
- **O/P** (ou **A/Z**) calibra o ritmo do tick em cinco
  passos, do lento ao rápido — como o ajuste do tick no
  original. Ritmo rápido rende mais pontos; ritmo lento dá
  mais tempo para reagir. No joystick 1, as direções fazem o
  mesmo.
- **M** (ou fogo) toca o alarme. Acertar dentro da margem do
  nível (**4/3/2 segundos**) vale 50 pontos, mais 15 por
  segundo de folga dentro da margem e bônus pelo ritmo
  rápido. Tocar cedo ou tarde demais — ou deixar o alarme
  passar — custa uma vida.
- **Cota:** 6 alarmes (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, alarmes/cota e vidas; as linhas de
  informação mostram a hora do alarme e a hora atual do
  relógio, e a cena traz o despertador com sinos, ponteiro
  dos segundos, pêndulo, medidor de calibração e a barra de
  espera.

## Adaptações declaradas

- O original é um relógio de verdade, sem jogo: o alarme
  sorteado, a margem por nível, a calibração em cinco passos
  durante a rodada, a barra de espera, os pontos, as vidas, a
  cota de 6/10 alarmes e os bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm o relógio
  digital que mostra a hora a cada tick e o tamanho do tick
  ajustável para calibrar o ritmo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/digital-clock.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `digital-clock.wav` / `digital-clock.cas` | `digital-clock-basic.wav` / `digital-clock-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `digital-clock-mono.wav` / `digital-clock-mono.cas` | `digital-clock-mono-basic.wav` / `digital-clock-mono-basic.cas` |
| SG6 em blocos | `digital-clock-sg6.wav` / `digital-clock-sg6.cas` | `digital-clock-sg6-basic.wav` / `digital-clock-sg6-basic.cas` |

Na CG6, fundo azul, corpo do despertador vermelho, sinos,
ponteiro, marcas e barra amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `digital-clock` | `$311E` |
| `digital-clock-basic` | `$32FC` |
| `digital-clock-mono` | `$30BE` |
| `digital-clock-mono-basic` | `$329C` |
| `digital-clock-sg6` | `$30C2` |
| `digital-clock-sg6-basic` | `$32A0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  hora, o alarme e a espera, calibra o ritmo para lento e
  rápido e toca o alarme na hora — fecha a cota de 6 alarmes
  pelo teclado e um alarme pelo joystick 1, além de pausa,
  cota 10 e derrota tocando cedo demais:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
