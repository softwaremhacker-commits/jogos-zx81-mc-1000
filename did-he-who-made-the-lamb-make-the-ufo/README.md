# Did He Who Made the Lamb Make the UFO? — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 327 da frente ZX 81 - MC 1000. No pasto à noite,
o pastor recolhe os 3 cordeiros perdidos e os leva ao
curral antes que o tempo acabe, fugindo dos UFOs que
perseguem você entre as cercas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hart and the
Hunter”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Did He Who Made the Lamb Make the UFO?**, de
  **Tim Hartnell**, listagem para o **ZX81**;
- livro ***Making the Most of Your ZX81*** (Reston, 1981),
  página **71**, na seção “Let the Games Begin”;
- o sumário da obra confere o título e a página. Da mesma
  obra, *Number Crunching* (p. 22) foi descartado por ser
  próximo demais do *Number Cruncher* já convertido.

Anti-duplicado: slug
`did-he-who-made-the-lamb-make-the-ufo`, título, variantes
com e sem hífen e a fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas `sequencia-*/`
— livres (*UFO*, da Protek, já convertido, é outro jogo de
outra fonte). A pasta reservada `cogitado-hart-hunter/` foi
renomeada para `did-he-who-made-the-lamb-make-the-ufo/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 resgates), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o pastor pela grade 16×8 do pasto
  (no joystick 1, as quatro direções). **M** (ou fogo)
  acende o lampião.
- Cada resgate tem **3 cordeiros** perdidos entre as cercas.
  Recolher um cordeiro vale **50 pontos**. Com os 3, o
  **curral** no canto inferior direito recebe o rebanho:
  concluir o resgate vale **100 mais o tempo restante**.
  Tentar o curral sem os cordeiros só avisa que faltam
  cordeiros.
- Os **UFOs** perseguem o pastor (com um passo aleatório de
  vez em quando). Ser pego custa uma vida e volta ao começo
  do resgate, mantendo os cordeiros. Se o **tempo esgotar**,
  custa uma vida e o resgate recomeça.
- O **lampião** (6 por resgate) paralisa os UFOs por alguns
  segundos e espanta para longe os que estiverem perto,
  valendo **30 pontos** por UFO espantado.
- O **nível** muda o número e a velocidade dos UFOs e o
  tempo de cada resgate: fácil **2 UFOs/90 s**, normal
  **3/75 s**, difícil **4/60 s**.
- **Cota:** 3 resgates (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, resgates/cota e vidas; as linhas
  de informação mostram cordeiros, tempo, lampiões e UFOs.

## Adaptações declaradas

- O título vira um pasto cercado 16×8 com 3 mapas que se
  alternam a cada resgate, cordeiros em lugares sorteados,
  curral de saída e UFOs perseguidores — partida solo curta
  no padrão da frente.
- Lampião que paralisa e espanta, tempo por resgate, cota
  de 3/5 resgates, níveis com UFOs e tempo, vidas, pontos e
  bônus são acréscimos do padrão da frente. Do original vêm
  o título — o cordeiro e o UFO — e a listagem ZX81.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C
(`src/did-he-who-made-the-lamb-make-the-ufo.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `did-he-who-made-the-lamb-make-the-ufo.wav` / `.cas` | `did-he-who-made-the-lamb-make-the-ufo-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `did-he-who-made-the-lamb-make-the-ufo-mono.wav` / `.cas` | `did-he-who-made-the-lamb-make-the-ufo-mono-basic.wav` / `.cas` |
| SG6 em blocos | `did-he-who-made-the-lamb-make-the-ufo-sg6.wav` / `.cas` | `did-he-who-made-the-lamb-make-the-ufo-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul de noite, cercas verdes, pastor e UFOs
vermelhos, cordeiros amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade e
  as linhas de painel alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `did-he-who-made-the-lamb-make-the-ufo` | `$37C5` |
| `did-he-who-made-the-lamb-make-the-ufo-basic` | `$39A3` |
| `did-he-who-made-the-lamb-make-the-ufo-mono` | `$37F4` |
| `did-he-who-made-the-lamb-make-the-ufo-mono-basic` | `$39D2` |
| `did-he-who-made-the-lamb-make-the-ufo-sg6` | `$3757` |
| `did-he-who-made-the-lamb-make-the-ufo-sg6-basic` | `$3935` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade, busca os cordeiros e o curral fugindo dos UFOs
  e acendendo o lampião — fecha a cota de 3 resgates pelo
  teclado e um resgate pelo joystick 1, além de lampião,
  vida extra na metade da cota, pausa, cota 5 e derrota
  esperando os UFOs pegarem:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
