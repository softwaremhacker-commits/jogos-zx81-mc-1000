# Trident — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 314 da frente ZX 81 - MC 1000. Um canhão à
esquerda mira uma torre-alvo à direita: escolha o ângulo e
a força do tiro, leve o vento em conta e acerte a cota de
alvos antes de ficar sem munição e sem vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mother and
the Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Trident**, de **Charles Kinnear**, type-in ZX81 de 1K
  da revista ***Sinclair User***, **junho de 1982**,
  página **38**;
- o corpo da edição confere a mecânica: o jogador escolhe
  o **ângulo** e a **velocidade** do míssil e dispara
  contra o alvo, repetindo até acertar; quando acerta, o
  **número de tiros** é mostrado e o jogo recomeça com
  outro alvo.

Não confundir com **The Trident**, aventura para TS1000 da
Timex (outro jogo, de outro autor).

Anti-duplicado: slug `trident`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado: **Helicopter Landing** (Sinclair User,
setembro de 1982, pp. 29-30): o corpo da edição mostra que
é programa para o **ZX80 sem expansão**, não para o ZX81 —
armadilha de sumário. A pasta reservada
`cogitado-mother-wolf/` foi renomeada para `trident/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 alvos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A torre-alvo aparece a uma distância sorteada, com um
  **vento** próprio (positivo empurra o projétil para a
  direita, negativo contra). **O/P** ajustam o **ângulo**
  (15 a 80 graus), **A/Z** ajustam a **força** (25 a 80) e
  **M** (ou fogo) dispara. No joystick 1, esquerda/direita
  ajustam o ângulo e cima/baixo a força.
- O projétil voa em parábola deixando rastro; ao cair, o
  jogo avisa **“CURTO!”** ou **“LONGO!”** para corrigir
  ângulo e força no tiro seguinte, como no original, em
  que se repete o disparo até acertar o alvo.
- **Nível (A):** fácil dá **8 munições** por alvo, vento
  fraco, alvo mais perto e **6 pontos de mira** da
  trajetória; normal dá **6 munições**, vento médio e
  **3 pontos de mira**; difícil dá **4 munições**, vento
  forte, alvo longe e **sem pontos de mira**.
- Ficar sem munição sem acertar a torre custa uma vida.
  Acerto vale **100 pontos menos 15 por tiro extra**
  (mínimo 25), mais **5 por ponto de vento**.
- **Cota:** 6 alvos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, alvos/cota e vidas; as linhas de
  informação mostram ângulo, força e vento
  (`ANG45 FOR50 V-2`) e alvo, munição e tiros
  (`ALVO 1 MUN 8 T0`).

## Adaptações declaradas

- O alvo virou uma torre com bandeira e o lançador um
  canhão com cano que acompanha o ângulo, desenhados para
  esta conversão; nuvens, sol e chão completam a cena.
- **Vento** por alvo, **munição limitada** por nível,
  **pontos de mira** no fácil/normal, aviso de tiro
  curto/longo e rastro da trajetória são acréscimos para
  partida solo curta. Do original vêm escolher ângulo e
  velocidade, repetir o disparo até acertar, contar os
  tiros e trocar o alvo a cada acerto.
- Níveis, vidas, cota de 6/10 alvos, pontos e bônus são do
  padrão da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/trident.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `trident.wav` / `trident.cas` | `trident-basic.wav` / `trident-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `trident-mono.wav` / `trident-mono.cas` | `trident-mono-basic.wav` / `trident-mono-basic.cas` |
| SG6 em blocos | `trident-sg6.wav` / `trident-sg6.cas` | `trident-sg6-basic.wav` / `trident-sg6-basic.cas` |

Na CG6, céu azul, torre e textos amarelos, canhão e
bandeira vermelhos, chão verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Física em ponto fixo (×64): velocidade inicial de ângulo
  e força por tabela de senos, gravidade por quadro e
  vento somado à velocidade horizontal.
- Desenho incremental: só o projétil, o rastro, a bandeira
  piscando e as linhas alteradas são redesenhados; a cena
  só é refeita ao ajustar a mira ou trocar de alvo.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `trident` | `$32AF` |
| `trident-basic` | `$348D` |
| `trident-mono` | `$32D4` |
| `trident-mono-basic` | `$34B2` |
| `trident-sg6` | `$33CB` |
| `trident-sg6-basic` | `$35A9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a posição do alvo e o vento, resolve ângulo e força
  espelhando a física do jogo, dispara curto de propósito,
  acerta até a cota pelo teclado e acerta pelo joystick 1,
  além de ajustes O/P e A/Z, Q inerte, pausa, cota 10,
  munição/vento/mira dos três níveis e derrota por
  esgotar a munição em três alvos:
  - CG6: **119/119**;
  - RG6: **120/120** (checagem extra preto sobre branco);
  - SG6: **119/119**.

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
