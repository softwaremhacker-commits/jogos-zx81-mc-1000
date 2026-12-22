# Random Bar Chart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 386 da frente ZX 81 - MC 1000. O gráfico de
**barras aleatórias** vira partida: **20 barras** de
altura sorteada e o jogador estima a **média**
(arredondada) escolhendo um de **quatro cartões**. Ao
responder, a **linha da média** é traçada sobre as
barras, como no original; erro — ou tempo esgotado —
mostra a média certa, traça a linha mesmo assim e custa
uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Beggar and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Random Bar Chart**, programa **3** do **Apêndice 3**
  de **ZX81 BASIC Book**, de Robin Norman (Newnes,
  **1982**), página **124**;
- o corpo da edição confere a mecânica: o programa
  imprime cinquenta barras verticais de altura aleatória
  (1 a 40), calcula a altura média das cinquenta barras,
  traça a linha horizontal da média sobre o gráfico e
  imprime o valor da média.

Anti-duplicado: slug `random-bar-chart`, título e fonte
livro+apêndice+programa+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo as variantes `random-barchart` e
`randombarchart` — livres. `bar-chart` (ZX Computing,
junho/julho de 1984, p. 146) é outro programa, já
convertido, e a página 124 desse livro estava livre. A
pasta reservada `cogitado-beggar-rat/` foi renomeada para
`random-bar-chart/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 386 não
reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **20 barras** sobre a linha de base, a
  pergunta **“QUAL A MEDIA?”** e **quatro cartões** de
  resposta em grade 2×2, com o cursor “>” no cartão
  escolhido. Os distratores são a média menos um passo,
  mais um passo e mais dois passos, embaralhados.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Ao marcar,
  a **linha da média** aparece sobre as barras. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual. Erro ou tempo esgotado
  mostra “ERA MEDIA …”, zera a sequência e custa **uma
  vida**.
- **Nível (A):** alturas em 10–30 / 5–35 / 1–40, passo
  dos distratores de 6/4/3 e tempo por gráfico de
  30/25/20 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número do gráfico, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era uma demonstração sem jogador: ele só
  desenhava as cinquenta barras, traçava a linha da média
  e imprimia o valor. Aqui são **20 barras legíveis** por
  gráfico, e estimar a média entre quatro cartões, os
  distratores por passo, o tempo por gráfico, os níveis
  de faixa de alturas, as vidas, a cota de 6/10 acertos,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm as barras de
  altura aleatória e a linha da média traçada sobre o
  gráfico, aqui revelada só depois da resposta.
- Na SG6 a tela vai em blocos, com barras, cartões e
  placar também em blocos; as barras vão numa cor só,
  pois a célula SG6 de 2×3 tem uma cor só.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/random-bar-chart.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `random-bar-chart.wav` / `random-bar-chart.cas` | `random-bar-chart-basic.wav` / `random-bar-chart-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `random-bar-chart-mono.wav` / `random-bar-chart-mono.cas` | `random-bar-chart-mono-basic.wav` / `random-bar-chart-mono-basic.cas` |
| SG6 em blocos | `random-bar-chart-sg6.wav` / `random-bar-chart-sg6.cas` | `random-bar-chart-sg6-basic.wav` / `random-bar-chart-sg6-basic.cas` |

Na CG6, fundo azul com barras amarelas e vermelhas
alternadas, cartões amarelos e linha da média vermelha.
Na RG6, tudo preto sobre fundo branco. Na SG6, barras
amarelas em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (gráfico,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `random-bar-chart` | `$2C33` |
| `random-bar-chart-basic` | `$2E11` |
| `random-bar-chart-mono` | `$2C56` |
| `random-bar-chart-mono-basic` | `$2E34` |
| `random-bar-chart-sg6` | `$2DB3` |
| `random-bar-chart-sg6-basic` | `$2F91` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê alturas das barras, média, cartões e cursor da
  memória e confere que a média dos cartões é a média
  arredondada das 20 barras — movimentos do cursor nas
  quatro direções, Q inerte no teclado, cota de 6 acertos
  pelo teclado com vida extra na metade, pausa, cota 10,
  acerto pelo joystick 1 e derrota por erros:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
