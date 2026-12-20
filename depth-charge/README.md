# Depth Charge — ZX81 → CCE MC-1000

Sequência 128 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Battleship**, mas o jogo já existe convertido
neste conjunto (`battleships/`, Meow Micros, 1983). Fui direto
para a troca.

Substituto confirmado: **Depth Charge**, da Solent Software
Engineering, no índice MIA (Missing in Action) do zx81stuff,
entrada 344, com referência à Sinclair User nº 6; um *Depth
Charge* também consta no pacote *Fun & Games* da H & H
Electronics para o TS1000, na lista do Timex/Sinclair
Computers. O slug `depth-charge` estava livre no
`CATALOGO-ZX81.md`, no repo do conjunto e nas pastas da
sequência 128 (conferido antes de fixar o substituto e de novo
antes de escrever).

É distinto de *Wolfpack*, *Substrike*, *Sea War* e *Torpedo*,
já convertidos: aqui são quatro faixas de profundidade com
pontos crescentes e minas que sobem dos submarinos. As regras
foram recriadas de descrições públicas do gênero (navio na
superfície soltando cargas sobre submarinos em profundidades
diferentes, valendo mais quanto mais fundo); sem ROM, código
ou arte copiados. C original com z88dk `+mc1000`. Textos em
pt-BR sem acentos (charset da máquina).

## Como se joga

- Você comanda o navio na superfície. Abaixo, **quatro
  submarinos** cruzam o mar em quatro profundidades, cada um
  no seu rumo e na sua velocidade (o mais fundo é o mais
  rápido).
- Solte **cargas de profundidade**: elas afundam em linha reta
  e afundam o submarino que estiver na coluna. Vale **10, 20,
  30 ou 50 pontos**, da faixa mais rasa para a mais funda —
  mire com antecedência, porque o submarino anda enquanto a
  carga desce. Até 6 cargas podem estar caindo ao mesmo tempo
  (com uma pequena espera entre uma e outra).
- De tempos em tempos um submarino solta uma **mina que sobe**
  até a superfície. Se ela explodir embaixo do navio, você
  perde uma das **3 vidas**; com as três, o navio afunda.
- A partida dura o tempo escolhido (30, 60 ou 90 segundos).
  **Meta: 300 pontos** antes de o tempo acabar.
- Submarino que sai da tela volta pelo outro lado depois de
  uma pausa; submarino afundado também renasce.

## Controles e opções

Na tela de título:

- **A** — nível 1 a 3 (velocidade dos submarinos);
- **Z** — tempo da partida (30/60/90 s);
- **2** — som ligado/desligado;
- **H** — ajuda;
- **M** ou **ENTER** — começa no teclado;
- **fogo do joystick 1** — começa no joystick.

No jogo: **O/P** (teclado) ou **esquerda/direita** (joystick)
movem o navio segurando a tecla; **M** ou **fogo** solta a
carga; **D** desiste (teclado); **:** pausa e volta (teclado),
**esquerda+direita** pausa e volta (joystick). No fim, **M**
joga de novo e **T** volta ao título (teclado).

Não misture teclado e joystick: quem começa num modo joga
nele até o fim. O Q é o "baixo" do joystick 1 e não é usado
no teclado.

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`) — 6 builds,
12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (mar azul, navio amarelo, submarinos vermelhos/verdes) | `depth-charge.wav/.cas` | `depth-charge-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `depth-charge-mono.wav/.cas` | `depth-charge-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `depth-charge-sg6.wav/.cas` | `depth-charge-sg6-basic.wav/.cas` |

No MC-1000 o SG4/SG6 é global (porta $80): não há mistura de
texto e blocos célula a célula, então a versão SG6 desenha
tudo — navio, mar, submarinos, cargas, minas e placar — em
blocos semigráficos.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê
Play; se não entrar, monte a fita `-basic`, digite `LOAD`,
Play, e depois `RUN` (rebobine antes de repetir).

`./build.sh` recompila os 6 builds com o z88dk local do
projeto do Freeway (ou o do PATH) e confere o limite de
16 KB. `BSS_END` dos builds atuais, todos abaixo de $4000:

- `depth-charge` $27CE · `depth-charge-basic` $29AC
- `depth-charge-mono` $27E0 · `depth-charge-mono-basic` $29BE
- `depth-charge-sg6` $2964 · `depth-charge-sg6-basic` $2B42

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
(jogo) e `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título), conferidos visualmente —
inclusive o RG6 preto sobre branco.

## Adaptações declaradas

- Quatro faixas fixas de profundidade com pontos 10/20/30/50,
  minas que sobem, 3 vidas, meta de 300 pontos e tempos de
  30/60/90 s são a recriação desta conversão; as descrições
  públicas do original não detalham números.
- Nível, tempo e som são opções no título, no padrão do
  conjunto; textos traduzidos para pt-BR sem acentos e
  desenhos próprios (navio, submarinos com torre voltada para
  o rumo, carga e mina como pontos).
- Modo de jogo do MC-1000 com IRQ própria, desenho
  incremental sem flicker e teclado lido direto da matriz
  pelo AY-3-8910 (registrador 7 reescrito a cada varredura).

## Smoke test

`tests/smoke_z80.py <binário>` roda o mesmo roteiro nas três
versões num emulador Z80, **sem pokes**: opções do título,
ajuda, navio para os dois lados, carga afundando submarino
com os pontos da faixa, mina subindo e tirando vida, pausa,
desistência, partida de 30 s até o tempo esgotar com
resultado coerente e partida no joystick (mover, soltar
carga, pausa esquerda+direita), sem violação de direção do
AY. Resultado: **36/36 verificações em cada versão**
(CG6, RG6 e SG6).

O que o smoke **não** prova: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no MAME4droid real são
teste de Marcelo. A versão SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6.
