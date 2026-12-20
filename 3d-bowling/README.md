# 3D Bowling — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 279 da frente ZX 81 - MC 1000. Na pista em
perspectiva, posicione a bola, solte pegando o giro
piscante certo e derrube os 10 pinos: strike vale X,
spare vale /, canaleta zera a bola.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and
Venus”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **3D Bowling**, de **John Wilson**, type-in **ZX81**;
- revista ***ZX Computing***, edição de **dezembro de
  1984/janeiro de 1985**, página **12**;
- o sumário anuncia “3D Bowling . .12 — A superb ZX81
  simulation of the 10-pin game” e o corpo da edição
  (cabeçalho “ZX81 GAME”) confere a mecânica: pista em
  perspectiva com indicador de frame e fator de giro
  piscante; “+” curva a bola para a direita, “-” para a
  esquerda e zero vai reto; posicionar a bola com as
  teclas 5/8 e soltar com B pegando o giro desejado;
  planilha embaixo preenchida automaticamente, com X
  de strike e / de spare.

Anti-duplicado: slug `3d-bowling`, título, variante
`3-d-bowling` e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres (bowling genérico, tenpin e
16 pin são outros títulos e outras fontes). Candidatos
descartados: Centipede Run e Air Drop, pois o corpo da
edição de abril de 1984 da Sinclair Programs prova que
são de Spectrum, apesar do sumário. A pasta reservada
`the-cat-and-venus/` foi renomeada para `3d-bowling/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 strikes), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** posiciona a bola na pista (**A/Z** dá passo
  maior; no joystick 1, direções fazem o mesmo) e **M**
  (ou fogo) solta a bola. O **giro pisca** entre **-**,
  **0** e **+**: soltar no **-** curva a bola para a
  esquerda, no **+** para a direita e no **0** ela vai
  reta. A linha de informação mostra frame/bola e
  giro/pinos; a mensagem mostra o giro e a planilha.
- **Partida de 10 frames**, 2 bolas por frame e 10
  pinos. Derrubar todos na primeira bola é **strike
  X** e encerra o frame; derrubar os restantes na
  segunda é **spare /**. Bola que sai da pista cai na
  **canaleta** e não derruba nada. Quanto mais perto
  do alvo a bola chega, mais pinos caem; na segunda
  bola o alvo desloca para o lado dos pinos restantes.
- **Pontuação simplificada da planilha:** pino vale 10,
  strike soma +50 e spare soma +30.
- **Nível:** o giro pisca a cada 16/11/7 quadros
  (fácil/normal/difícil) — quanto mais rápido, mais
  difícil pegar o giro certo.
- **Cota:** 6 strikes (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Terminar a
  partida de 10 frames sem cumprir a cota custa uma
  vida e começa outra partida, mantendo os strikes.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, strikes/cota e vidas.

## Adaptações declaradas

- Controles do MC-1000 (O/P e A/Z posicionam, M ou
  joystick 1 solta), no lugar das teclas 5/8 e B do
  original; o giro piscante -/0/+ e a curva são do
  type-in.
- A pontuação oficial com bônus das bolas seguintes
  virou planilha simplificada (pino 10, strike +50,
  spare +30), com cota de strikes, níveis, vidas,
  pontos e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm a pista em
  perspectiva, o indicador de frame, o giro piscante,
  o posicionamento da bola, a planilha e os símbolos
  X e /.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/3d-bowling.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `3d-bowling.wav` / `3d-bowling.cas` | `3d-bowling-basic.wav` / `3d-bowling-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `3d-bowling-mono.wav` / `3d-bowling-mono.cas` | `3d-bowling-mono-basic.wav` / `3d-bowling-mono-basic.cas` |
| SG6 em blocos | `3d-bowling-sg6.wav` / `3d-bowling-sg6.cas` | `3d-bowling-sg6-basic.wav` / `3d-bowling-sg6-basic.cas` |

Na CG6, fundo azul, pista verde, canaletas e bola
vermelhas, pinos e textos amarelos. Na RG6, desenhos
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
| `3d-bowling` | `$34E5` |
| `3d-bowling-basic` | `$36C3` |
| `3d-bowling-mono` | `$348E` |
| `3d-bowling-mono-basic` | `$366C` |
| `3d-bowling-sg6` | `$34D2` |
| `3d-bowling-sg6-basic` | `$36B0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  posiciona a bola e solta pegando o giro piscante —
  bola parcial e spare, canaleta e spare, 6 strikes
  até a cota pelo teclado e um strike pelo joystick 1,
  além de pausa, cota 10 e derrota por canaletas até
  acabar as vidas:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
