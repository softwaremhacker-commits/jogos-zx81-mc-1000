# Getting Primed — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 378 da frente ZX 81 - MC 1000. O gerador de
primos vira partida: um quadro de 100 números por faixa,
o último primo gerado no topo e o cursor esperando a sua
marca no **próximo primo, em ordem**. Acerto fica
invertido e o gerador avança; erro dá a dica “maior” ou
“menor”, e 3 erros — ou o tempo esgotado — custam uma
vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Teacher and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Getting Primed**, type-in para o **ZX81 1K** na seção
  *Twisting and Turning* de ***ZX Computing***,
  **agosto/setembro de 1982, p. 73** (autor não consta na
  listagem da revista);
- o corpo da edição foi conferido no texto da revista:
  é o último programa 1K da seção — ao rodar, ele pede
  **quantos primos gerar** e vai **imprimindo os primos
  em ordem** conforme os calcula; a redação conta ter
  rodado por mais de cinco horas até o primo nº 6030.

Anti-duplicado: slug `getting-primed`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `gettingprimed` e `primed` — livres. *Prime
Numbers* (Sinclair Programs, 1982), *Multiples* e *On the
Density of Prime Integers*, já convertidos, são outros
jogos, de outras fontes. A pasta reservada
`cogitado-teacher-rat/` foi renomeada para
`getting-primed/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 378 não haviam
reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 primos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **quadro de 100 números** da faixa ocupa a tela: a
  linha é a dezena e a coluna é a unidade (a célula mostra
  os dois últimos algarismos; o número cheio sob o cursor
  aparece na linha de informação). **O/P/A/Z** (ou o
  joystick 1) move o cursor e **M** (ou fogo) **marca** o
  número. Se ele for o **próximo primo** depois do último
  gerado (`ULTIMO PRIMO 5`), a célula fica **invertida**,
  vale **20 pontos** mais o tempo restante dividido por 30
  e o gerador avança. Marcar célula já invertida não pune.
- Marcar outro número é **erro**: a tela diz se o primo
  procurado é **maior ou menor** que o marcado. **3 erros**
  no mesmo primo, ou o **tempo esgotado**, custam **uma
  vida** e o gerador segue no mesmo primo, com tempo novo.
  Completar a faixa de 100 números vale **100 pontos** e
  abre a faixa seguinte.
- **Nível (A):** faixa inicial 0–99 / 40–139 / 160–259 e
  tempo por primo de 60/50/40 segundos
  (fácil/normal/difícil).
- **Cota:** 12 primos (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, primos/cota e vidas.

## Adaptações declaradas

- O original só pedia a quantidade e imprimia a sequência
  de primos, sem cursor nem pontuação. O quadro por faixa,
  o cursor que marca o próximo primo, a dica maior/menor,
  os 3 erros, o tempo por primo, os níveis, as vidas, a
  cota de 12/20 primos, os pontos e os bônus são acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm a geração dos primos em ordem e a contagem de quantos
  gerar (a cota).
- Na SG6 o quadro vai em blocos (ponto = número, bloco
  cheio = primo marcado, vermelho = cursor) e o número sob
  o cursor aparece na linha de informação, pois dígitos de
  dois algarismos não cabem legíveis em blocos 3×3.
- Controles do MC-1000 (O/P/A/Z + M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/getting-primed.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `getting-primed.wav` / `getting-primed.cas` | `getting-primed-basic.wav` / `getting-primed-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `getting-primed-mono.wav` / `getting-primed-mono.cas` | `getting-primed-mono-basic.wav` / `getting-primed-mono-basic.cas` |
| SG6 em blocos | `getting-primed-sg6.wav` / `getting-primed-sg6.cas` | `getting-primed-sg6-basic.wav` / `getting-primed-sg6-basic.cas` |

Na CG6, quadro azul com números amarelos, primos marcados
invertidos em amarelo com dígitos azuis e cursor
emoldurado de vermelho. Na RG6, números pretos sobre fundo
branco, marcados invertidos em preto com dígitos brancos.
Na SG6, o quadro em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do quadro
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `getting-primed` | `$2FA0` |
| `getting-primed-basic` | `$317E` |
| `getting-primed-mono` | `$2FC1` |
| `getting-primed-mono-basic` | `$319F` |
| `getting-primed-sg6` | `$2FC4` |
| `getting-primed-sg6-basic` | `$31A2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o próximo primo e o cursor da memória, navega pelo quadro
  e marca os primos em ordem com M/fogo — erros propositais
  com dica e perda de vida no terceiro, cota de 12 primos
  pelo teclado com vida extra na metade, pausa, cota 20,
  marca pelo joystick 1 e derrota por erros:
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
