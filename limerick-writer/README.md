# Limerick Writer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 310 da frente ZX 81 - MC 1000. Monte limeriques
de cinco versos: cada verso mostra o começo e a rima
pedida, e você escolhe, entre três palavras, a que rima.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Limerick Writer**, type-in **ZX81** (autor não
  localizado no sumário da edição);
- revista ***Sinclair User***, edição de **agosto de
  1982**, página **38**;
- o sumário da edição lista os type-ins como programas
  para ZX81 salvo indicação contrária, e Limerick Writer
  consta nessa seção, depois de Shuttle (p. 37) — a mesma
  edição de Bazooka (p. 31) e Air-Sea Attack (p. 32), já
  convertidos em sequências anteriores.

Anti-duplicado: slug `limerick-writer`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `the-lion-and-the-mouse/` foi renomeada para
`limerick-writer/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 limeriques), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada limerique tem **5 versos** no esquema **AABBA**:
  os versos 1, 2 e 5 rimam entre si, e os versos 3 e 4
  rimam entre si. A tela mostra o começo do verso
  (ex.: `BRILHAVA A ....`), o número do verso e a rima
  pedida (ex.: `V2 -ELA`) e **três palavras** candidatas.
- **O/P** (ou **A/Z**) escolhe a palavra, **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo. A palavra marcada com `>` é a escolhida.
- Palavra que rima: **50 pontos**, acende uma vela e
  avança o verso. Palavra que não rima: gasta uma
  tentativa, perde **5 segundos** e as opções são
  embaralhadas de novo.
- Completar o limerique vale **300 pontos** mais **2 por
  segundo** restante. São **8 limeriques** em português,
  sorteados sem repetir o anterior.
- **Nível:** fácil 90 s e 4 tentativas, normal 60 s e 3,
  difícil 40 s e 2. Acabar o tempo ou as tentativas custa
  uma vida.
- **Cota:** 2 limeriques (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, limeriques/cota, vidas e tempo
  restante.

## Adaptações declaradas

- Do original vem a ideia de escrever limeriques no
  ZX81; os poemas, as rimas, as palavras candidatas e
  toda a partida (níveis, tentativas, relógio, vidas,
  cota, pontos e bônus) são acréscimos do padrão da
  frente para partida solo curta.
- Os 8 limeriques são novos, em português sem acentos,
  com versos curtos para caber na tela; as palavras que
  não rimam vêm de outras famílias de rima (-AO, -INHA,
  -EU, -OR, -ADA, -ECO, -ATO, -ELA, -INO, -UZ, -AR,
  -ETA), nunca da família pedida.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/limerick-writer.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `limerick-writer.wav` / `limerick-writer.cas` | `limerick-writer-basic.wav` / `limerick-writer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `limerick-writer-mono.wav` / `limerick-writer-mono.cas` | `limerick-writer-mono-basic.wav` / `limerick-writer-mono-basic.cas` |
| SG6 em blocos | `limerick-writer-sg6.wav` / `limerick-writer-sg6.cas` | `limerick-writer-sg6-basic.wav` / `limerick-writer-sg6-basic.cas` |

Na CG6, fundo azul, folha e textos amarelos, velas,
pena e palavra escolhida vermelhos, mesa verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 e as linhas de texto alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `limerick-writer` | `$38F1` |
| `limerick-writer-basic` | `$3ACF` |
| `limerick-writer-mono` | `$381C` |
| `limerick-writer-mono-basic` | `$39FA` |
| `limerick-writer-sg6` | `$385E` |
| `limerick-writer-sg6-basic` | `$3A3C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a opção certa, escolhe a palavra que rima e completa
  os limeriques — fecha a cota de 2 pelo teclado e um
  limerique pelo joystick 1, além de palavra errada com
  tentativa e 5 s gastos, pausa, cota 3 e derrota por
  tentativas no difícil:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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
