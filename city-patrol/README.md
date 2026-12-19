# City Patrol — CCE MC-1000

Conversão homebrew do clássico **City Patrol** (Macronics/Sinclair,
Sinclair ZX81 16K, 1982) para o CCE MC-1000, em implementação
original a partir da descrição pública do jogo: nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi copiado.
Cidade, naves e sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 07 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Você comanda a nave laser que patrulha uma cidade futurista de
quatro ruas de arranha-céus em pseudo-3D. Naves suicidas
alienígenas descem atrás dos prédios tentando chegar ao solo: se
pousam, explodem, derrubam o prédio da rua delas e danificam os
vizinhos (a série de explosões das resenhas da época). A
integridade da cidade cai a cada prédio perdido e, a 50% ou menos,
a cidade cai e a partida termina. A patente final (CADETE, PILOTO,
CAPITÃO, COMANDANTE, SUPREMO) sobe conforme os alienígenas
destruídos em relação à destruição da cidade, como no clássico.

- A cidade tem **4 setores** lado a lado: patrulhe atravessando a
  borda da tela. Toque anda devagar, segurar acelera até a
  velocidade máxima (o "devagar ou a toda" das resenhas). Os
  suicidas descem também nos setores vizinhos; o HUD indica
  **ALVO AQUI / ESQ / DIR** com a distância em setores.
- Cada suicida desce numa das **4 ruas** e passa atrás dos prédios
  das ruas da frente. O laser também é barrado pelo prédio da
  rua da frente: atire acima dos telhados ou pelos vãos. Suicida
  da rua de trás é menor e vale mais: 250/200/150/100 por rua.
- Ondas com cota de suicidas, cada vez mais numerosos e rápidos.
  Limpar a onda paga bônus de integridade (integridade × 5) e as
  equipes reparam até 4 prédios em ruína.
- Três vidas, vida extra a cada 5000 pontos. Colidir com um
  suicida derruba a nave (ele também morre no choque).
- **Três níveis** no título, com O/P: MÉDIO, DIFÍCIL e IMPOSSÍVEL
  (velocidade de descida, suicidas simultâneos e cota da onda).
- Sem bomba: a nave do clássico é de laser. Um jogador.

Cortes de escopo declarados (limite duro de 16 KB): a rolagem
parallax contínua do original vira patrulha por setores com as 4
ruas em profundidade na mesma tela; os suicidas não atiram (são
suicidas, como no clássico); sem a animação de explosões em cadeia
prédio a prédio — o dano aos vizinhos é imediato.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `city-patrol.wav/.cas`, `city-patrol-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `city-patrol-sg6.wav/.cas`, `city-patrol-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `city-patrol-mono.wav/.cas`, `city-patrol-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu azul, ruas
de trás verdes em silhueta, ruas da frente vermelhas com janelas
acesas, nave amarela, suicidas vermelhos. A **SG6** é a leitura em
blocos sobre fundo preto, no espírito dos blocos do ZX81 já
coloridos. A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com os mesmos desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos** (a mistura é fiação CoCo/Dragon). Por isso
placar e mensagens da versão SG6 vão em letras de bloco, sem troca
de porta no meio do quadro. Cada célula de caractere do SG6 (2×3
blocos) tem uma cor só, então prédios e telhados vizinhos herdam a
cor um do outro. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py city-patrol-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela
fica parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware real
pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do
joystick 1). No título, **O/P** escolhe o nível.

- Teclado: **O/P** esquerda/direita (segurar acelera), **Q** sobe,
  **A** desce, **M/espaço** laser.
- Joystick 1: direções e fogo dispara o laser.

## Construção e testes

Fonte único em `src/city-patrol.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz, matriz
lida direto pelo AY-3-8910, desenho incremental — entidades apagam
redesenhando o céu e os prédios sob elas; a cidade só redesenha
inteira ao trocar de setor). `./build.sh` recompila as três versões
nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS < `$4000`):
CG6 gaming 14941 bytes / `$3B5D`, CG6 BASIC 14694 / `$3D3B`;
mono gaming 14938 / `$3B5A`, mono BASIC 14691 / `$3D38`;
SG6 gaming 15530 / `$3DAA`, SG6 BASIC 15283 / `$3F88`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título e escolha de nível com O/P, início
por teclado (M) e por fogo (joystick), mover nos quatro sentidos
com aceleração, troca de setor pelas duas bordas, laser disparando,
abatendo suicida e sendo barrado pelo prédio da frente, suicida
descendo neste e em outro setor, pouso destruindo prédio e
derrubando a integridade, onda limpa subindo de nível e reparando
a cidade, vida extra aos 5000, cidade caindo a 50%, morte, game
over e recomeço. **40/40 verificações em cada versão** (CG6, SG6 e
mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.
