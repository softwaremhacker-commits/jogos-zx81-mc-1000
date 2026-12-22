# Stocks and Shares — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 348 da frente ZX 81 - MC 1000. Você é o
especulador da bolsa: compre e venda lotes das seis
empresas, siga a dica do dia e bata a meta de fortuna
antes de o pregão fechar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Miller and
the Donkey”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula (as variantes “The Miller, His Son and the Ass” e
“The Man, the Boy and the Donkey” já tiveram trocas
próprias no conjunto). Pela regra de troca da frente, ele
foi substituído por um clássico ZX81 confirmado ainda
não convertido:

- **Stocks and Shares**, de **D. Bayliss**, type-in para
  **ZX81**;
- publicado na ***ZX Computing***, **fevereiro/março de
  1984** (nº 11), **p. 91**. O sumário da edição confere:
  “just the game for all you budding speculators from
  D Bayliss and his ZX81”. É distinto de *Stock Market*
  (Sinclair Programs, 1983) e de *The ZX Stock Exchange*
  (SYNC, 1983), já convertidos no conjunto.

Anti-duplicado: slug `stocks-and-shares` (e variantes
`stocks`/`shares`), título, autor e fonte
(revista+edição+página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
No caminho foram descartados, por não serem ZX81 no
corpo da edição, *Tourist Trap* (ZX80, ZX Computing
nº 1, pp. 38-41) e *Colourthello* (Spectrum); e
*Ganeymede II* já tinha entrado como *Xylenium Search*
(mesma fonte). A pasta reservada
`cogitado-miller-donkey/` foi renomeada para
`stocks-and-shares/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fortunas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pregão começa com **caixa de 1000** e seis
  empresas — **ACO, OURO, CAFE, NAVIO, TECNO, BANCO** —
  com preços em barras (a escolhida fica vermelha na
  CG6, com seta por cima; o marcador sobre a barra
  mostra quantos lotes você tem dela).
- Todo dia há uma **dica**: uma empresa vai **subir**
  (“DICA ACO SOBE”, estrela sobre a barra) ou **cair**
  (“DICA ACO CAI”, cruz sobre a barra) no fechamento.
- **O/P** escolhe a empresa; **A** compra um lote de 10
  ações pelo preço do dia e **Z** vende um lote. No
  joystick 1, esquerda/direita escolhem, cima compra e
  baixo vende.
- **M** (ou fogo) **fecha o dia**: os preços se movem
  (tendência oculta de cada empresa, ruído e a dica, que
  se cumpre com força) e vem uma dica nova. O dia também
  fecha sozinho em 20 s.
- **Fortuna** é caixa + valor dos lotes. Bater a **meta**
  no fechamento vence o pregão e vale **100 + 25 por
  nível + lucro/10 + 5 por dia restante**. Acabar os dias
  abaixo da meta, ou a fortuna cair abaixo de 300
  (falência), custa uma vida.
- **Nível fácil:** meta 1400 em 15 dias. **Normal:** meta
  1700 em 12 dias. **Difícil:** meta 2000 em 10 dias, com
  preços mais voláteis.
- **Cota:** 2 fortunas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fortunas/cota e vidas, a dica,
  o dia e a empresa escolhida com o preço, caixa, lotes
  e fortuna (“CX380 L1 F1000”) e mensagens
  (“META 1400!”, “COMPROU ACO”).

## Adaptações declaradas

- Do título e da descrição vêm a especulação em ações
  no ZX81; o resto é desenho próprio: seis empresas com
  preços em barras, caixa inicial, lotes de 10, dica
  diária de alta/baixa, fechamento de dia com relógio,
  meta de fortuna por nível, falência, pontos, vidas,
  cota e bônus, acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/stocks-and-shares.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stocks-and-shares.wav` / `stocks-and-shares.cas` | `stocks-and-shares-basic.wav` / `stocks-and-shares-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stocks-and-shares-mono.wav` / `stocks-and-shares-mono.cas` | `stocks-and-shares-mono-basic.wav` / `stocks-and-shares-mono-basic.cas` |
| SG6 em blocos | `stocks-and-shares-sg6.wav` / `stocks-and-shares-sg6.cas` | `stocks-and-shares-sg6-basic.wav` / `stocks-and-shares-sg6-basic.cas` |

Na CG6, fundo azul, barras verdes, barra escolhida e
textos vermelhos, marcadores, eixo e estrela amarelos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `stocks-and-shares` | `$38B1` |
| `stocks-and-shares-basic` | `$3A8F` |
| `stocks-and-shares-mono` | `$3833` |
| `stocks-and-shares-mono-basic` | `$3A11` |
| `stocks-and-shares-sg6` | `$36DB` |
| `stocks-and-shares-sg6-basic` | `$38B9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  especulador que lê dica, preços, lotes e caixa, segue
  a dica de alta com todo o caixa, fecha o dia e vende,
  bate as 2 fortunas da cota pelo teclado, perde vida
  fechando os dias sem operar, além de pausa, cota 3,
  nível difícil, fortuna e derrota pelo joystick 1:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
