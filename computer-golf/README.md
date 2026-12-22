# Computer Golf — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 356 da frente ZX 81 - MC 1000. Golfe visto de
cima num campo de grade: gire a mira, regule a força da
tacada e emboche a bola desviando de árvores, água e
areia, com o vento empurrando as tacadas longas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pigeon and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Computer Golf**, de **Grahame Chidwick**, type-in
  **ZX81 1K**;
- revista ***ZX Computing***, edição de **junho/julho de
  1983**, página **106**, na seção **The ZX81 At Play**;
- o sumário da edição confirma a seção de jogos para o
  ZX81 1K na p. 106 (Grahame Chidwick, Zalcariya Ahad e
  J D Almond), e o índice de type-ins da revista registra
  Computer Golf como jogo ZX81 nessa página.

Anti-duplicado: slug `computer-golf`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Golf,
Championship Golf, Pro-Am Golf Putting e Tee for One são
outros jogos, já convertidos. O candidato Drop-Out (ZX
Computing, outubro/novembro de 1983, p. 130) foi
abandonado porque outro conversor da sequência 356
reivindicou o slug `drop-out/` antes. A pasta reservada
`cogitado-pigeon-dog/` foi renomeada para `computer-golf/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 voltas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** gira a mira pelas 8 direções (E, NE, N, NO, O,
  SO, S, SE), **A/Z** regula a força de 1 a 10 e **M** (ou
  fogo) dá a tacada. No joystick 1, esquerda/direita gira
  a mira, cima/baixo regula a força e o fogo bate. A linha
  de mensagem mostra mira e força (ex.: `MIRA SE FORCA 4`)
  e o marcador ao lado da bola aponta a direção.
- A bola voa célula a célula na grade 20×10: **árvore**
  bloqueia o voo, cair na **água** custa +1 tacada e a
  bola volta ao ponto anterior, cair na **areia** limita a
  força da tacada seguinte a 4, e o **buraco** só aceita a
  bola com sobra de voo de até 1 — com força demais ela
  passa por cima da bandeira.
- **Vento** leste/oeste (mostrado como `VENTO L`/`VENTO O`
  ou `CALMO`) soma ou tira 1 passo das tacadas com
  componente horizontal.
- Cada **volta** tem **3 buracos**, par 4 ou 5 conforme o
  campo sorteado (tee à esquerda, bandeira à direita,
  árvores, lago, areia e mato sorteados). O limite de
  tacadas por buraco é par+5 no fácil (sem vento, menos
  árvores), par+4 no normal e par+3 no difícil (vento
  sempre, mais árvores). Estourar o limite custa uma vida
  e reinicia a volta.
- Embocar vale 100 pontos mais 30 por tacada abaixo do
  par; fechar a volta vale 200.
- **Cota:** 2 voltas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, voltas/cota e vidas; as linhas
  de informação mostram buraco e par (`BURACO 1/3 P4`) e
  tacadas/limite e vento (`TAC 2/9 CALMO`).

## Adaptações declaradas

- Do original vêm o título, o tema de golfe e o formato de
  type-in ZX81 1K; o campo em grade 20×10, a mira em 8
  direções, a força 1–10, árvores/água/areia/mato, o vento
  leste/oeste, a volta de 3 buracos com par 4/5, o limite
  de tacadas por nível, os níveis, a cota de 2/3 voltas,
  vidas, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta, recriados sem copiar listagem,
  arte ou código.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/computer-golf.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `computer-golf.wav` / `computer-golf.cas` | `computer-golf-basic.wav` / `computer-golf-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `computer-golf-mono.wav` / `computer-golf-mono.cas` | `computer-golf-mono-basic.wav` / `computer-golf-mono-basic.cas` |
| SG6 em blocos | `computer-golf-sg6.wav` / `computer-golf-sg6.cas` | `computer-golf-sg6-basic.wav` / `computer-golf-sg6-basic.cas` |

Na CG6, campo verde, textos e areia amarelos, árvores,
bandeira e mira vermelhas, água azul e o green contornado
em amarelo. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `computer-golf` | `$3702` |
| `computer-golf-basic` | `$38E0` |
| `computer-golf-mono` | `$36DA` |
| `computer-golf-mono-basic` | `$38B8` |
| `computer-golf-sg6` | `$35D9` |
| `computer-golf-sg6-basic` | `$37B7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  bola, bandeira, obstáculos e vento e busca por BFS a
  sequência de mira/força que emboca dentro do limite —
  fecha a cota de 2 voltas pelo teclado e uma volta pelo
  joystick 1, além de mira/força, Q inerte, pausa, cota 3 e
  derrota por limite de tacadas:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
