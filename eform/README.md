# Eform — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 368 da frente ZX 81 - MC 1000. A impressora
matemática pede um número e você escolhe o cartão com o
E-form certo: mantissa com 3 algarismos significativos e
expoente de dois dígitos, como `4.52E-04` — e `E00`
quando o expoente é zero.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Eagle and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Eform** (“EFORM”), de **David Roberts**, type-in
  utilitário em BASIC;
- revista ***ZX Computing***, edição de **abril/maio de
  1985**, página **114**;
- o índice de type-ins da revista registra o programa
  como `[U/1S/B]` (utilitário, ZX81 e Spectrum, BASIC) e
  o corpo da edição diz que a rotina pode ser convertida
  para o ZX81: ela imprime qualquer número em formato E
  (notação científica), com o expoente sempre em dois
  dígitos (`E+09` em vez do `E9` da ROM Sinclair) e
  `E00` para expoente zero.

Anti-duplicado: slug `eform`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `e-form`, `e form` e `e format` — livres.
Candidatos descartados: Calculating VAT (colide com o
VAT já convertido), Circle (já há The Circle Game),
Fireman (já há The Fireman), Currency Conversion (já há
Currency Converter) e Conversion (vários títulos
Conversion já convertidos). A pasta reservada
`cogitado-eagle-rat/` foi renomeada para `eform/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- O pedido aparece no topo (ex.: `164200`, `0.0004523`
  ou, no difícil, `4.523E-4 SINCL`), com o tempo e
  `ALG 3` (3 algarismos significativos). **O/P** e **A/Z**
  movem o cursor entre os 4 cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo. O cartão escolhido fica vermelho e sublinhado.
- Só um cartão é o E-form certo. Os outros são os erros
  clássicos: mantissa não normalizada (`16.4E+04`),
  sinal do expoente trocado (`1.64E-05`) e último
  algarismo errado por não arredondar o quarto
  algarismo (`1.65E+05` para 164200, cujo certo é
  `1.64E+05`).
- **Níveis:** fácil, expoente positivo de 2 a 5 sem
  arredondamento para cima e 30 s por pedido; normal,
  expoente negativo, zero (`E00`) ou grande (6 a 8), com
  arredondamento e 25 s; difícil, expoente de -9 a 9,
  sempre arredondando, pedido às vezes no formato
  Sinclair de um dígito e 20 s, com os dígitos do
  expoente piscando na impressora.
- Acerto vale 50, mais 25 por nível, mais os segundos
  restantes. Erro ou tempo esgotado custa uma vida e
  mostra o cartão certo (`ERA 1.64E+05`). O **borrão de
  tinta** cruza a tela de tempos em tempos e rouba 5 s
  do relógio ao chegar ao rolo de fita.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as
  linhas de informação mostram o pedido e o tempo.

## Adaptações declaradas

- Do original vêm o título, o autor, a fonte e a ideia
  central: imprimir em formato E com expoente de dois
  dígitos e `E00` para zero. O jogo de cartões — pedido
  decimal ou Sinclair, 3 algarismos significativos,
  arredondamento do quarto algarismo, três erros
  clássicos, borrão que rouba tempo, níveis, vidas,
  pontos e cota de 6/10 acertos — é acréscimo do padrão
  da frente para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/eform.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `eform.wav` / `eform.cas` | `eform-basic.wav` / `eform-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `eform-mono.wav` / `eform-mono.cas` | `eform-mono-basic.wav` / `eform-mono-basic.cas` |
| SG6 em blocos | `eform-sg6.wav` / `eform-sg6.cas` | `eform-sg6-basic.wav` / `eform-sg6-basic.cas` |

Na CG6, fundo azul, impressora e cartões amarelos,
tinta e pedido vermelhos, papel verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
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
| `eform` | `$3CD9` |
| `eform-basic` | `$3EB7` |
| `eform-mono` | `$3C68` |
| `eform-mono-basic` | `$3E46` |
| `eform-sg6` | `$3C0C` |
| `eform-sg6-basic` | `$3DEA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o cartão certo, fecha a cota de 6 acertos pelo
  teclado e acerta pelo joystick 1, além de erro, borrão
  roubando 5 s, tempo esgotado, pausa, cota 10, nível
  difícil e derrota:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre
    branco);
  - SG6: **102/102**.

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
