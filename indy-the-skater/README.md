# Indy the Skater — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 392 da frente ZX 81 - MC 1000. **Indy** patina
na pista de gelo: pegue as **estrelas** e fuja das
**rachaduras**. Oito estrelas fecham a volta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lacemaker
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto
(o type-in **Lace Maker**, de Sinclair Programs, julho de
1983, p. 12, já foi convertido em outra sequência). Pela
regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Indy the Skater**, type-in **ZX81** na revista
  **Sinclair Programs**, **março de 1985**, página **37**
  (lista ZX80/81 da revista; o ZX80 deixou de aparecer na
  revista em 1983, logo o programa é ZX81).

Anti-duplicado: slug `indy-the-skater`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen, com espaço e tudo
junto (`indy`, `skater`, `indytheskater`) — livres. A
pasta reservada `cogitado-lacemaker-rat/` foi renomeada
para `indy-the-skater/` só após confirmar que o destino
não existia; as irmãs da sequência 392 reivindicam em
paralelo, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 voltas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A pista tem **16×8** casas: **I** é o Indy, **+** é a
  estrela da vez, **X** são as rachaduras e **.** é o
  gelo. **O/P** e **A/Z** (ou o joystick 1) patinam nas
  quatro direções; **M** (ou fogo) **salta 2 casas** na
  direção do último passo.
- **Estrela** vale **20 pontos**; uma **sequência de 5
  estrelas sem tombo** vale **+50**. Saltar por cima de
  uma rachadura vale **+10**.
- Cair numa **rachadura** é tombo: quebra a sequência,
  tira 10 pontos e Indy volta ao centro da pista; **3
  tombos na volta** custam uma vida e a volta recomeça.
  **Tempo esgotado** também custa uma vida. Cada volta
  nova tem uma rachadura a mais (até 10).
- **8 estrelas** fecham a volta (**+100 pontos**).
- **Nível (A):** tempo por volta de **90/70/50 segundos**
  (fácil/normal/difícil).
- **Cota:** 3 voltas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, voltas/cota e vidas; a linha de
  informação mostra a volta, o tempo e as estrelas.

## Adaptações declaradas

- Do original vem o tema do patinador no gelo. A pista
  16×8, as estrelas e rachaduras, o salto de 2 casas, os
  tombos e vidas, a volta de 8 estrelas, a cota de 3/5
  voltas, os níveis, os pontos e os bônus são acréscimos
  do padrão da frente para partida solo curta.
- Na SG6 a tela vai em blocos, com pista e placar também
  em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/indy-the-skater.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `indy-the-skater.wav` / `indy-the-skater.cas` | `indy-the-skater-basic.wav` / `indy-the-skater-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `indy-the-skater-mono.wav` / `indy-the-skater-mono.cas` | `indy-the-skater-mono-basic.wav` / `indy-the-skater-mono-basic.cas` |
| SG6 em blocos | `indy-the-skater-sg6.wav` / `indy-the-skater-sg6.cas` | `indy-the-skater-sg6-basic.wav` / `indy-the-skater-sg6-basic.cas` |

Na CG6, gelo azul da pista com texto amarelo e destaques
em vermelho. Na RG6, tudo preto sobre fundo branco. Na
SG6, a tela em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as fileiras da pista que
  mudaram (cache por fileira), a informação e o placar
  são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `indy-the-skater` | `$2F8A` |
| `indy-the-skater-basic` | `$3168` |
| `indy-the-skater-mono` | `$2FAD` |
| `indy-the-skater-mono-basic` | `$318B` |
| `indy-the-skater-sg6` | `$30B6` |
| `indy-the-skater-sg6-basic` | `$3294` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê estrela, rachaduras e posição da memória e patina
  por caminho seguro (BFS) — Q inerte no teclado, salto
  de 2 casas, tombo na rachadura, cota de 3 voltas pelo
  teclado com vida extra na metade, pausa, cota 5, volta
  pelo joystick 1 e derrota por tombos repetidos:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
