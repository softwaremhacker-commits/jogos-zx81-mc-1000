# Degrees, Grads, and Radians — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 316 da frente ZX 81 - MC 1000. Um sextante com
arco graduado e estrela piscando apresenta um ângulo numa
unidade: converta para outra, entre quatro opções, contra
o relógio, e acerte a cota de conversões antes de perder
as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Plane-Tree”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Degrees, Grads, and Radians**, type-in ZX81 da
  revista ***SYNC***, **vol. 2, nº 5, setembro/outubro de
  1982**, página **68**;
- o corpo da edição confere a mecânica: há três modos de
  medir ângulos — graus, grados e radianos — mas o ZX81
  só mede em radianos; seis listagens curtas convertem
  entre os três (radianos para graus e vice-versa,
  radianos para grados e vice-versa, graus para grados
  dividindo por 0,9 e grados para graus multiplicando
  por 0,9).

Anti-duplicado: slug `degrees-grads-and-radians`, título e
fonte revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A mesma
edição da SYNC já rendeu BOLEX (pp. 62 e 64), Chase,
Mouthful, Arithmetic Series Quiz, Elimination, Space Taxi
e outros, todos já convertidos e distintos deste. A pasta
reservada `cogitado-plane-tree/` foi renomeada para
`degrees-grads-and-radians/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 conversões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de informação mostra o ângulo dado e a unidade
  pedida (ex.: `3.93 RAD =? GRAU`). **O/P** e **A/Z**
  movem a escolha entre as **4 opções** com unidade e
  **M** (ou fogo) confirma. No joystick 1, as direções e
  o fogo fazem o mesmo.
- Os ângulos base são múltiplos de 45° no fácil, de 30°
  ou 45° no normal e de 18° no difícil; grados = graus ×
  10 / 9 e radianos são mostrados com 2 casas
  (360 graus = 400 grados = 6,28 radianos).
- **Nível (A):** fácil dá **25 s** por conversão e mostra
  a fórmula da conversão (ex.: `GRAD=GRAUS/0.9`); normal
  dá **18 s** e mostra `360=400=6.28`; difícil dá **12
  s**, sem dica e com opções próximas do valor certo.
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
  (`P1 TEMPO 24 T2`).

## Adaptações declaradas

- Em vez de digitar um valor e ler a conversão, como nas
  seis listagens originais, o jogo sorteia o ângulo e o
  par de unidades e pergunta o valor convertido, entre 4
  opções — o que também permite jogar só com o joystick
  1.
- Radianos com 2 casas decimais e ângulos base em
  múltiplos redondos, para a conta caber de cabeça.
- O sextante com arco graduado e estrela piscando foi
  desenhado para esta conversão.
- Relógio por conversão, 2 tentativas, níveis, vidas,
  cota de 8/12 conversões, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta. Do
  original vêm as três unidades e as relações de
  conversão entre elas.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/degrees-grads-and-radians.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `degrees-grads-and-radians.wav` / `.cas` | `degrees-grads-and-radians-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `degrees-grads-and-radians-mono.wav` / `.cas` | `degrees-grads-and-radians-mono-basic.wav` / `.cas` |
| SG6 em blocos | `degrees-grads-and-radians-sg6.wav` / `.cas` | `degrees-grads-and-radians-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, arco verde, base e textos amarelos,
estrela vermelha piscando. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só a estrela piscando, as opções e
  as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `degrees-grads-and-radians` | `$371D` |
| `degrees-grads-and-radians-basic` | `$38FB` |
| `degrees-grads-and-radians-mono` | `$373D` |
| `degrees-grads-and-radians-mono-basic` | `$391B` |
| `degrees-grads-and-radians-sg6` | `$37CF` |
| `degrees-grads-and-radians-sg6-basic` | `$39AD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  graus/grados/radianos, as unidades e as opções, confere
  grados = graus × 10 / 9 e radianos ≈ graus × 0,01745,
  erra uma vez, acerta até a cota pelo teclado e acerta
  pelo joystick 1, além de escolha O/P, Q inerte, pausa,
  cota 12, limites de tempo dos três níveis, opções
  próximas no difícil e derrota por dois erros em três
  conversões:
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
