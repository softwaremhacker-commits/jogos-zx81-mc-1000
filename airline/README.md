# AIRLINE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 51 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Daley Thompson's Decathlon → Airline

A sequência 51 pedia *Daley Thompson's Decathlon*, mas **nenhuma
edição ZX81 dele se confirmou** nas descrições públicas
consultadas: o jogo da Ocean (1984) saiu para ZX Spectrum 48K,
Commodore 64, Amstrad CPC, Amiga e Atari ST, sem ZX81 (Wikipedia,
lista de plataformas; Centre for Computing History, que registra
as edições Spectrum e C64; V&A, que cataloga a edição Spectrum).
No lugar entra **Airline**, clássico de gestão com edição ZX81
confirmada e ainda não convertido (conferido nos slugs do
repositório — só há `air-traffic-control` —, nas pastas já
criadas da sequência 51 — `olympiade-zx81` — e sem repetir os
demais pedidos da sequência: Track & Field, Hyper Sports e
Combat School): *Airline* (CCS, 1982), para ZX81 16K, descrito
publicamente como a gestão da L-Air, que começa com £3 milhões e
tem 7 anos para elevar o ativo líquido a £30 milhões e tomar a
British Airways, decidindo quantos aviões operar, comprar ou
fretar, níveis de equipe, manutenção e seguro, contrato de
combustível e empréstimos, sob riscos de impostos, combustível
caro, voos cancelados, greves, sequestros, acidentes e
sabotagem, com previsão de passageiros, fretamento e balanço
(Sinclair Library, edição ZX81 16K da CCS; resenhas públicas da
época com as regras).

## O jogo

Presida a L-Air por até **7 anos**. Os valores são em centenas de
milhar de libras: caixa inicial **30** (= £3 milhões), meta de
ativo líquido **300** (= £30 milhões), DC10 a **100**.

A cada ano, com a **previsão de demanda** e o **preço do
fretamento** na tela, ajuste as decisões e feche o ano:

- **OPERAR** (1–8): aviões em operação; os que não forem da
  frota própria são fretados pelo preço do ano.
- **COMPRAR / VENDER**: DC10 a 100, revenda a 90.
- **EQUIPE / MANUT** (1–3): níveis baixos cancelam voos e
  aumentam o risco de imprevistos.
- **SEGURO** (0–3): amortece o prejuízo dos imprevistos.
- **COMBUST**: contrato fixo (preço estável e proteção contra a
  alta) ou livre (barato ou caro, conforme o ano).
- **EMPREST** (0–3): tranches de 50, juros de 12% ao ano sobre a
  dívida; caixa acima de 80 amortiza a dívida automaticamente.

Ao fechar o ano sai o **balanço**: receita (limitada pela
demanda), custos, lucro após imposto, caixa, dívida, ativo e o
**imprevisto do ano** — greve, sequestro, acidente (perde um
avião da frota), sabotagem, imposto extra, combustível caro ou
cancelamentos — com barra de progresso até a meta.

- **Ativo ≥ 300:** vitória, tomada da British Airways.
- **Ativo negativo:** a L-Air é liquidada.
- **7 anos sem a meta:** prazo esgotado.
- **Dificuldade ajustável no título** (tecla `A`, 1 a 3):
  demanda menor, fretamento mais caro e imprevistos mais
  frequentes.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a dificuldade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `I`/`A` sobe e desce o cursor entre os campos,
  `O`/`P` ajusta o valor, `M` ou espaço fecha o ano e continua
  do balanço.
- **Joystick 1:** cima/baixo move o cursor (baixo é a linha do
  `Q`), esquerda/direita ajusta, fogo fecha o ano e continua.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `airline.wav/.cas`, `airline-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `airline-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `airline-sg6*.wav/.cas` |

Na versão CG6 o céu é azul, o avião amarelo com cauda e asa
vermelhas e a pista verde. Na versão SG6 a tela é toda de blocos
(o pino A/S é global na porta $80, sem misturar texto com
blocos): placar e telas são desenhados em letras de bloco. **O
EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `airline.bin` | 9587 | $2673 |
| `airline-basic.bin` | 9340 | $2851 |
| `airline-mono.bin` | 9637 | $26A5 |
| `airline-mono-basic.bin` | 9390 | $2883 |
| `airline-sg6.bin` | 9761 | $2721 |
| `airline-sg6-basic.bin` | 9514 | $28FF |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas resumem as regras; os valores da
  economia (receita por avião, custos por nível, juros, imposto,
  depreciação, probabilidades e prejuízos dos imprevistos),
  operar no máximo 8 aviões, tranches de empréstimo de 50 e a
  amortização automática são valores próprios desta conversão,
  fiéis ao núcleo confirmado — L-Air de £3 milhões, 7 anos,
  meta de £30 milhões, operar/comprar/fretar, equipe,
  manutenção, seguro, combustível, empréstimos e os
  imprevistos citados.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar (ativo) espelhado nas
  variáveis do modo, IRQ da ROM não encadeada e tick próprio de
  368 Hz; matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só a linha do campo alterado e o avião do título).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
dificuldade 1→2→3→1, ajuda, início pelo teclado (ano 1, caixa
30, ativo 30), cursor e ajuste de campo com `I`/`A`/`O`/`P`, um
piloto que só observa variáveis e aperta teclas gerindo a L-Air
ano a ano (operar conforme a demanda, comprar DC10 com
empréstimo, equipe/manutenção no máximo) até tomar a British
Airways no ano 6 com ativo 357, em máquina fresca gestão
ruinosa (operar 8 sem equipe, manutenção nem seguro, dívida
máxima) liquidando a L-Air no ano 2, volta ao título e, em
outra máquina fresca, início pelo fogo do joystick, cursor com
`Q` (baixo do joystick 1) e `I`, ajuste e fechamento do ano 1
pelo joystick e continuação para o ano 2 — **24/24 verificações
em cada versão** (CG6, RG6 e SG6), com previews de título e de
jogo (balanço do ano 1) gerados do próprio teste e conferidos
visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
