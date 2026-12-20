# AUTOCHEF — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 49 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Raid over Moscow → Autochef

A sequência 49 pedia *Raid over Moscow*, mas **nenhuma edição
ZX81 dele se confirmou** nas descrições públicas consultadas: as
plataformas confirmadas são Amiga, Amstrad CPC, Apple II, Atari
8-bit, BBC Micro, Commodore 64, Plus/4 e ZX Spectrum 48K
(Wikipedia; Sinclair Library/ZXDB, U.S. Gold, 1985). No lugar
entra **Autochef**, clássico com edição ZX81 confirmada e ainda
não convertido (conferido nos slugs do repositório, nas pastas já
criadas da sequência 49 — inclusive *Airline*, reservada por
outro agente da sequência — e sem repetir os demais pedidos da
sequência: Beach Head, Ghostbusters e Impossible Mission): jogo
da **CCS, de 1982, para ZX81 16K** (Sinclair Library; resenhas da
época dizendo que Airline e Autochef rodam no ZX81 16K; lista de
jogos do ZX81), descrito publicamente assim — o jogador é o
diretor de uma rede de restaurantes, começa com **£1 milhão** e
deve elevar o ativo líquido a **£25 milhões** para assumir a
**Trust House Forte** no menor tempo, decidindo o **tipo de casa**
(viagem, fast food, cafeteria, restaurante — margem bruta maior
em cafeterias e restaurantes, até **9 unidades**),
aluguel/franquia, **preço do cardápio**, compra de **lotes** de
comida e vinho com desconto, **publicidade**, **salários**,
**empréstimos** e dividendos, com pesquisa de hábitos dos
clientes, **inflação** anual, greves, economia fraca e
**acionistas** que podem forçar a renúncia se resultados e
dividendos não bastarem.

## O jogo

Valores em unidades de **£100 mil**: ativo inicial **10**
(£1 milhão, caixa 2 + 1 unidade), meta **250** (£25 milhões).
A cada ano a pesquisa indica o **tipo da moda** e a **inflação**
(cabeçalho: `MODA`, `IN`, unidades, dívida e paciência `PC`).
No menu, ajustar com esquerda/direita:

- **Tipo de casa** — viagem, fastfood, café ou restaurante;
  trocar reforma a rede (custa por unidade). Margens brutas:
  9%, 11%, 20% e 30%.
- **Unidades** — abrir (até 9; custa 10, financiado se o caixa
  não cobre) ou fechar (recupera 6).
- **Preço do menu** — 3 a 9; preço alto espanta cliente.
- **Publicidade** e **salários** — 0 a 2; salário 0 arrisca greve.
- **Lote** — compra de comida em lote: desconto com custo fixo.
- **Pagar dívida** (fogo) e **fechar ano** (fogo).

Fechar o ano apura vendas, custos (aluguel, publicidade,
salários, juros de 10% e inflação), imposto de 20% sobre o lucro
e incidente (greve, economia fraca). Ano sem lucro consome a
**paciência dos acionistas** (começa em 3; lucro alto devolve);
paciência zerada força a renúncia. **Meta em até 10 anos vence**;
ativo abaixo de −20 (linha de crédito) é falência e prazo
esgotado também perde. A **dificuldade é ajustável no título**
(tecla `A`, 1 a 3): níveis maiores vendem menos e têm mais
incidentes.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a dificuldade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `I`/`A` move o cursor, `O`/`P` ajusta o item
  (também `7`/`6`/`5`/`8`); `M` ou espaço confirma
  (pagar dívida, fechar ano e continuar no relatório).
- **Joystick 1:** direções movem o cursor e ajustam (baixo é a
  linha do `Q`); fogo confirma.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `autochef.wav/.cas`, `autochef-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `autochef-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `autochef-sg6*.wav/.cas` |

Na versão CG6 o céu é azul, o restaurante amarelo com toldo
vermelho e a calçada verde. Na versão SG6 a tela é toda de
blocos (o pino A/S é global na porta $80, sem misturar texto
com blocos): placar e menu são desenhados em letras de bloco.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `autochef.bin` | 9616 | $2690 |
| `autochef-basic.bin` | 9369 | $286E |
| `autochef-mono.bin` | 9673 | $26C9 |
| `autochef-mono-basic.bin` | 9426 | $28A7 |
| `autochef-sg6.bin` | 9808 | $2750 |
| `autochef-sg6-basic.bin` | 9561 | $292E |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A descrição pública é resumida; prazo de 10 anos, valores e
  ritmos da economia (vendas por tipo, reforma ao trocar de
  tipo, custo de abrir/fechar unidade, juros, imposto, paciência
  dos acionistas como substituto dos dividendos, linha de
  crédito de −20 e dificuldade 1–3) são valores próprios desta
  conversão, fiéis ao núcleo confirmado — £1 milhão para
  £25 milhões, tipos de casa com margens crescentes até
  restaurante, até 9 unidades, preço, lote com desconto,
  publicidade, salários, empréstimos, inflação, greves e
  acionistas forçando renúncia.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (cliente do título e linha do menu que muda).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
dificuldade 1→2→3→1, ajuda, início pelo teclado com ativo 10,
1 unidade e paciência 3, cursor `A`/`I`, ajustes para
restaurante/preço 6/lote/4 unidades, fechar o ano 1 com
relatório (vendas 148, lucro 11), pagar dívida, um piloto que
só observa variáveis e aperta teclas expandindo a rede até
9 unidades e atingindo a meta no ano 5 (ativo 267), em máquina
fresca fechar anos sem unidades até os acionistas forçarem a
renúncia, volta ao título e, em outra máquina fresca, início
pelo fogo do joystick, cursor com `Q` como baixo, ajuste de
tipo e de unidades pelas direções e fogo fechando o ano —
**26/26 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
