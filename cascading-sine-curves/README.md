# Cascading Sine Curves — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 386 da frente ZX 81 - MC 1000. As curvas
senoidais em **cascata** viram partida de previsão: a
tela mostra **quatro pontos anteriores** da onda, com a
altura e uma barra, e o ponto atual **“ALT ?”** para
prever, escolhendo um de **quatro cartões**. Cada acerto
faz a onda avançar um ponto; erro — ou tempo esgotado —
mostra a altura certa, avança mesmo assim e custa uma
vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Banker and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Cascading Sine Curves**, programa do livro
  **Getting Acquainted With Your ZX81**, de Tim Hartnell
  (Creative Computing Press, **1982**), página **8**, na
  seção “Serious Applications” (programas de plotagem de
  Tony Baker);
- o corpo da edição confere a mecânica: curvas senoidais
  (SIN/COS e seus espelhos) são plotadas e apagadas em
  cascata, sobrepondo ondas na tela.

Anti-duplicado: slug `cascading-sine-curves`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes com/sem hífen e tudo junto — livres;
`sine-curves` é programa distinto do mesmo livro, já
convertido, e a página 8 desse livro estava livre. A
pasta reservada `cogitado-banker-rat/` foi renomeada para
`cascading-sine-curves/` só após confirmar que o destino
não existia e que as pastas irmãs da sequência 386
(`random-bar-chart`, `pattern-master`, `arithmetic-mean`)
não reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **quatro pontos anteriores** da onda
  (altura e barra), o **ponto atual** “ALT ?” em destaque
  e **quatro cartões** de resposta em grade 2×2, com o
  cursor “>” no cartão escolhido. Os distratores são a
  altura certa ±3 e a altura espelhada, embaralhados. A
  onda segue um ciclo de 8 pontos que sobe e desce como
  uma senoide, começando numa fase sorteada.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e a onda **avança** um
  ponto. Erro ou tempo esgotado mostra “ERA …” com a
  altura certa, zera a sequência, avança e custa
  **uma vida**.
- **Nível (A):** amplitude da onda (alturas 1–7 /
  −2–9 / −9–9) e tempo por ponto de 20/15/10 segundos
  (fácil/normal/difícil).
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
  jogador: ele só desenhava e apagava as curvas em
  cascata. Prever a próxima altura entre quatro cartões,
  os distratores, o tempo por ponto, os níveis de
  amplitude, as vidas, a cota de 6/10 acertos, os pontos
  e os bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vem a onda senoidal em
  cascata, aqui amostrada ponto a ponto com os quatro
  últimos pontos sempre à vista.
- Na SG6 a tela vai em blocos, com onda, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/cascading-sine-curves.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cascading-sine-curves.wav` / `.cas` | `cascading-sine-curves-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cascading-sine-curves-mono.wav` / `.cas` | `cascading-sine-curves-mono-basic.wav` / `.cas` |
| SG6 em blocos | `cascading-sine-curves-sg6.wav` / `.cas` | `cascading-sine-curves-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul com onda e cartões amarelos e o ponto
atual em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (onda,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cascading-sine-curves` | `$2C8D` |
| `cascading-sine-curves-basic` | `$2E6B` |
| `cascading-sine-curves-mono` | `$2CB0` |
| `cascading-sine-curves-mono-basic` | `$2E8E` |
| `cascading-sine-curves-sg6` | `$2DB9` |
| `cascading-sine-curves-sg6-basic` | `$2F97` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê ponto, altura, cartões e cursor da memória e prevê
  as alturas — movimentos do cursor nas quatro direções,
  Q inerte no teclado, cota de 6 acertos pelo teclado
  com vida extra na metade, pausa, cota 10, acerto pelo
  joystick 1 e derrota por erros:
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
