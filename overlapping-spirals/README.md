# Overlapping Spirals — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 387 da frente ZX 81 - MC 1000. As **espirais
sobrepostas** viram partida de previsão: duas espirais
se alternam, **A** anti-horária e **B** horária. A tela
mostra os **quatro pontos anteriores** da espiral da vez
(direção e raio, ex.: “P4 B N R13”) e o ponto atual
**“PONTO ?”** para prever, escolhendo um de **quatro
cartões**. Cada acerto faz a espiral avançar um ponto e
passa a vez à outra; erro — ou tempo esgotado — mostra
o ponto certo, avança mesmo assim e custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fuller and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Overlapping Spirals**, programa do livro
  **Getting Acquainted With Your ZX81**, de Tim Hartnell
  (Creative Computing Press, **1982**), página **6**, na
  seção “Serious Applications” (programas de plotagem de
  Tony Baker);
- o corpo da edição confere a mecânica: uma espiral é
  plotada ponto a ponto com COS/SIN e fator de raio
  decrescente, sobrepondo as voltas na tela.

Anti-duplicado: slug `overlapping-spirals`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes com/sem hífen, com espaço e tudo junto
(`overlappingspirals`, `overlapping-spiral`, `spirals`)
— livres, e a página 6 desse livro estava livre. A
pasta reservada `cogitado-fuller-rat/` foi renomeada
para `overlapping-spirals/` só após confirmar que o
destino não existia e que as pastas irmãs da sequência
387 (`dice-rolls`, `data-sort`, `road-up`) não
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
- A tela mostra **quatro pontos anteriores** da espiral
  da vez (A anti-horária, B horária, deslocada de meia
  volta), o **ponto atual** “PONTO ?” em destaque e
  **quatro cartões** de resposta em grade 2×2, com o
  cursor “>” no cartão escolhido. Cada cartão traz
  direção (E, NE, N, NO, O, SO, S, SE) e raio. Os
  distratores são a direção anterior com o raio certo,
  a direção certa com o raio ainda não encolhido e a
  direção oposta, embaralhados.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, a espiral **avança** um
  ponto e a vez passa à outra espiral. Erro ou tempo
  esgotado mostra “ERA …” com o ponto certo, zera a
  sequência, avança e custa **uma vida**.
- **Nível (A):** giro por ponto de 90°/45°/135°
  (fácil/normal/difícil), raio encolhendo 1/1/2 por
  ponto e tempo por ponto de 20/15/10 segundos.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número do ponto, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era uma demonstração de plotagem sem
  jogador: ele só desenhava a espiral de raio
  decrescente. As duas espirais alternadas em sentidos
  opostos, prever o próximo ponto (direção e raio) entre
  quatro cartões, os distratores, o tempo por ponto, os
  níveis de giro/raio, as vidas, a cota de 6/10 acertos,
  os pontos e os bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vem a
  espiral plotada ponto a ponto com o raio encolhendo a
  cada passo, aqui amostrada com os quatro últimos
  pontos sempre à vista.
- Na SG6 a tela vai em blocos, com pontos, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/overlapping-spirals.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `overlapping-spirals.wav` / `.cas` | `overlapping-spirals-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `overlapping-spirals-mono.wav` / `.cas` | `overlapping-spirals-mono-basic.wav` / `.cas` |
| SG6 em blocos | `overlapping-spirals-sg6.wav` / `.cas` | `overlapping-spirals-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul com pontos e cartões amarelos e o
ponto atual em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pontos,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `overlapping-spirals` | `$2D99` |
| `overlapping-spirals-basic` | `$2F77` |
| `overlapping-spirals-mono` | `$2DBC` |
| `overlapping-spirals-mono-basic` | `$2F9A` |
| `overlapping-spirals-sg6` | `$2EC5` |
| `overlapping-spirals-sg6-basic` | `$30A3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê espiral, passo, ponto, cartões e cursor da memória
  e prevê os pontos — movimentos do cursor nas quatro
  direções, Q inerte no teclado, cota de 6 acertos pelo
  teclado com vida extra na metade, pausa, cota 10,
  acerto pelo joystick 1 e derrota por erros:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
