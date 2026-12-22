# Ed, the Head — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 330 da frente ZX 81 - MC 1000. A cabeça do Ed anda
pela mesa de boca abrindo e fechando sozinha: apanhe os
lanches que caem do céu, desvie das pedras e feche a
refeição antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boy Bathing”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Ed, the Head**, de **Basil Wentworth**, type-in
  **ZX80/ZX81** na coluna **Just for Fun**;
- revista ***SYNC***, volume 2, número 3, edição de
  **maio/junho de 1982**, página **12**;
- o corpo da edição confere: é um programa curto que
  desenha uma cabeça de blocos e, nas linhas 180–210,
  ilustra a técnica de **gráficos alternados** (alternating
  graphics), piscando dois blocos da cabeça — técnica
  sugerida pelo autor para alvo móvel, sinal piscante e
  movimento de rotação.

Anti-duplicado: slug `ed-the-head`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Mouthful, Chase, Elimination e os demais
type-ins da SYNC vol. 2 nº 5 (já convertidos), Space Warp
(o corpo da edição prova que é só ZX80) e Meteors (já
convertido, edição Sinclair Research). A pasta reservada
`cogitado-boy-bathing/` foi renomeada para `ed-the-head/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a cabeça
de blocos e a boca que alterna aberta/fechada vêm da
descrição pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 refeições), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move a cabeça para os lados sobre a mesa e
  **A/Z** sobe e desce a cabeça um degrau. No joystick 1,
  as direções fazem o mesmo.
- A **boca alterna aberta e fechada sozinha**, no ritmo do
  nível — é a técnica de gráficos alternados do type-in.
  **M** (ou fogo) abre a boca e a segura aberta por um
  instante, com recarga de alguns segundos.
- Do céu cai um item de cada vez, anunciado na linha de
  mensagem: **lanche** (verde), **doce dourado** (amarelo)
  ou **pedra** (vermelha).
- Lanche apanhado com a **boca aberta** conta 1 para a
  refeição (+30 pontos); o **dourado conta 2** (+100).
  Lanche na boca fechada ou no chão é **perda** — 3 perdas
  custam uma vida.
- **Pedra na boca aberta custa uma vida.** Pedra que bate
  na cabeça de boca fechada quica (+20) e pedra no chão
  vale +10, então às vezes vale fechar a boca e deixar
  bater.
- **Meta da refeição** conforme o nível: comer 6/8/10 em
  75/65/55 segundos; a queda acelera um pouco a cada
  refeição fechada e o nível difícil traz mais pedras.
  Fechar a refeição vale 200 mais 5 por segundo restante;
  estourar o tempo custa uma vida.
- **Cota:** 4 refeições (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, refeições/cota e vidas; as
  linhas de informação mostram a refeição e o progresso
  (`REF1 COMEU 2/6`) e o estado da boca com o tempo
  (`ABERTA T66`).

## Adaptações declaradas

- O type-in original é uma demonstração da técnica de
  gráficos alternados, sem jogo: a cabeça de blocos e o
  piscar viraram a boca que abre e fecha, e o restante —
  lanches e pedras caindo, doce dourado valendo 2, perdas,
  meta e tempo por refeição, cota de 4/6 refeições, níveis,
  vidas, pontos e bônus — é acréscimo do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/ed-the-head.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ed-the-head.wav` / `ed-the-head.cas` | `ed-the-head-basic.wav` / `ed-the-head-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ed-the-head-mono.wav` / `ed-the-head-mono.cas` | `ed-the-head-mono-basic.wav` / `ed-the-head-mono-basic.cas` |
| SG6 em blocos | `ed-the-head-sg6.wav` / `ed-the-head-sg6.cas` | `ed-the-head-sg6-basic.wav` / `ed-the-head-sg6-basic.cas` |

Na CG6, céu azul, cabeça amarela de cabelo e boca
vermelhos e olhos azuis, lanche e mesa verdes, doce
dourado e nuvens amarelos, pedra vermelha. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos; como a cor na SG6 é por célula de blocos, o
cabelo vai da cor da pele.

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
| `ed-the-head` | `$3413` |
| `ed-the-head-basic` | `$35F1` |
| `ed-the-head-mono` | `$33B6` |
| `ed-the-head-mono-basic` | `$3594` |
| `ed-the-head-sg6` | `$3468` |
| `ed-the-head-sg6-basic` | `$3646` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cabeça, item, tipo e boca da memória, posiciona a cabeça
  sob o lanche, desvia das pedras e abre a boca com o fogo
  quando o lanche chega de boca fechada — fecha a cota de
  4 refeições pelo teclado e uma refeição pelo joystick 1,
  além de movimento nos dois eixos, Q inerte, fogo com
  recarga, pausa, cota 6 e derrota por perdas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
