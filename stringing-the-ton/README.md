# Stringing the Ton — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 304 da frente ZX 81 - MC 1000. Ponha sinais de
mais e de menos nos vãos entre os dígitos — ou deixe o vão
vazio para juntar os dígitos — até o total dar exatamente
100, o “ton” (o século, na gíria do críquete).

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (o enigma
do lobo, da cabra e do repolho é outro programa, já
convertido na frente). Pela regra de troca, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Stringing the Ton**, type-in **ZX81** (pelo menos 4K de
  RAM), capítulo 4 do livro ***Computer Puzzles for Spectrum
  & ZX81***, de **Ian Stewart e Robin Jones**, Shiva
  Publishing, **1982**, página **15**;
- o corpo da edição confere a mecânica: a tela mostra os
  nove dígitos 1 a 9 com espaços entre eles e uma seta num
  espaço; move-se a seta e inserem-se nos espaços os sinais
  **+** e **−** (ou removem-se), os espaços vazios são
  ignorados ao calcular — `1+2 3+4 5+6+7+8−9` vale
  `1+23+45+6+7+8−9 = 81` — e aperta-se **P** para conferir
  se o total chegou a 100. O livro traz a versão ZX81
  primeiro e a de Spectrum como modificação dela.

Anti-duplicado: slug `stringing-the-ton`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia — livres. Um primeiro substituto
cogitado, Cat-Swap (capítulo 3 do mesmo livro), colidiu com
a pasta de outro conversor da mesma sequência e foi
abandonado, como manda o brief. A pasta reservada
`the-goat-and-the-wolf/` foi renomeada para
`stringing-the-ton/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 centenas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o cursor entre os 8 vãos entre os dígitos.
  **M** (ou fogo) gira o sinal do vão: vazio (junta os
  dígitos) → **+** → **−** → vazio. Cada giro conta um
  toque. A linha de mensagem mostra o vão e o sinal (ex.:
  `VAO 7: +`).
- **A/Z** (ou cima/baixo do joystick) **confere** o total,
  como o P do original, sem contar toque: se der 100, a
  centena está feita; se não, a mensagem diz quanto deu
  (ex.: `DEU 81 TENTA`; totais enormes viram `DEU MUITO!`).
- **Sequências** a cada centena, sempre com meta 100:
  **123456789** (par 5 toques; ex.: `123-45-67+89`),
  **987654321** (par 5), **135792468** (par 5),
  **246813579** (par 5) e **918273645** (par 8). Os pares
  foram conferidos por busca exaustiva dos 3^8 arranjos de
  sinais, contando os giros para pôr cada sinal.
- **Nível** muda o limite de toques por centena: par+25 no
  fácil, par+18 no normal e par+10 no difícil. Estourar o
  limite com a expressão ainda errada custa uma vida e a
  sequência recomeça; se o último toque deixar o total em
  100, ainda dá para conferir e valer.
- **Pontos:** 300 mais 10 por toque que sobrar do limite a
  cada centena.
- **Cota:** 3 centenas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, centenas/cota e vidas; as linhas
  de informação mostram meta e par (`META 100 PAR 5`) e
  toques e sinais postos (`TOQUES 8/30 S3`).

## Adaptações declaradas

- A sequência única 1 a 9 do original virou a escada de
  cinco sequências acima (a primeira é a do livro, com o
  mesmo objetivo de 100), para a cota de 3/5 centenas do
  padrão da frente.
- Girar o sinal com um botão só (vazio → + → −), conferir
  com A/Z ou cima/baixo em vez do P, limite de toques por
  nível, pontos, vidas, vida extra na metade e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm os dígitos com vãos, juntar ao deixar
  vazio, a meta 100 e o conferir separado de pôr sinais.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/stringing-the-ton.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stringing-the-ton.wav` / `stringing-the-ton.cas` | `stringing-the-ton-basic.wav` / `stringing-the-ton-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stringing-the-ton-mono.wav` / `stringing-the-ton-mono.cas` | `stringing-the-ton-mono-basic.wav` / `stringing-the-ton-mono-basic.cas` |
| SG6 em blocos | `stringing-the-ton-sg6.wav` / `stringing-the-ton-sg6.cas` | `stringing-the-ton-sg6-basic.wav` / `stringing-the-ton-sg6-basic.cas` |

Na CG6, fundo azul, dígitos e textos amarelos, sinais
vermelhos, pontos de vão e muro verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `stringing-the-ton` | `$35E2` |
| `stringing-the-ton-basic` | `$37C0` |
| `stringing-the-ton-mono` | `$3563` |
| `stringing-the-ton-mono-basic` | `$3741` |
| `stringing-the-ton-sg6` | `$365E` |
| `stringing-the-ton-sg6-basic` | `$383C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  resolve cada sequência por busca exaustiva dos sinais a
  partir dos dígitos e sinais lidos da memória — fecha a
  cota de 3 centenas pelo teclado (123456789, 987654321 e
  135792468), uma centena pelo joystick 1 e a derrota por
  limite de toques, além de conferir errado sem contar
  toque, girar +/−/vazio, pausa, cota 5 e Q inerte:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
