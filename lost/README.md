# Lost! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 378 da frente ZX 81 - MC 1000. Você está preso num
labirinto cheio de gás venenoso, visto em primeira pessoa, e
precisa achar a saída antes que o cilindro de ar acabe. A
bússola e a distância até a saída ajudam — no difícil, a
distância só aparece pela sonda, que gasta ar.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Butcher and the
Rat"** (conto/fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Lost!**, de **Pete Cooke**, type-in **ZX81**;
- publicado na ***ZX Computing***, **fevereiro/março de
  1984**, **pp. 126–127** (sumário p. 127);
- o corpo da edição confere: cabeçalho "ZX81 GAME",
  labirinto cheio de gás venenoso, sair antes que o cilindro
  de ar acabe, vista em primeira pessoa, teclas 7 (frente),
  5 (esquerda) e 8 (direita) no original, grade 27×27 e a
  distância da saída como dica ocasional.

Anti-duplicado: slug `lost`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
com/sem hífen — livres (**Lost in Space** e **Lost Island**,
de outras fontes, são jogos distintos já convertidos).
Candidatos descartados na conferência por serem Spectrum no
corpo da edição: **Mervin the Mouse**, **Excalibur** e
**Roman Numerals** (Sinclair Programs, setembro de 1984),
apesar de livres no sumário. A pasta reservada
`cogitado-butcher-rat/` foi renomeada para `lost/` só após
confirmar que o destino não existia; os irmãos da sequência
378 reivindicaram `moving-average` e `sales-chart`, não este
substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 escapes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O placar mostra pontos, escapes/cota e vidas; a linha de
  baixo mostra a direção da bússola (NORTE/LESTE/SUL/OESTE),
  o ar restante e a distância até a saída (`D`).
- **O/P** viram à esquerda/direita, **A** avança, **Z**
  recua e **M** (ou fogo) dispara a **sonda**, que mostra a
  distância gastando **2 segundos de ar**. Bater numa parede
  custa **1 segundo**. Dois **cilindros de ar** por labirinto
  valem **+15 segundos e 25 pontos** ao passar por eles.
- Chegar à **saída** vale **100 + ar restante + 50 por
  nível**. Ficar sem ar custa uma vida.
- **Nível A:** fácil tem labirinto de **8×8** células e
  **75 s** de ar; normal, **10×10** e **90 s**; difícil,
  **12×12**, **105 s** e a distância escondida (só pela
  sonda). O labirinto é gerado a cada rodada.
- **Cota:** 3 escapes (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.

## Adaptações declaradas

- Do original vêm o labirinto em primeira pessoa, o gás
  venenoso, o cilindro de ar como relógio e a distância da
  saída como dica. Labirinto gerado por rodada nos tamanhos
  8×8/10×10/12×12 (o original usa grade fixa 27×27), recuar
  com Z/baixo, sonda que gasta ar, parede que custa ar,
  cilindros de ar recolhíveis, níveis, vidas, pontos, cota
  e bônus são acréscimos do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas 5/7/8 do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/lost.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lost.wav` / `lost.cas` | `lost-basic.wav` / `lost-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lost-mono.wav` / `lost-mono.cas` | `lost-mono-basic.wav` / `lost-mono-basic.cas` |
| SG6 em blocos | `lost-sg6.wav` / `lost-sg6.cas` | `lost-sg6-basic.wav` / `lost-sg6-basic.cas` |

Na CG6, fundo azul, paredes do corredor amarelas com
moldura vermelha, aberturas azuis, teto e piso vermelhos e
gás/saída verdes. Na RG6, paredes pretas sobre fundo branco,
com aberturas e piso brancos. Na SG6, os mesmos elementos em
blocos sobre fundo preto (paredes azuis com moldura amarela,
teto e piso verdes), com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: a vista em primeira pessoa só é
  redesenhada quando o jogador vira/anda ou o gás se move, e
  o placar só quando muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `lost` | `$35B7` |
| `lost-basic` | `$3795` |
| `lost-mono` | `$35D6` |
| `lost-mono-basic` | `$37B4` |
| `lost-sg6` | `$36D5` |
| `lost-sg6-basic` | `$38B3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade do labirinto, resolve o caminho por busca em largura
  e escapa virando e avançando — fecha a cota de 3 escapes
  pelo teclado e um escape pelo joystick 1, além de sonda
  gastando ar, batida em parede, ar esgotado, pausa, cota 5,
  difícil e derrota sem ar:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
