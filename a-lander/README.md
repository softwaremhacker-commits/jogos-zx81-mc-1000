# A Lander — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 317 da frente ZX 81 - MC 1000. O A corre pelo
trilho do topo vindo de um dos lados: pare e solte na
coluna certa para ele cair e pousar na fileira de baixo,
sem cair em cima de outro A.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Rustic and
the Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **A Lander**, de **Gavin Cheshire**, de Leighton
  Buzzard, Bedfordshire, type-in **ZX81 sem expansão**
  (1K);
- revista ***Sinclair Programs***, edição de
  **setembro/outubro de 1982**, página **49**;
- o corpo da edição confere a mecânica: jogo curto para
  testar a vista; o objetivo é formar uma fileira de As
  no rodapé da tela, apertando a tecla **6** para parar
  os As que vêm de um dos lados e fazê-los cair até o
  rodapé; se um A atingir outro A já no rodapé, o jogo
  termina.

Anti-duplicado: slug `a-lander`, título, variantes com e
sem hífen e a fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres (outros “lander” convertidos são
jogos distintos). Candidatos descartados na mesma edição:
Paintpad (p. 10) e Clearance (p. 35), que no corpo da
edição são programas de **Spectrum**, e Alphabetical
Sorting (p. 46), já convertido em outra sequência. A
pasta reservada `cogitado-rustic-snake/` foi renomeada
para `a-lander/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 16 As pousados), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O A entra por um dos lados e corre pelo trilho do topo,
  ricocheteando nas paredes. **Teclado:** **M** ou **6**
  (a tecla do original) para e solta o A. **Joystick 1:**
  o **fogo** solta. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O A cai na coluna em que foi solto (pontos-guia marcam
  a coluna) e pousa na fileira de baixo. Pouso vale **20
  pontos**, mais **10 por vizinho** já pousado ao lado —
  encaixar entre dois As vale 40.
- Cair **em cima de outro A** custa uma vida (no original
  encerrava a partida). São **3 vidas**; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de **300 mais 100 por vida** restante.
- O nível muda a velocidade do trilho, que sobe um pouco
  a cada pouso.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, pousados/cota e vidas; as
  linhas de informação mostram o progresso e a tecla de
  soltar.

## Adaptações declaradas

- Cair em cima de outro A custa **1 vida** em vez de
  encerrar; a fileira única virou **cota de 12 ou 16**
  pousados (B), com nível de velocidade (A), vidas, vida
  extra na metade da cota, pontos por encoste e bônus —
  acréscimos do padrão da frente para partida solo curta.
- O A ricocheteia nas paredes em vez de sair da tela, e
  pontos-guia marcam a coluna de queda.
- Do original vêm o A que vem de um dos lados, a tecla 6
  para parar e soltar, a queda até a fileira do rodapé e
  a proibição de cair em cima de outro A.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/a-lander.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-lander.wav` / `a-lander.cas` | `a-lander-basic.wav` / `a-lander-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-lander-mono.wav` / `a-lander-mono.cas` | `a-lander-mono-basic.wav` / `a-lander-mono-basic.cas` |
| SG6 em blocos | `a-lander-sg6.wav` / `a-lander-sg6.cas` | `a-lander-sg6-basic.wav` / `a-lander-sg6-basic.cas` |

Na CG6, fundo azul, A do trilho amarelo, A em queda
vermelho, fileira pousada verde com As amarelos, trilho
e chão verdes e paredes vermelhas. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-lander` | `$2CD1` |
| `a-lander-basic` | `$2EAF` |
| `a-lander-mono` | `$2C6F` |
| `a-lander-mono-basic` | `$2E4D` |
| `a-lander-sg6` | `$2E48` |
| `a-lander-sg6-basic` | `$3026` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera o A passar pela coluna desejada e solta —
  fecha a cota de 12 pelo teclado (primeira solta com a
  tecla 6), incluindo uma batida em cima de outro A, Q
  inerte, pausa, cota 16, pousos pelo fogo do joystick 1
  e a derrota batendo até zerar as vidas:
  - CG6: **76/76**;
  - RG6: **77/77** (checagem extra preto sobre branco);
  - SG6: **76/76**.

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
