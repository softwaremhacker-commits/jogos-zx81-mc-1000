# Rocket Command — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 564 da frente ZX 81 - MC 1000. A base de
lançamento protege a Terra interceptando os caças inimigos
e fugindo dos mísseis, sem deixar o estoque de foguetes
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Stanfieldmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Rocket Command**, jogo nº 5 do pacote **1K Wonders**,
  **XCX Software**, para **ZX81 1K** (folheto de instruções
  preservado no ZXDB/Spectrum Computing, entrada 0031503;
  o ano não consta no folheto);
- o corpo do folheto foi conferido: com 10 foguetes, é
  preciso proteger a Terra destruindo o caça inimigo que
  voa pela tela, com a tecla 0 para lançar — não é Spectrum
  nem ZX80.

Anti-duplicado: slug `rocket-command`, título, variante sem
hífen (`rocketcommand`) e fonte pacote+edição foram
conferidos no catálogo, nos catálogos das faixas B e C, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
paralelas da sequência 564 — livres (Rocket Attack e Rocket
Man, já convertidos, são outros jogos, de outras fontes).
Candidato descartado por colisão: Arrow Fire, nº 11 do
mesmo pacote, cuja pasta `arrow-fire/` outro conversor da
sequência 564 criou ao mesmo tempo; o substituto foi
abandonado e trocado por este. A pasta reservada
`cogitado-stanfieldmen-apprentice-rat/` foi a origem desta
conversão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 caças), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move a base de lançamento na arena 20×10 (ou
  direções do joystick 1); encoste no caça para interceptá-lo
  (**50 pontos** e foguetes repostos) e um novo caça surge
  em outro ponto. **M** (ou fogo) dispara foguete de defesa
  e afasta o míssil mais perto a até 2 casas na horizontal e
  1 na vertical (**10 pontos**).
- Os mísseis perseguem a base, alternando o eixo a cada
  passo. Míssil que encosta ou estoque zerado custa uma
  vida. O **estoque de foguetes** (40) drena sempre e só
  repõe interceptando caça (+8, até o teto).
- **Nível:** fácil/normal/difícil muda a velocidade dos
  mísseis e do dreno do estoque; no difícil são **4 mísseis**
  em campo (3 nos demais).
- **Cota:** 6 caças (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, caças/cota e vidas; as linhas de
  informação mostram caças e foguetes/perdas.

## Adaptações declaradas

- Da descrição pública vêm o título, o contexto do pacote
  (ZX81, 1K), proteger a Terra, o caça inimigo que voa pela
  tela e lançar foguetes contra ele. A arena 20×10 com grade
  de rotas, a base móvel que intercepta por encostar, os
  mísseis que perseguem, o foguete de defesa que afasta, o
  estoque que drena e repõe no caça, os 3/4 mísseis em
  campo, a cota de 6/10, os níveis, as vidas, os pontos e o
  bônus são acréscimos do padrão da frente para partida solo
  curta (os 10 foguetes do original viram estoque de 40 que
  drena com o tempo).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/rocket-command.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rocket-command.wav` / `rocket-command.cas` | `rocket-command-basic.wav` / `rocket-command-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rocket-command-mono.wav` / `rocket-command-mono.cas` | `rocket-command-mono-basic.wav` / `rocket-command-mono-basic.cas` |
| SG6 em blocos | `rocket-command-sg6.wav` / `rocket-command-sg6.cas` | `rocket-command-sg6-basic.wav` / `rocket-command-sg6-basic.cas` |

Na CG6, céu azul com grade de rotas amarela, base vermelha
de plataforma verde, caça e mísseis amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada
  quando algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `rocket-command` | `$3307` |
| `rocket-command-basic` | `$34E5` |
| `rocket-command-mono` | `$332A` |
| `rocket-command-mono-basic` | `$3508` |
| `rocket-command-sg6` | `$3276` |
| `rocket-command-sg6-basic` | `$3454` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  base/caça e vai até o caça — fecha a cota de 6 pelo
  teclado e intercepta caça pelo joystick 1, além de estoque
  drenando, Q inerte, pausa, cota 10 e derrota por vidas
  zeradas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
