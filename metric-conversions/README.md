# Metric Conversions — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 385 da frente ZX 81 - MC 1000. Uma medida
aparece em uma unidade métrica — por exemplo
`3 KM>M?` — e você escolhe entre quatro cartões a
conversão exata para a unidade pedida, antes que o
tempo esgote. A trena no meio da tela acende conforme
as casas do resultado.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Policeman
and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título
— só o conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81 confirmado ainda não
convertido:

- **Metric Conversions**, de **John Knight**, type-in
  **ZX81** (também Spectrum) em ***ZX Computing***,
  **outubro/novembro de 1982**, página **113**;
- o corpo da edição foi conferido na lista de type-ins
  da revista: utilitário ZX81/Spectrum em BASIC, na
  mesma página de outros programas curtos da edição.

Anti-duplicado: slug `metric-conversions`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com/sem
hífen, tudo junto e singular — livres. *Currency
Converter*, *Numeric Conversion*, *A Degree of
Conversion*, *Ammeter & Voltmeter Conversion* e
*Number Base Conversion*, já convertidos, são outros
programas, de outras fontes e páginas. A pasta
reservada `cogitado-policeman-rat/` foi renomeada para
`metric-conversions/` só após confirmar que o destino
não existia e que as pastas irmãs da sequência 385 não
haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de cima mostra o desafio, por exemplo
  `3 KM>M?` ou `6000 ML>L?`; as duas linhas seguintes
  mostram os **quatro cartões** com os valores na
  unidade de destino, na ordem esquerda-direita,
  cima-baixo. O cartão selecionado muda de cor (na RG6
  ganha miolo branco) e a barra verde é o relógio. A
  **trena** acende de 4 a 16 marcas conforme o
  resultado tenha 1 a 4 casas.
- **O/P** (ou esquerda/direita do joystick 1) escolhe o
  cartão e **M** (ou fogo) confirma. Cartão com a
  conversão exata acerta: **100 pontos** mais o tempo
  restante dividido por 10. Errar, ou deixar o tempo
  esgotar, custa **uma vida** e revela a conversão
  (`ERA 3000 M!`).
- **Nível (A):** fácil só KM→M, M→CM, KG→G e L→ML, com
  **18 segundos**; normal soma CM→MM e as inversas
  M→KM, G→KG e ML→L, com **14 segundos**; difícil soma
  T→KG, KG→T, CM→M e M→MM, com **10 segundos**. Os
  valores são sempre exatos, sem frações.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; os
  blocos da base marcam o progresso na cota.

## Adaptações declaradas

- O original era um utilitário de conversão sobre
  valores digitados, sem pontuação. Os valores
  sorteados, os quatro cartões, o relógio, os níveis, as
  vidas, a cota de 6/10 acertos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
- Os pares de unidades são os métricos usuais de
  comprimento (KM/M/CM/MM), massa (T/KG/G) e volume
  (L/ML), sempre com resultado inteiro exato; os
  distratores ficam a um ou dois passos do valor certo.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/metric-conversions.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `metric-conversions.wav` / `metric-conversions.cas` | `metric-conversions-basic.wav` / `metric-conversions-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `metric-conversions-mono.wav` / `metric-conversions-mono.cas` | `metric-conversions-mono-basic.wav` / `metric-conversions-mono-basic.cas` |
| SG6 em blocos | `metric-conversions-sg6.wav` / `metric-conversions-sg6.cas` | `metric-conversions-sg6-basic.wav` / `metric-conversions-sg6-basic.cas` |

Na CG6, fundo azul, desafio e cartões vermelhos, trena
vermelha, cartões verdes e o selecionado amarelo. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `metric-conversions` | `$3630` |
| `metric-conversions-basic` | `$380E` |
| `metric-conversions-mono` | `$35E6` |
| `metric-conversions-mono-basic` | `$37C4` |
| `metric-conversions-sg6` | `$366B` |
| `metric-conversions-sg6-basic` | `$3849` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o valor dado, o tipo de conversão e a resposta,
  move o cursor até o cartão da conversão exata e
  confirma — fecha a cota de 6 pelo teclado e acerta
  pelo joystick 1, além de erro que custa vida, Q
  inerte, pausa, cota 10 e derrota por tempo esgotado:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
