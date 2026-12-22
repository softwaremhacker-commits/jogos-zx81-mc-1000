# Missile Launcher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 461 da frente ZX 81 - MC 1000. O lançador anda na
base e lança mísseis contra o alien que cruza o céu e desce
uma fileira a cada batida na parede: acerte antes que ele
pouse.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Teamsters
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — nenhum jogo
com esse título foi localizado. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Missile Launcher**, de **Timothy Parnell**, type-in para
  o **ZX81 sem expansão**;
- revista ***ZX Computing***, edição de **abril/maio de
  1983**, página **92**, seção *On Target*;
- o corpo da edição confere: são dois programas para o ZX81
  sem expansão, com entrada de dificuldade, o lançador de
  míssil, o alien que pousa e o acerto contado em tiros
  (“you hit the alien in … shots”).

Anti-duplicado: slug `missile-launcher`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Missile**,
**Missile Command**, **Robot Missile** e **Ground to Air
Missile**, já convertidos, são outros jogos. Candidatos
descartados: Tourist Trap (o corpo da edição de verão de
1982 prova que é programa de ZX80, apesar do sumário) e
Micromouse (já convertido como Micro-Mouse, sequência 298).
A pasta reservada `cogitado-teamsters-apprentice-rat/` foi
renomeada para `missile-launcher/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 aliens), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o lançador na base e **M** lança o míssil
  (um por vez). No joystick 1, esquerda/direita movem e o
  fogo lança. **Q** é inerte no teclado, pois é o “baixo” do
  joystick 1.
- O **alien** cruza o céu e **desce uma fileira** a cada
  batida na parede lateral. Se ele **pousar**, custa uma
  vida. Preveja a coluna dele quando o míssil chegar à
  fileira — o míssil leva tempo para subir.
- Alien comum vale **100** pontos; a cada quatro aliens vem
  um **rápido** (amarelo na CG6), que anda mais depressa e
  vale **150**. Errar conta como erro no placar final.
- **Cota:** 6 aliens (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- O nível **A** muda a velocidade do alien (a dificuldade do
  original), que também acelera um pouco a cada três
  acertos.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, aliens/cota, tiros e vidas.

## Adaptações declaradas

- Do original vêm o lançador de míssil, o alien que desce e
  pousa, a entrada de dificuldade e o acerto contado em
  tiros. O movimento em zigue-zague com descida nas paredes,
  o alien rápido a cada quatro, os pontos, a cota de 6/10,
  as 3 vidas, a vida extra na metade da cota, o bônus e os
  níveis são acréscimos do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/missile-launcher.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `missile-launcher.wav` / `missile-launcher.cas` | `missile-launcher-basic.wav` / `missile-launcher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `missile-launcher-mono.wav` / `missile-launcher-mono.cas` | `missile-launcher-mono-basic.wav` / `missile-launcher-mono-basic.cas` |
| SG6 em blocos | `missile-launcher-sg6.wav` / `missile-launcher-sg6.cas` | `missile-launcher-sg6-basic.wav` / `missile-launcher-sg6-basic.cas` |

Na CG6, céu azul, alien e paredes vermelhos, lançador,
míssil, estrelas e textos amarelos, solo verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 16×11
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `missile-launcher` | `$2740` |
| `missile-launcher-basic` | `$291E` |
| `missile-launcher-mono` | `$275F` |
| `missile-launcher-mono-basic` | `$293D` |
| `missile-launcher-sg6` | `$2760` |
| `missile-launcher-sg6-basic` | `$293E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que prevê
  a coluna do alien quando o míssil chegar à fileira dele e
  fecha a cota de 6 pelo teclado e abate um alien pelo
  joystick 1, além de opções A/B, ajuda, Q inerte, parede,
  lançamento, vida extra na metade da cota, bônus, derrota
  por três pousos, pausa, recomeçar e cota 10:
  - CG6: **61/61**;
  - RG6: **62/62** (checagem extra preto sobre branco);
  - SG6: **61/61**.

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
- Pasta completa com 40 itens.
