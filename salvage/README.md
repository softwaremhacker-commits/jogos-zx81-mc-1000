# Salvage — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 284 da frente ZX 81 - MC 1000. Barco de
salvamento na superfície: desça a garra, fisgue as caixas
da carga afundada no fundo do mar e ice-as de volta
desviando das minas à deriva, antes que a maré feche.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Leopard”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Salvage**, de **Ray Elder**, type-in ZX81 (também
  Spectrum) em ***Home Computing Weekly*** nº 41,
  **13 de dezembro de 1983**, pp. **32-33**, conforme o
  índice de type-ins ZX81/ZX Spectrum da revista.

Anti-duplicado: slug `salvage`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados: Save the Fleet
(Home Computing Weekly nº 19, 12 de julho de 1983,
pp. 17-18) é de ZX Spectrum no corpo da edição, apesar de
parecer candidato no sumário; Hyperdrive (nº 47) já está
convertido. A pasta reservada `the-fox-and-the-leopard/`
foi renomeada para `salvage/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 resgates), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **barco** anda na superfície com **O/P**. **M** (ou
  fogo) desce a **garra** na coluna do barco; com a garra
  fora o barco fica parado até ela voltar.
- Há **4 caixas** no fundo, em duas profundidades. Garra
  que fisga uma caixa a **iça** de volta ao barco:
  resgate vale **100 + 20/40 pela profundidade + maré
  restante**. Garra que volta **vazia** não custa vida —
  só tempo.
- Duas **minas** derivam em sentidos opostos nas fileiras
  do meio. Mina que encosta na garra, descendo ou
  subindo, **explode** e custa uma vida.
- A **maré** de cada rodada é o relógio da tela: 25 s no
  fácil, 20 s no normal, 15 s no difícil. Fechar sem
  resgatar custa uma vida. O nível também muda a
  velocidade das minas e da garra.
- **Cota:** 6 resgates (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, resgates/cota e vidas, e a
  linha de info mostra o tempo e os resgates
  (`TEMPO 20 R 0`).

## Adaptações declaradas

- Do original vêm o título e o tema de salvamento; a
  mecânica de barco com garra, caixas em duas
  profundidades, minas à deriva, maré por rodada, pontos,
  níveis, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/salvage.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `salvage.wav` / `salvage.cas` | `salvage-basic.wav` / `salvage-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `salvage-mono.wav` / `salvage-mono.cas` | `salvage-mono-basic.wav` / `salvage-mono-basic.cas` |
| SG6 em blocos | `salvage-sg6.wav` / `salvage-sg6.cas` | `salvage-sg6-basic.wav` / `salvage-sg6-basic.cas` |

Na CG6, mar azul, barco e caixas amarelos, garra e minas
vermelhas e fundo do mar verde. Na RG6, desenho preto
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `salvage` | `$334D` |
| `salvage-basic` | `$352B` |
| `salvage-mono` | `$32D9` |
| `salvage-mono-basic` | `$34B7` |
| `salvage-sg6` | `$313A` |
| `salvage-sg6-basic` | `$3318` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  desce a garra vazia, posiciona o barco sobre uma caixa
  esperando as minas longe, fisga e iça até fechar a cota
  de 6 resgates pelo teclado, explode numa mina de
  propósito, deixa a maré fechar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
