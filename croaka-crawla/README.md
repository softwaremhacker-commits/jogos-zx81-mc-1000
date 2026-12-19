# Croaka-Crawla — CCE MC-1000

Conversão homebrew do clássico **Croaka-Crawla** (Quicksilva,
Sinclair ZX81 16K, 1982/83), clone do Frogger de fliperama, para
o CCE MC-1000, em implementação original a partir das descrições
públicas do jogo: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Sapo, veículos, troncos,
tartarugas, crocodilos e sons foram criados para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 09 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Você é o **sapo**: atravesse a **estrada** desviando do tráfego,
cruze o **rio** pulando sobre **troncos** e costas de
**tartarugas** (com **crocodilos**) e entre numa das cinco
**vagas** da margem oposta. Como no original, antes da partida
escolhe-se a **velocidade do jogo de 1 a 100, sendo 1 a mais
rápida** (O/P no título; segurar repete). Ser atingido por um
veículo, cair no rio ou **tocar as laterais da tela** custa uma
de **três vidas**.

- 5 faixas de estrada (carros e caminhões em sentidos
  alternados), faixa de grama no meio e 5 faixas de rio:
  troncos que carregam o sapo, tartarugas que **mergulham** por
  um tempo (o grupo some e deixa o sapo cair) e crocodilos cujo
  **dorso é seguro, mas a cabeça mata**.
- A descrição pública cita pulos para esquerda, direita e
  frente; aqui o sapo pula nas **quatro direções**, como no
  Frogger. Pulo para faixa nova vale 10 pontos, entrar na vaga
  vale 50 e de vez em quando aparece uma **mosca** numa vaga
  vazia valendo 200 extras. Bater na cerca entre vagas (ou numa
  vaga já ocupada) mata.
- Fechar as **5 vagas** sobe de fase com bônus de 1000 e o
  tráfego e o rio ficam mais rápidos. **Vida extra a cada 5000
  pontos**. Um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `croaka-crawla.wav/.cas`, `croaka-crawla-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `croaka-crawla-sg6.wav/.cas`, `croaka-crawla-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `croaka-crawla-mono.wav/.cas`, `croaka-crawla-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — rio azul com
troncos amarelos, tartarugas e crocodilos verdes, estrada
vermelha com carros e caminhões, grama verde e sapo amarelo. A
**SG6** é a leitura em blocos sobre fundo preto, no espírito dos
blocos do ZX81 já coloridos (fundo colorido por faixa sangraria
entre as células vizinhas do semigráfico). A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco, com os mesmos
desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos** (a mistura é fiação CoCo/Dragon). Por isso
placar e mensagens da versão SG6 vão em letras de bloco, sem troca
de porta no meio do quadro. Cada célula de caractere do SG6 (2×3
blocos) tem uma cor só, então objetos de faixas vizinhas podem
herdar a cor um do outro nas células compartilhadas. O
**EMU1000 não renderiza SG6**: a versão foi testada em harness
próprio que decodifica o SG6 (`tests/smoke_z80.py
croaka-crawla-sg6`) e ainda não foi conferida no MAME4droid nem
em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte Play
no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de
novo.

As fitas foram geradas com `--fast` (para emulador); em hardware
real pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo). No título, **O/P** escolhe
a velocidade 1–100 (1 é a mais rápida).

- Teclado: **Q** pula para cima, **A** para baixo, **O/P** para
  os lados.
- Joystick 1: as quatro direções pulam.

Segurar a direção repete o pulo.

## Construção e testes

Fonte único em `src/croaka-crawla.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo
do MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz lida direto pelo AY-3-8910, desenho incremental — os
objetos das faixas são bandas horizontais e só a borda que entra
e a que sai são redesenhadas, a cada dois quadros; a lógica anda
todo quadro). `./build.sh` recompila as três versões nas duas
fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS < `$4000`):
CG6 gaming 14101 bytes / `$3815`, CG6 BASIC 13854 / `$39F3`;
mono gaming 14282 / `$38CA`, mono BASIC 14035 / `$3AA8`;
SG6 gaming 14779 / `$3ABB`, SG6 BASIC 14532 / `$3C99`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título e escolha de velocidade 1–100
com O/P (inclusive segurar para repetir), início por teclado (M)
e por fogo (joystick), sapo pulando com O/P/Q e com o joystick,
faixa nova pontuando, veículo atropelando, cair no rio matando e
tronco carregando, dorso do crocodilo seguro e cabeça matando,
tartaruga mergulhada não sustentando, lateral matando, vaga
pontuando, cerca matando, mosca valendo 200, fechar as 5 vagas
subindo de fase, vida extra aos 5000, game over e recomeço.
**35/35 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.
