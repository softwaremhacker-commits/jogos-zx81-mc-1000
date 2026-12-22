# Risk — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 566 da frente ZX 81 - MC 1000. A tela é
dividida por paredes com portões que só abrem por
frações de segundo: alinhe a faixa, espere o portão
abrir e pule — tocar na parede é morte.

## Origem e troca declarada

O cogitado reservado da sequência era **“Spraymen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Risk**, de **Anthony Hill** (Bradford, West
  Yorkshire), type-in para **ZX81 16K** na seção
  *Beginners* da **Sinclair Programs de julho de
  1985** (a página não foi localizada com segurança
  no OCR da edição digitalizada; a seção *Beginners*
  começa na p. 32);
- o corpo da edição foi conferido: a descrição diz
  que a tela é dividida por paredes com portões,
  tocar nas paredes é morte instantânea, o objetivo
  é atravessar o maior número de telas e os portões
  só abrem por frações de segundo; a tela de
  instruções manda pressionar uma tecla para saltar
  pelas aberturas até a próxima tela, que fica mais
  rápida — não é Spectrum nem ZX80. É distinto do
  *Risk* de tabuleiro (Leisure Genius, Spectrum
  48K, 1989, sem edição ZX81) e de *Risky Business*
  (junho de 1984), já convertido.

Anti-duplicado: slug `risk`, título, variantes com e
sem hífen e fonte+edição+seção foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em
`repo/` e em todas as pastas `sequencia-*/` — livres
(só existe `risky-business`). A pasta reservada
`cogitado-spraymen-apprentice-rat/` foi renomeada só
após confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública
da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o ciclo de abertura do portão),
  **B** alterna a cota (6 ou 10 telas atravessadas),
  **H** abre a ajuda com um exemplo, e **ENTER**
  começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem
  misturar.
- Cada tela tem **3 paredes verticais**, cada uma com
  um portão numa de **6 faixas**. Só o portão da
  parede atual abre e fecha, em ciclo: aberto, ele
  vira uma abertura com bordas vermelhas; fechado, um
  bloco vermelho. **A** sobe e **Z** desce de faixa,
  **O** recua e **P** aproxima da parede (ou as
  direções do joystick 1). **M** (ou o fogo do
  joystick 1) **pula** para a parede.
- Pulo alinhado com o portão aberto atravessa:
  **25 pontos** e o jogador passa à câmara seguinte.
  Pulo desalinhado ou com o portão fechado bate na
  parede e tira uma das **3 vidas**, recomeçando a
  tela. Atravessar as 3 paredes fecha a tela:
  **+75 pontos** e a tela seguinte abre o portão por
  menos tempo.
- Na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, telas/cota e vidas; a
  linha de informação mostra telas, parede atual e
  batidas.

## Adaptações declaradas

- Do original vêm as paredes com portões que abrem
  por pouco tempo, o salto pelas aberturas, a morte
  ao tocar na parede, atravessar telas e a tela
  seguinte mais rápida. As 3 paredes por tela, as 6
  faixas, o ciclo abrir/fechar do portão atual, a
  aproximação com O/P e os pontos por portão/tela
  são acréscimos para dar objetivo e partida solo
  curta.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z, O/P e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/risk.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `risk.wav` / `risk.cas` | `risk-basic.wav` / `risk-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `risk-mono.wav` / `risk-mono.cas` | `risk-mono-basic.wav` / `risk-mono-basic.cas` |
| SG6 em blocos | `risk-sg6.wav` / `risk-sg6.cas` | `risk-sg6-basic.wav` / `risk-sg6-basic.cas` |

Na CG6, campo azul, paredes verdes, portões
vermelhos e textos amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só jogador, mira, pulo,
  portão que abre/fecha e linhas alteradas são
  redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `risk` | `$3145` |
| `risk-basic` | `$3323` |
| `risk-mono` | `$3164` |
| `risk-mono-basic` | `$3342` |
| `risk-sg6` | `$32DB` |
| `risk-sg6-basic` | `$34B9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  a faixa e o aberto/fechado públicos do portão
  visível, joga pelo teclado alinhando a faixa,
  esperando abrir e pulando até cumprir a cota de 6
  telas (com vida extra na metade), testa pausa/R/T,
  cota 10, Q inerte e os quatro sentidos do
  movimento, e pelo joystick 1 move nos quatro
  sentidos e depois pula desalinhado de propósito,
  batendo na parede até perder as vidas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre
    branco);
  - SG6: **84/84**.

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
