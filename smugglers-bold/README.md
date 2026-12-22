# Smugglers Bold — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 360 da frente ZX 81 - MC 1000. Contrate dois
companheiros e atravesse as cavernas de Penzance atrás de
tesouro: baús, mapa, gênio e sacos de prata de um lado;
fantasma, troll de areia, lobo e gás venenoso do outro.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Traveller and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Smugglers Bold**, aventura **ZX81 16K**;
- livro ***49 Explosive Games for the ZX81***, editado por
  **Tim Hartnell** (Interface, **1981**), páginas **62–67**;
- o corpo do livro confere a mecânica: explorar um sistema
  de cavernas em Penzance com dois companheiros escolhidos
  de uma lista (custo, força e poder mágico), procurando
  tesouro; os achados incluem baú, fantasma de Long John
  Silver, mapa do tesouro que pode ter apagado, troll de
  areia que rouba esmeraldas, garrafa com gênio, lobo,
  gás venenoso e sacos para abrir (prata, ouro e gemas, ou
  areia e aranhas); sair depois da caverna 39 com o tesouro
  fecha a aventura, com placar pelo tesouro, força e magia.

Anti-duplicado: slug `smugglers-bold`, título e fonte
livro+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Sun King e Geography Test, livres no sumário
de *Sinclair Programs* de junho de 1984, são da coluna
Spectrum no corpo da edição. A pasta reservada
`cogitado-traveller-dog/` foi renomeada para
`smugglers-bold/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo do livro, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 expedições), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **Contratação:** com caixa de **220**, escolha **2 dos 5**
  companheiros com **O/P/A/Z** e confirme com **M** (ou
  fogo): Morgal ($100, força 12), Merlin ($47, força 2,
  magia 10), Mumble ($83, força 6, magia 6), Nackto ($30,
  força 5, magia 2) e Minmuk ($64, força 3, magia 8). Você
  começa com força 6 e magia 2, somadas às da turma.
- **Cavernas 1 a 40:** cada caverna tem um achado — vazia,
  **baú**, **fantasma**, **mapa**, **troll de areia**,
  **garrafa**, **lobo**, **gás** ou **sacos**. **M** (ou
  fogo) mexe no achado uma vez: tesouro para quem tem força
  ou magia para o teste; fantasma, lobo, gás e aranhas
  tiram força; o troll rouba tesouro de quem tem pouca
  magia; o gênio devolve força e tesouro.
- **Saídas O/P/A/Z:** leste avança **2** cavernas, oeste e
  sul avançam **1**, e o norte é atalho de **3**, mas tira
  **2 de força**. Saídas comuns podem ter **desabamento**
  (−1 de força; chance 6/12/18% conforme o nível).
- **Meta:** passar da caverna **40** fecha a expedição
  (400 pontos, metade do tesouro e 5 por movimento
  restante). Força zero ou fim dos movimentos
  (**60/50/40** conforme o nível) custa uma vida.
- **Cota:** 2 expedições (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, expedições/cota e vidas; as
  linhas de informação mostram caverna/meta e tesouro,
  força e magia (`T450 F18 M8`).

## Adaptações declaradas

- Caixa inicial de 220, custos e atributos próprios dos 5
  companheiros (nomes do livro, valores recriados), um
  achado por caverna mexido com M, saídas com passos de 1
  a 3 cavernas (norte perigoso), desabamentos, limite de
  movimentos por nível, cota de 2/3 expedições, níveis,
  vidas, pontos e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm Penzance, os
  dois companheiros contratados por custo/força/magia, os
  achados (baú, fantasma, mapa, troll, garrafa, lobo, gás
  e sacos) e a saída depois da caverna 39 com o tesouro.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/smugglers-bold.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `smugglers-bold.wav` / `smugglers-bold.cas` | `smugglers-bold-basic.wav` / `smugglers-bold-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `smugglers-bold-mono.wav` / `smugglers-bold-mono.cas` | `smugglers-bold-mono-basic.wav` / `smugglers-bold-mono-basic.cas` |
| SG6 em blocos | `smugglers-bold-sg6.wav` / `smugglers-bold-sg6.cas` | `smugglers-bold-sg6-basic.wav` / `smugglers-bold-sg6-basic.cas` |

Na CG6, caverna azul, paredes e perigos vermelhos, turma,
tesouro, morcegos e textos amarelos, chão e baús verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `smugglers-bold` | `$3C68` |
| `smugglers-bold-basic` | `$3E46` |
| `smugglers-bold-mono` | `$3C0B` |
| `smugglers-bold-mono-basic` | `$3DE9` |
| `smugglers-bold-sg6` | `$3C55` |
| `smugglers-bold-sg6-basic` | `$3E33` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  contrata Morgal e Mumble, mexe no achado de cada caverna
  e sai a leste — fecha a cota de 2 expedições pelo teclado
  e uma expedição pelo joystick 1, além de contratação,
  caixa/força/magia, Q inerte, pausa, cota 3 e derrota
  pelo atalho norte com a turma fraca:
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
