# Ammeter & Voltmeter Conversion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 314 da frente ZX 81 - MC 1000. Um medidor com a
agulha piscando precisa virar voltímetro ou amperímetro de
faixa conhecida: ache o resistor certo — multiplicador em
série ou shunt em paralelo — entre quatro opções, contra o
relógio, e acerte a cota de conversões antes de perder as
vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Nurse and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Ammeter & Voltmeter Conversion**, type-in ZX81 1K da
  revista ***Sinclair User***, **nº 6, setembro de 1982**,
  página **30** (seção Program Printout, pp. 27-34);
- o corpo da edição confere a mecânica: programa para o
  ZX81 de 1K que calcula o resistor necessário para
  converter um medidor em voltímetro ou amperímetro de
  faixa conhecida, a partir da resistência do medidor e da
  corrente de fundo de escala (FSD); o voltímetro pede o
  resistor multiplicador em série e o amperímetro, o shunt
  em paralelo.

Anti-duplicado: slug `ammeter-voltmeter-conversion`,
título e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen (`ammeter` e
`voltmeter` também livres). Candidato descartado:
Helicopter Landing, da mesma edição, reivindicado por
outro conversor da sequência 314 (e com registro ZX80 em
índice). A pasta reservada `cogitado-nurse-wolf/` foi
renomeada para `ammeter-voltmeter-conversion/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 conversões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de informação mostra a conversão pedida (ex.:
  `VOLT 10V R=?` ou `AMP 1000MA R=?`) e os dados do
  medidor (`RM=1000 IFS=1MA`: resistência do medidor em
  ohms e corrente de fundo de escala em mA). **O/P** e
  **A/Z** movem a escolha entre as **4 opções** em ohms e
  **M** (ou fogo) confirma. No joystick 1, as direções e
  o fogo fazem o mesmo.
- Voltímetro: multiplicador em série
  **R = Vmax/Ifs − Rm** (Ifs em mA, Vmax em V).
  Amperímetro: shunt em paralelo
  **R = Rm × Ifs / (Imax − Ifs)** (correntes em mA).
  Os valores são inteiros gerados dessas fórmulas.
- **Nível (A):** fácil dá **30 s** por conversão e mostra
  a fórmula (`R = V/I - RM` ou `R=RM X I/(F-I)`); normal
  dá **22 s** e mostra a dica `SERIE OU SHUNT`; difícil
  dá **15 s**, sem dica e com opções próximas do valor
  certo.
- São **2 tentativas** por conversão: o primeiro erro
  elimina aquela opção; o segundo erro, ou o tempo
  esgotado, custa uma vida. Acerto vale **50 pontos mais
  2 por segundo restante**.
- **Cota:** 8 conversões (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, conversões/cota e vidas; a
  linha de informação mostra pergunta, tempo e tentativas
  (`P1 TEMPO 30 T2`).

## Adaptações declaradas

- Em vez de digitar os dados e ler o resistor, como no
  original, o jogo sorteia a conversão e pergunta o
  resistor entre 4 opções — o que também permite jogar só
  com o joystick 1.
- Os valores são inteiros gerados das duas fórmulas, sem
  decimais na tela; as faixas e correntes vêm de tabelas
  com razões inteiras para o resistor ser exato.
- O medidor com agulha piscando e o resistor extra foram
  desenhados para esta conversão.
- Relógio por conversão, 2 tentativas, níveis, vidas,
  cota de 8/12 conversões, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm a conversão do medidor a partir de Rm e da corrente
  de fundo de escala, o multiplicador em série do
  voltímetro e o shunt em paralelo do amperímetro.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/ammeter-voltmeter-conversion.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ammeter-voltmeter-conversion.wav` / `.cas` | `ammeter-voltmeter-conversion-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ammeter-voltmeter-conversion-mono.wav` / `.cas` | `ammeter-voltmeter-conversion-mono-basic.wav` / `.cas` |
| SG6 em blocos | `ammeter-voltmeter-conversion-sg6.wav` / `.cas` | `ammeter-voltmeter-conversion-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, fio e textos amarelos, medidor e
resistor extra vermelhos piscando, resistor verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só o medidor e o resistor extra
  piscando, as opções e as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ammeter-voltmeter-conversion` | `$342A` |
| `ammeter-voltmeter-conversion-basic` | `$3608` |
| `ammeter-voltmeter-conversion-mono` | `$344C` |
| `ammeter-voltmeter-conversion-mono-basic` | `$362A` |
| `ammeter-voltmeter-conversion-sg6` | `$34BC` |
| `ammeter-voltmeter-conversion-sg6-basic` | `$369A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  modo, Rm, Ifs, faixa alvo e as opções, confere a fórmula
  da conversão (série no voltímetro, shunt no
  amperímetro), erra uma vez, acerta até a cota pelo
  teclado e acerta pelo joystick 1, além de escolha O/P,
  Q inerte, pausa, cota 12, limites de tempo dos três
  níveis, opções próximas no difícil e derrota por dois
  erros em três conversões:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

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
