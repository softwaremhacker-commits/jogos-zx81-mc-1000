# Salvador — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 301 da frente ZX 81 - MC 1000. Com o cursor
de desenho do Salvador, pinte o contorno-alvo em
pontos sem deixar borrões: o pincel pinta ao andar, a
borracha apaga, e a tinta é limitada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and
the Lion”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por uma listagem ZX81 confirmada ainda não
convertida:

- **Salvador**, listagem ZX81 de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81***
  (Creative Computing Press, 1982; copyright UK 1981),
  página **109**, na seção de jogos extras de 1K;
- o corpo da edição confere a mecânica: programa de
  desenho mais flexível que o Artist, cursor movido
  pelas teclas **5, 6, 7 e 8**, e a tecla **0**
  alternando entre desenhar e apagar.

Anti-duplicado: slug `salvador`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. A pasta reservada
`the-dog-and-the-lion/` foi renomeada para `salvador/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 quadros),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** e **A/Z** movem o cursor na tela 20×10
  (segurar repete). Com o **pincel** ligado, entrar
  numa célula pinta; com a **borracha**, entrar apaga.
  **M** (ou fogo) e a tecla **0** alternam entre
  pincel e borracha, como no original. No joystick 1,
  as direções e o fogo fazem o mesmo.
- Os **pontos** formam o contorno-alvo do quadro
  (casa, barco, árvore, peixe, coração, foguete, em
  rodízio). Pintar ponto do alvo vale 10; pintar fora
  é **borrão** e tira 5. Apagar devolve a tinta:
  apagar borrão devolve também os 5 pontos, apagar o
  alvo tira os 10.
- **Pintar gasta 1 de tinta.** A tinta inicial é o
  tamanho do alvo mais 40/25/12 conforme o nível.
  Quadro pronto é todos os pontos pintados e **zero
  borrões**. **10 borrões** arruínam o quadro e
  custam uma vida; tinta zerada sem saída também.
- **Cota:** 2 quadros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante,
  além de 200 mais o dobro da tinta que sobrou por
  quadro.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas; as
  linhas de informação mostram quadro e pintados/alvo
  (`Q1 PINTA 22/44`) e tinta/borrões
  (`TINTA 62 BOR 0`).

## Adaptações declaradas

- O desenho livre do original virou partida solo
  curta no padrão da frente: contorno-alvo em pontos,
  tinta limitada por nível, borrões com limite, cota
  de quadros, vidas, pontos e bônus. Do original vêm
  o cursor de desenho e a alternância
  desenhar/apagar pela tecla 0.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1) no
  lugar das teclas 5, 6, 7 e 8 do original; a tecla 0
  continua alternando pincel e borracha.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/salvador.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `salvador.wav` / `salvador.cas` | `salvador-basic.wav` / `salvador-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `salvador-mono.wav` / `salvador-mono.cas` | `salvador-mono-basic.wav` / `salvador-mono-basic.cas` |
| SG6 em blocos | `salvador-sg6.wav` / `salvador-sg6.cas` | `salvador-sg6-basic.wav` / `salvador-sg6-basic.cas` |

Na CG6, tela amarela, pontos do alvo e borracha
verdes, tinta e moldura azuis, cursor e borrões
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `salvador` | `$3648` |
| `salvador-basic` | `$3826` |
| `salvador-mono` | `$35F2` |
| `salvador-mono-basic` | `$37D0` |
| `salvador-sg6` | `$36C1` |
| `salvador-sg6-basic` | `$389F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê alvo e pintura e busca em largura a célula
  seguinte — fecha a cota de 2 quadros pelo teclado e
  um quadro pelo joystick 1, além de borrão, borracha,
  tecla 0, pausa, cota 3 e derrota por 10 borrões:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
