# True or False — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 283 da frente ZX 81 - MC 1000. Julgue a tabuada
antes que o tempo acabe: cada erro ou demora faz o carro
decrépito avançar para o muro de tijolos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Flea and the
Man”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **True or False**, de **Neil Pick e Rae Bryant**, de
  Harrogate, type-in **ZX81**;
- revista ***Sinclair Programs***, edição de
  **setembro/outubro de 1982**, página **33**;
- o corpo da edição confere a mecânica: programa para ensinar
  multiplicação, com exibição animada; em tempo bem curto o
  jogador julga a conta mostrada como verdadeira ou falsa e
  tecla **7 ou 5**; erro ou demora faz um automóvel decrépito
  avançar cada vez mais para um muro de tijolos; há **três
  níveis de dificuldade** e placar corrido por acerto.

Anti-duplicado: slug `true-or-false`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados pelo corpo da mesma edição: Clearance (Spectrum)
e Generate (Spectrum, gerador de gráficos). A pasta reservada
`the-flea-and-the-man/` foi renomeada para `true-or-false/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A conta aparece no topo (ex.: `5X9=44 ?`) e dois cartões
  embaixo, **VERDADE** e **FALSO**. **O/P** e **A/Z** trocam
  o cartão e **M** (ou fogo) julga. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Níveis:** fácil tabuada do 2 ao 5 (20 s por conta);
  normal do 2 ao 9 (16 s); difícil fatores até 12 (12 s).
  A conta mostrada é verdadeira ou falsa por um desvio
  próximo (±1, ±um fator).
- O carro fica na pista à esquerda e o **muro de tijolos** à
  direita. De tempos em tempos uma **pedra** rola do muro
  para o carro e, ao acertá-lo, **rouba 3 s** do relógio.
- Acerto vale **50 + 25 por nível + segundos restantes**.
  Erro ou tempo esgotado custa uma vida, mostra a resposta
  certa (`ERA 45` ou `ERA VERDADE`) e faz o **carro avançar**
  para o muro, como no original. São 3 vidas; na metade da
  cota ganha-se uma vida extra.
- **Cota:** 8 acertos (padrão) ou 12. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas de
  informação mostram a conta e `TEMPO`/`OK`.

## Adaptações declaradas

- As teclas 7/5 do original viraram os cartões **VERDADE** e
  **FALSO**, para caber nos controles O/P/A/Z/M e no
  joystick 1.
- Faixas de fatores e tempos por nível, desvio próximo nas
  contas falsas, pedra que rouba 3 s, pontos, vidas, cota
  8/12 e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o tema da
  multiplicação, o julgamento verdadeiro/falso em tempo
  curto, os três níveis, o placar por acertos e o carro que
  avança para o muro de tijolos a cada erro ou demora.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/true-or-false.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `true-or-false.wav` / `true-or-false.cas` | `true-or-false-basic.wav` / `true-or-false-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `true-or-false-mono.wav` / `true-or-false-mono.cas` | `true-or-false-mono-basic.wav` / `true-or-false-mono-basic.cas` |
| SG6 em blocos | `true-or-false-sg6.wav` / `true-or-false-sg6.cas` | `true-or-false-sg6-basic.wav` / `true-or-false-sg6-basic.cas` |

Na CG6, céu azul, carro, nuvens e cartões amarelos, muro,
pedra e pista vermelhos, grama verde. Na RG6, desenhos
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
| `true-or-false` | `$33B0` |
| `true-or-false-basic` | `$358E` |
| `true-or-false-mono` | `$333C` |
| `true-or-false-mono-basic` | `$351A` |
| `true-or-false-sg6` | `$3346` |
| `true-or-false-sg6-basic` | `$3524` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo/produto da memória, confere a coerência
  da conta (produto × mostrado × cartão certo), carro/muro/
  pista na grade, pedra que rola e rouba tempo, carro que
  avança no erro, acertos até fechar a cota de 8 pelo teclado
  e um acerto pelo joystick 1, além de erro, metade com vida
  extra, tempo esgotado, pausa, cota 12, nível difícil e
  derrota por vidas:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
