# Resistor — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 370 da frente ZX 81 - MC 1000. Na bancada
de eletrônica, um resistor de quatro faixas de cor
espera decodificação: leia os dois dígitos, o
multiplicador e a tolerância e escolha o cartão com
o valor certo antes que o relógio acabe — e sem
deixar a faísca roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hare and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Resistor**, de **J P Roebuck**, type-in ZX81 16K
  da seção **ZX81 Utility** (decodificador de faixas
  de cor de resistor);
- revista ***ZX Computing***, edição de
  **dezembro de 1984/janeiro de 1985**, página **46**;
- o corpo da edição confirma o ZX81: o texto diz que
  o programa foi escrito para o ZX81 e também roda no
  Spectrum.

Anti-duplicado: slug `resistor`, título, variantes
(`resistors`, colour/color code) e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
O Ammeter & Voltmeter Conversion já convertido é
outro jogo, de conversão de medidor, sem faixas de
cor. A pasta reservada `cogitado-hare-rat/` foi
renomeada para `resistor/` só após confirmar que o
destino não existia e que nenhum outro conversor da
sequência 370 reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 resistores),
  **H** abre a ajuda (com a tabela de cores) e **ENTER**
  começa no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- O resistor aparece na bancada com **4 faixas**; os
  nomes abreviados das cores vão no topo, na ordem
  (ex.: `AZUL BRAN` / `MARR OURO`), com o tempo ao
  lado. Faixa 1 e 2 são os dígitos, a 3 multiplica e
  a 4 é a tolerância: ouro `/5`, prata `/10`, sem
  faixa `/20` (por cento). **O/P** e **A/Z** movem o
  cursor entre os 4 cartões de valor (ex.: `690/5` =
  690 ohms, 5%; `4K7/5` = 4,7 kΩ, 5%) e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem
  o mesmo. O cartão do cursor fica vermelho e
  sublinhado.
- São **2 tentativas** por resistor: cartão errado
  vira `X` e rouba 5 s; o segundo erro queima o
  resistor e custa uma vida. Acerto vale 50 pontos,
  mais 25 por nível, mais os segundos restantes.
  Tempo esgotado também custa uma vida. A **faísca**
  cruza a bancada de tempos em tempos e rouba mais
  5 s; a agulha do multímetro oscila no topo da cena.
- **Níveis:** fácil, multiplicador até ×100, tolerância
  sempre ouro, dica com os dígitos e o expoente na
  linha de mensagem e 40 s por resistor; normal, até
  ×10K, ouro ou prata e 35 s; difícil, até ×1M, ouro,
  prata ou sem faixa e 25 s.
- **Cota:** 6 resistores decodificados (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, resistores/cota e vidas; as
  linhas de informação mostram as cores das faixas e
  o tempo.

## Adaptações declaradas

- Do original vêm o título, o autor, a fonte e a ideia
  de decodificar as quatro faixas de cor. A bancada
  com cartões de valor, as 2 tentativas, o erro e a
  faísca roubando 5 s, os níveis por multiplicador e
  tempo, vidas, pontos e cota de 6/10 resistores são
  acréscimos do padrão da frente para partida solo
  curta.
- Como a CG6/SG6 só tem 4 cores, as faixas são
  desenhadas em cor aproximada e quem informa é o
  nome abreviado da cor no topo (PRET, MARR, VERM,
  LARA, AMAR, VERD, AZUL, VIOL, CINZ, BRAN, OURO,
  PRAT, SEM); na RG6 as faixas são listras brancas
  sobre o corpo preto.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/resistor.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `resistor.wav` / `resistor.cas` | `resistor-basic.wav` / `resistor-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `resistor-mono.wav` / `resistor-mono.cas` | `resistor-mono-basic.wav` / `resistor-mono-basic.cas` |
| SG6 em blocos | `resistor-sg6.wav` / `resistor-sg6.cas` | `resistor-sg6-basic.wav` / `resistor-sg6-basic.cas` |

Na CG6, fundo verde de placa de circuito, corpo e
texto amarelos, faixas e destaques em cores
aproximadas e vermelho. Na RG6, desenhos pretos sobre
fundo branco, com as faixas em listras brancas. Na
SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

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
| `resistor` | `$39F0` |
| `resistor-basic` | `$3BCE` |
| `resistor-mono` | `$39BF` |
| `resistor-mono-basic` | `$3B9D` |
| `resistor-sg6` | `$3939` |
| `resistor-sg6-basic` | `$3B17` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o cartão certo, decodifica 6 resistores pelo
  teclado e acerta pelo joystick 1, além de cartão
  errado roubando 5 s, faísca roubando 5 s, tempo
  esgotado, pausa, cota 10, nível difícil e derrota:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre
    branco);
  - SG6: **103/103**.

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
