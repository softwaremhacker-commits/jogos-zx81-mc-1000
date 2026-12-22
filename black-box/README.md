# Black Box — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 370 da frente ZX 81 - MC 1000. Ache os átomos
escondidos na caixa preta 8×8 atirando raios pelo anel de
32 posições: o raio é absorvido, refletido ou sai por outra
posição, e cada resultado é uma pista para deduzir onde os
átomos estão.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dolphin and
the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Black Box**, programa **ZX81 16K** de **Robin Norman**;
- livro ***ZX81 BASIC Book*** (Newnes Microcomputer Books,
  **1982**), Appendix 3 — Programs for the ZX81, programa
  **13**, páginas **137–143**;
- o corpo do livro confere a mecânica: caixa 8×8 numerada
  de 1 a 32 no perímetro, **4 átomos** escondidos, raios de
  laser absorvidos (`*`), refletidos (`^`) ou que emergem
  por outra posição com letras pares; palpite errado custa
  **penalidade de 3 tiros**; desistir revela os átomos.

Anti-duplicado: título, slug `black-box` e variantes
(`blackbox`, com/sem hífen, tudo junto) e a fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres. A pasta reservada
`cogitado-dolphin-rat/` foi renomeada para `black-box/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 caixas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o cursor pelo tabuleiro 10×10
  (no joystick 1, as direções fazem o mesmo). Os cantos são
  bloqueados. **M** (ou fogo) age conforme a posição:
  - no **anel** (borda numerada de 1 a 32), atira um raio
    para dentro da caixa;
  - **dentro** da caixa, palpita que há um átomo na casa.
- O raio anda em linha reta, desvia de átomo vizinho na
  diagonal, é **absorvido** ao bater num átomo, **refletido**
  quando átomos dos dois lados (ou junto à entrada) o mandam
  de volta, e pode **sair** por outra posição do anel. O
  resultado fica marcado no anel: estrela para absorvido,
  marca dupla para refletido e cruz para o par entrada/saída,
  com as linhas de informação mostrando `ENTRA 22 SAI 12`,
  `ABSORVIDO` ou `REFLETIDO`.
- Atirar de novo na mesma entrada é recusado (“JA ATIROU
  AI!”) sem gastar tiro. Palpite certo marca o átomo e vale
  **100 pontos**; palpite errado marca a casa e custa a
  **penalidade de 3 tiros** do original. Cada tiro vale 10
  pontos de informação.
- **Nível (A):** fácil tem **3 átomos e 24 tiros**; normal,
  **4 átomos** (como o original) e **20 tiros**; difícil,
  **5 átomos e 18 tiros**. Os pinos à direita contam os
  tiros restantes e os da esquerda, os átomos achados.
- Achar todos os átomos abre a caixa e vale **300 pontos
  mais 10 por tiro restante**. Esgotar os tiros revela os
  átomos e custa uma vida.
- **Cota:** 2 caixas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, caixas/cota e vidas; as linhas
  de informação mostram o último resultado e
  `ATOMOS 2/4 T17` (achados/total e tiros restantes).

## Adaptações declaradas

- Do programa do livro vêm o título, a caixa 8×8 com anel
  de 32 posições, os 4 átomos do nível normal, os três
  destinos do raio (absorvido/refletido/sai com par de
  letras) e a penalidade de 3 tiros por palpite errado;
  são acréscimos do padrão da frente para partida solo
  curta: cursor único 10×10 (anel atira, dentro palpita,
  cantos bloqueados), tiro repetido recusado sem custo,
  níveis com 3/4/5 átomos e limite de tiros, cota de 2/3
  caixas, vidas, pontos, bônus, cena com caixa, anel,
  átomo decorativo e pinos de tiros/átomos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/black-box.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `black-box.wav` / `black-box.cas` | `black-box-basic.wav` / `black-box-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `black-box-mono.wav` / `black-box-mono.cas` | `black-box-mono-basic.wav` / `black-box-mono-basic.cas` |
| SG6 em blocos | `black-box-sg6.wav` / `black-box-sg6.cas` | `black-box-sg6-basic.wav` / `black-box-sg6-basic.cas` |

Na CG6, fundo azul, casas e textos amarelos, moldura e
marcas vermelhas, anel e átomos achados verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `black-box` | `$3C98` |
| `black-box-basic` | `$3E76` |
| `black-box-mono` | `$3C38` |
| `black-box-mono-basic` | `$3E16` |
| `black-box-sg6` | `$3C83` |
| `black-box-sg6-basic` | `$3E61` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  deduz os átomos só pelos resultados dos raios, eliminando
  os candidatos compatíveis (não lê o segredo) — fecha a
  cota de 2 caixas pelo teclado e uma caixa pelo joystick 1,
  além de tiro repetido recusado, palpite errado com
  penalidade de 3 tiros, canto bloqueado, pausa, cota 3 e
  derrota por tiros esgotados:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
