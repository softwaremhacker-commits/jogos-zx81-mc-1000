# Lining Up Numbers — MC-1000

Preparado por Marcelo Coelho Silva.

Conversão ZX 81 → MC-1000, sequência 381, item 1/4.

## Origem e troca declarada

O cogitado era **"The Electrician and the Rat"**. Nas buscas não foi
localizada nenhuma edição ZX81/TS1000 confirmada desse título — é
conto/fábula clássica, sem jogo ZX81 localizado. Aplicada a regra de
troca, o substituto é um type-in ZX81 confirmado ainda não convertido:

- **Lining Up Numbers**, de **Nick Godwin**, publicado em
  **ZX Computing, agosto/setembro de 1982, pp. 73–74** (sumário p. 74).
- O corpo da edição confirma a rotina em BASIC ZX81 (SCROLL, STR$,
  TAB): alinhar uma lista de números decimais pela vírgula, imprimir
  com duas casas decimais e somar a coluna com o total alinhado. O
  programa aceita cinco números, soma e imprime alinhado.

Nenhuma listagem, código, arte ou ROM do original foi copiada; a
mecânica foi recriada e as adaptações estão declaradas abaixo.

## Anti-duplicado

- Slug `lining-up-numbers`, título e variantes (com hífen, com espaço
  e tudo junto, `liningupnumbers`) livres no catálogo
  (`CATALOGO-ZX81.md`), no `repo/` e em todas as pastas `sequencia-*/`
  na conferência feita antes de renomear a pasta reservada.
- Fonte + edição + página (ZX Computing, ago/set 1982, pp. 73–74)
  também livres. "Decimal Justification" (ZX81 Pocket Book, p. 65),
  já convertido em sequência anterior, é título e fonte distintos.
- Candidatos descartados na triagem: Clearance e Generate (Spectrum
  no corpo da edição, apesar do sumário), Cover the Box (variante de
  Shut the Box, já convertido), Stopwatch e Tourist Trap (ZX80 no
  corpo), Alphabet Sort, Sink the Bismarck, Space Shootdown, Alley
  Driver e 3-Dimensional Cubes (já convertidos) e variantes de Bar
  Chart/Factors/Reaction/Horse Race/Biorhythms já convertidos.
- Nenhum irmão da sequência 381 reivindicou este substituto
  (irmãos: `finding-factors-of-numbers`, `the-jungle`,
  `isosceles-triangle`).

## Como jogar

Some a coluna de **5 valores** alinhados pela vírgula decimal e
escolha, entre **4 cartões**, o total certo com duas casas decimais.

- **O/P** e **A/Z** movem o cursor entre os cartões; **M** confirma.
  Quem começa escolhe o controle: teclado (M/ENTER) ou joystick 1
  (fogo/direções), sem misturar os dois. **Q** é inerte no teclado.
- Cartão errado sai do jogo (vira "ERRADO"), custa **50 pontos** e
  **5 segundos**; tentar o mesmo cartão de novo avisa "JA TENTOU!".
- Tempo esgotado custa uma vida. São **3 vidas**, com **vida extra na
  metade da cota**.
- Acerto vale **100 pontos + 2 por segundo restante**. Fechar a cota
  dá bônus de **300 + 100 por vida** restante.
- Distratores: total +1.00, total −0.10 e total +10.00, com a posição
  do cartão certo sorteada a cada coluna.

### Título

- **A** — nível: fácil (valores até 99.99, 60 s por coluna), normal
  (até 499.99, 50 s) e difícil (até 499.99 com um valor negativo,
  40 s).
- **B** — cota: **6 ou 10 colunas**.
- **H** — ajuda.
- **ENTER/M** joga no teclado; joystick 1 também começa.
- Pausa com **ESPAÇO**; na pausa, **ENTER** volta, **R** recomeça e
  **T** volta ao título.

## Adaptações declaradas

- A rotina utilitária original (alinhar e somar) virou jogo de soma
  mental contra o relógio, com cartões de total, distratores, vidas,
  cota, níveis e pontuação — nada disso existia no type-in.
- Os cinco valores por coluna e as duas casas decimais seguem o
  programa original; o ponto decimal é usado na tela no lugar da
  vírgula, por ser o glifo disponível na fonte do jogo.
- Cena de livro-caixa (coluna, guia da vírgula, moedas, lápis e livro)
  desenhada do zero para o MC-1000.
- Na versão SG6 os cinco valores são mostrados em duas colunas de
  blocos (3 + 2) para caberem legíveis na tela de blocos, sem misturar
  texto; o placar também é em blocos.

## Versões e fitas

Mesmo fonte C (`src/lining-up-numbers.c`), três modos de vídeo, cada
um em gaming/TLOAD e em reserva BASIC — 6 builds, 12 arquivos
WAV/CAS, mais `.bin` e `.map` de cada build:

| Build | Vídeo | Carga |
|---|---|---|
| `lining-up-numbers` | CG6 colorida | gaming/TLOAD |
| `lining-up-numbers-basic` | CG6 colorida | reserva BASIC |
| `lining-up-numbers-mono` | RG6 preto sobre branco (`-DMONO`) | gaming/TLOAD |
| `lining-up-numbers-mono-basic` | RG6 preto sobre branco | reserva BASIC |
| `lining-up-numbers-sg6` | SG6 blocos (`-DSG6`) | gaming/TLOAD |
| `lining-up-numbers-sg6-basic` | SG6 blocos | reserva BASIC |

Compilado com z88dk `+mc1000` (o do Freeway), `-Cz--audio
-Cz--fast`. Gaming mode com IRQ própria, matriz de teclado pelo
AY-3-8910 com reg7 reescrito e desenho incremental. Reconstruir com
`./build.sh`.

### BSS_END dos 6 builds (todos < $4000)

| Build | BSS_END |
|---|---|
| CG6 gaming | $34E1 |
| CG6 BASIC | $36BF |
| RG6 gaming | $3472 |
| RG6 BASIC | $3650 |
| SG6 gaming | $3311 |
| SG6 BASIC | $34EF |

## Testes

Smoke test sem pokes em `tests/smoke_z80.py`, verde nas três versões
(título A/B/H, ajuda, erro em cartão, metade da cota com vida extra,
cota 6 completa com bônus, cota 10, nível difícil com negativo,
timeout, pausa ESPAÇO com ENTER/R/T, joystick 1 com Q=baixo e derrota
por vidas):

- CG6: **101/101**
- RG6: **102/102** (base + 1, checagem extra de preto sobre branco)
- SG6: **101/101**

Previews conferidos visualmente: `preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

## Ressalvas

- Testado em emulador (smoke Z80); sem teste em hardware real nem no
  MAME4droid registrado.
- Os WAV foram gerados com `-Cz--fast`; em hardware real, se a carga
  falhar, regerar sem `--fast`.
- Na SG6 a decoração do livro-caixa é omitida para os valores caberem
  legíveis em blocos; a mecânica é idêntica.
