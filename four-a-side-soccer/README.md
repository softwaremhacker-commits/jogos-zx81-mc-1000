# Four-a-Side Soccer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 627 da frente ZX 81 - MC 1000. Futebol de quatro
contra quatro visto de cima: conduza a bola pelo campo,
desvie dos defensores, engane o goleiro e faça os gols da
partida antes que o relógio acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Platteville Men /
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Four-a-Side Soccer**, type-in **ZX81**;
- revista ***Computer and Video Games***, edição **n. 13,
  novembro de 1982**, página **61**;
- o sumário da edição anuncia o jogo para o ZX81 (“Come on
  you Reds. Take your team through to a final in the ZX81
  championships” — leve seu time até a final do campeonato
  do ZX81), e o índice de type-ins da revista confirma a
  plataforma ZX81, número e página.

Anti-duplicado: slug `four-a-side-soccer`, título, variantes
`4-a-side-soccer`/`fouraside-soccer` e fonte
revista+edição+página foram conferidos em `CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo 627/628 — livres.
O *Soccer* já convertido (Meow Micros, 1983) é outro jogo, de
outra fonte. Candidato descartado no corpo da edição:
Paintpad (Sinclair Programs, set./out. 1982, p. 10) é de
Spectrum, não de ZX81. A pasta reservada
`cogitado-plattevillemen-apprentice-rat/` foi renomeada para
`four-a-side-soccer/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** corre para a esquerda/direita, **A/Z** para
  cima/baixo, conduzindo a bola. No joystick 1, as direções
  fazem o mesmo. **M** (ou fogo) longe do gol é o **arranque**
  (avança duas casas se estiver livre); perto do gol, é o
  **chute**.
- O gol fica à direita, nas duas fileiras centrais. Chute
  nessas fileiras só entra se o **goleiro** estiver em outra
  fileira — ele acompanha a sua altura com atraso, então
  mude de fileira e chute rápido. Chute nas fileiras vizinhas
  vai para fora ou é defendido, e a saída de bola recomeça.
- Três **defensores** perseguem você; pressão contínua colada
  neles rouba a bola e vira **gol contra**. Três companheiros
  marcam posição no campo e servem de obstáculo para todos.
- **Partida:** faça **2 gols** antes do relógio (**45/35/25**
  segundos conforme o nível) e antes de sofrer **3**. Vencer
  vale 500 mais 10 por segundo restante; cada gol vale 100.
  Perder a partida (tempo esgotado ou 3 gols contra) custa
  uma vida. Os defensores e o goleiro ficam mais rápidos nos
  níveis maiores.
- **Cota:** 2 partidas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; as linhas de
  informação mostram gols e relógio (`GOLS 1 X 0 T42`) e a
  meta da partida (`META 2 GOLS`).

## Adaptações declaradas

- Do original vêm o futebol de quatro contra quatro para o
  ZX81 e a ideia de levar o time adiante no campeonato; o
  campo visto de cima em grade 20×10, a condução com arranque
  e chute, os 3 defensores que pressionam, o goleiro que
  acompanha a altura, a partida de 2 gols com relógio, a cota
  de 2/3 partidas, níveis, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/four-a-side-soccer.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `four-a-side-soccer.wav` / `four-a-side-soccer.cas` | `four-a-side-soccer-basic.wav` / `four-a-side-soccer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `four-a-side-soccer-mono.wav` / `four-a-side-soccer-mono.cas` | `four-a-side-soccer-mono-basic.wav` / `four-a-side-soccer-mono-basic.cas` |
| SG6 em blocos | `four-a-side-soccer-sg6.wav` / `four-a-side-soccer-sg6.cas` | `four-a-side-soccer-sg6-basic.wav` / `four-a-side-soccer-sg6-basic.cas` |

Na CG6, gramado verde, jogador, bola, companheiros, linhas e
textos amarelos, arquibancada, defensores, goleiro e gol
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `four-a-side-soccer` | `$38C3` |
| `four-a-side-soccer-basic` | `$3AA1` |
| `four-a-side-soccer-mono` | `$385B` |
| `four-a-side-soccer-mono-basic` | `$3A39` |
| `four-a-side-soccer-sg6` | `$389E` |
| `four-a-side-soccer-sg6-basic` | `$3A7C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade do campo, acha caminho até a área desviando dos
  defensores, muda de fileira para enganar o goleiro e chuta
  — fecha a cota de 2 partidas pelo teclado e uma partida
  pelo joystick 1, além de arranque, pausa, cota 3 e derrota
  por pressão dos defensores:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
