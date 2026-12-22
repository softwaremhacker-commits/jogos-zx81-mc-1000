# Bombing Mission — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 322 da frente ZX 81 - MC 1000. Do cockpit do
bombardeiro, destrua o depósito de munição inimigo marcado no
chão: o avião cruza o céu e é preciso soltar a bomba na hora
certa, contando com a deriva para a frente e com o vento.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Walnut-Tree”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula (que, aliás, já gerou
troca declarada na sequência 253). Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Bombing Mission**, type-in para o **ZX81 de 1K**;
- revista ***Sinclair Programs***, edição de
  **janeiro/fevereiro de 1983**, página **47** (o autor não
  consta no corpo da edição consultado);
- o corpo da edição confere a mecânica: sentado no cockpit,
  olhando pelo visor para o chão, a missão é achar e destruir
  o depósito de munição inimigo o quanto antes; conforme o
  avião cruza o céu, a tecla 6 solta a bomba sobre o alvo
  marcado no chão, que aparece em posição aleatória a cada
  passagem; o placar conta quantas bombas foram usadas.

Anti-duplicado: slug `bombing-mission`, título, variantes com
e sem hífen e a fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres (Bomb, Bomb Run, Bomber e Bouncing-Bombs, já
convertidos, são outros jogos de outras fontes). Candidatos
descartados no corpo da mesma edição: Rabbit Run (p. 44) é de
Spectrum 16K, apesar do sumário; 3D Noughts and Crosses
(p. 45) é próximo demais do 3D Tic-Tac-Toe já convertido;
Tiddlywink (p. 9) já foi convertido duas vezes. A pasta
reservada `cogitado-walnut-tree/` foi renomeada para
`bombing-mission/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 depósitos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O avião cruza o céu da esquerda para a direita. **A/Z**
  muda a **altitude** entre 3 faixas (no joystick 1,
  cima/baixo fazem o mesmo) e **M** (ou fogo) **solta a
  bomba** — uma por passagem, sobre o depósito que surge no
  chão em coluna aleatória a cada passagem.
- A bomba **deriva para a frente** (1 coluna a cada 2 quedas)
  e o **vento** a desvia nas quedas mais longas: voo baixo
  tem queda curta e não sofre vento, mas vale menos; voo alto
  vale mais e sofre o vento duas vezes. O vento da passagem
  aparece na linha de informação (`VENTO +1 ALVO 13`).
- Acerto exato destrói o depósito e vale **100/125/150
  pontos** conforme a altitude (baixa/média/alta). Cair a 1
  coluna do alvo vale **25 pontos** e não custa vida. Errar
  longe, ou deixar o avião passar sem soltar, custa **1 das 3
  vidas**.
- O nível muda velocidade e vento (fácil: sem vento; normal:
  vento −1 a +1; difícil: vento −2 a +2 e avião mais rápido),
  e a velocidade sobe um ponto a cada 4 depósitos destruídos.
- **Cota:** 8 depósitos (padrão) ou 12. Na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, depósitos destruídos/cota e vidas;
  as linhas de informação mostram vento e coluna do alvo e o
  passo atual (`PASSO 16 COTA 8`).

## Adaptações declaradas

- A tecla **6** do original virou **M/fogo**; as 3 altitudes
  com A/Z, a deriva da bomba, o vento por nível, o acerto
  “perto” valendo 25, as 3 vidas, a cota de 8/12 depósitos,
  os pontos por altitude, a vida extra na metade e o bônus
  são acréscimos do padrão da frente para partida solo curta.
  Do original vêm o avião cruzando o céu, o depósito em
  posição aleatória a cada passagem, o botão de soltar a
  bomba e a contagem de bombas (aqui, no placar de
  destruídos e no bônus).
- Controles do MC-1000 (A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bombing-mission.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bombing-mission.wav` / `bombing-mission.cas` | `bombing-mission-basic.wav` / `bombing-mission-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bombing-mission-mono.wav` / `bombing-mission-mono.cas` | `bombing-mission-mono-basic.wav` / `bombing-mission-mono-basic.cas` |
| SG6 em blocos | `bombing-mission-sg6.wav` / `bombing-mission-sg6.cas` | `bombing-mission-sg6-basic.wav` / `bombing-mission-sg6-basic.cas` |

Na CG6, céu azul, avião e depósito vermelhos, chão verde,
bandeira do alvo, nuvens e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `bombing-mission` | `$2FC4` |
| `bombing-mission-basic` | `$31A2` |
| `bombing-mission-mono` | `$2F64` |
| `bombing-mission-mono-basic` | `$3142` |
| `bombing-mission-sg6` | `$2F5F` |
| `bombing-mission-sg6-basic` | `$313D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que voa
  baixo e solta a bomba duas colunas antes do alvo — fecha a
  cota de 8 depósitos pelo teclado e acerta 2 pelo joystick 1,
  além de segunda bomba no ar, erro longe perdendo vida,
  acerto perto valendo 25, pausa, cota 12 e derrota com três
  passagens sem soltar:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
