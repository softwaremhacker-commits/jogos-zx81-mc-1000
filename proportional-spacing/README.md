# Proportional Spacing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 377 da frente ZX 81 - MC 1000. Uma frase
aparece na folha sobre a mesa: conte as letras e os
espaços simples, ajuste com O/P quantos espaços extras
precisam ser distribuídos entre as palavras para fechar
a linha em 32 colunas e confirme com M (ou fogo), antes
que o tempo esgote. Errar os extras ou deixar o relógio
zerar custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sailor and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Proportional Spacing**, de **Tim Rogers**, type-in
  **ZX81** em ***ZX Computing***, **outubro/novembro de
  1982**, página **84** (artigo *Keeping things in
  proportion*);
- o corpo da edição confere a mecânica: o programa
  resolve a saída de texto “bagunçada” inserindo espaços
  entre as palavras até justificar a linha nas **32
  colunas** do ZX81, para imprimir com `LPRINT`.

Anti-duplicado: slug `proportional-spacing`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com/sem hífen e tudo junto
— livres, sem nenhuma outra obra `proportion*` no
conjunto. A pasta reservada `cogitado-sailor-rat/` foi
renomeada para `proportional-spacing/` só após confirmar
que o destino não existia e que as pastas irmãs da
sequência 377 não haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 linhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **frase** da rodada aparece nas linhas de informação,
  sobre a folha com a régua das 32 colunas. A **base** é o
  comprimento da frase contando letras e espaços simples;
  os **extras** certos são `32 - base`. Os blocos da linha
  de extras e o `E` do placar mostram o valor ajustado, a
  barra é o relógio e os blocos da base marcam o progresso
  na cota.
- **O/P** (ou esquerda/direita do joystick 1) ajusta os
  extras de 0 a 15; **M** (ou fogo) **confirma**. Extras
  certos justificam a linha: **100 pontos** mais o tempo
  restante dividido por 10. Extras errados, ou tempo
  esgotado, custam **uma vida** e sorteiam uma frase nova.
- **Nível (A):** o tempo por frase é de 20/15/10 segundos
  (fácil/normal/difícil) e só no fácil a mensagem mostra a
  base (`BASE 21 META 32`); nos demais, só a meta.
- **Cota:** 6 linhas justificadas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, linhas/cota, vidas e extras.

## Adaptações declaradas

- O original era um utilitário de justificação de texto
  para impressão, sem frases sorteadas nem pontuação. A
  frase na folha, a contagem da base, o ajuste dos extras
  com O/P, a confirmação com M/fogo, o tempo por frase,
  os níveis, as vidas, a cota de 6/10 linhas, os pontos e
  os bônus são acréscimos do padrão da frente para partida
  solo curta. Do original vêm a justificação por inserção
  de espaços entre palavras e a linha de 32 colunas.
- Controles do MC-1000 (O/P e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/proportional-spacing.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `proportional-spacing.wav` / `proportional-spacing.cas` | `proportional-spacing-basic.wav` / `proportional-spacing-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `proportional-spacing-mono.wav` / `proportional-spacing-mono.cas` | `proportional-spacing-mono-basic.wav` / `proportional-spacing-mono-basic.cas` |
| SG6 em blocos | `proportional-spacing-sg6.wav` / `proportional-spacing-sg6.cas` | `proportional-spacing-sg6-basic.wav` / `proportional-spacing-sg6-basic.cas` |

Na CG6, mesa e texto vermelhos, folha e relógio verdes
sobre fundo azul, com blocos de extras vermelhos. Na
RG6, desenhos pretos sobre fundo branco, com o texto em
branco sobre a folha preta. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `proportional-spacing` | `$31D1` |
| `proportional-spacing-basic` | `$33AF` |
| `proportional-spacing-mono` | `$315F` |
| `proportional-spacing-mono-basic` | `$333D` |
| `proportional-spacing-sg6` | `$320C` |
| `proportional-spacing-sg6-basic` | `$33EA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê extras escolhidos e certos da memória, ajusta com
  O/P (ou joystick) até o valor certo e confirma com
  M/fogo — erro proposital, cota de 6 linhas pelo teclado
  com vida extra na metade, pausa, cota 10, acerto pelo
  joystick 1 e derrota por tempo esgotado:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
