# Frogger — CCE MC-1000

Conversão homebrew do clássico **Frogger** (arcade da Konami; no
Sinclair ZX81, a versão da Cornsoft) para o CCE MC-1000, em
implementação original: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Regras, desenhos e sons
foram criados para o hardware do MC-1000 a partir de descrições
públicas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 03 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

O sapo parte da margem de baixo, atravessa uma **pista de cinco
faixas** com carros e caminhão em sentidos alternados, descansa no
canteiro do meio e atravessa o **rio de cinco faixas** sobre
troncos e tartarugas — que afundam e mergulham em ciclo, derrubando
quem estiver em cima — até ocupar as **cinco casas** do topo.
Pular na cerca entre as casas ou numa casa já ocupada mata, assim
como cair na água, ser levado para fora da tela pelo tronco, ser
atropelado ou deixar o **tempo** acabar (barra na base da tela,
com aviso sonoro nos últimos 10 segundos).

Pontos: 10 por faixa avançada pela primeira vez em cada travessia,
50 por casa ocupada mais 1 por segundo restante, **200 pela mosca**
que aparece de vez em quando numa casa vazia e 1000 ao completar
as cinco casas. Três vidas, vida extra a cada 10000. A cada fase
as faixas andam mais rápido e o tempo por sapo diminui.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Paralela colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `frogger.wav/.cas`, `frogger-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática RG6** | RG6 256×192, preto sobre branco, porta `$80=$9E` | `frogger-mono.wav/.cas`, `frogger-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Fiel-colorida SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `frogger-sg6.wav/.cas`, `frogger-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: o jogo é de faixas, então as três leituras fazem
sentido. A **RG6** é a fiel ao ZX81, preto sobre branco. A **CG6**
é a paralela colorida em pixel (rio azul, pista vermelha — não há
preto nem cinza no CG6 —, canteiro amarelo, cerca verde, sapo
verde). A **SG6** foi avaliada e adotada como fiel já colorida:
cada faixa de 12 px lógicos é exatamente 3 elementos dos 64×48,
uma linha de células de semigráfico, a grade de blocos do ZX81
colorida. SG4 (64×32) foi descartado: 32 linhas de elementos não
comportam as 13 faixas mais o HUD.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos** (a mistura é fiação CoCo/Dragon). Por isso
placar, título e mensagens da versão SG6 vão em letras de bloco,
sem troca de porta no meio do quadro. Cada célula de caractere do
SG6 (2×3 blocos) tem uma cor só, então blocos vizinhos podem
herdar a cor um do outro. O **EMU1000 só renderiza SG4**: a versão
SG6 nele aparece como SG4; ela foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py frogger-sg6`) e ainda não
foi conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela
fica parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware
real pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do
joystick 1).

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce.
- Joystick 1: direções.
- Segurar a direção repete o pulo.

## Construção e testes

Fonte único em `src/frogger.c` (as três versões saem de `-DMONO` e
`-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do MC-1000
(IRQ da ROM não encadeada, tick próprio de 368 Hz, matriz lida
direto pelo AY-3-8910, desenho incremental — cada faixa móvel é
apagada e redesenhada só na sua banda, o sapo só na sua caixa;
mover/apagar/desenhar os móveis roda em assembly, porque o laço
em C derrubava o quadro para ~4 fps). `./build.sh` recompila as
três versões nas duas fitas.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado e por fogo,
pulos nos quatro sentidos pontuando o avanço, atropelamento,
tronco carregando o sapo, água sem apoio, tartaruga submersa
derrubando o sapo, casa com mosca e vida extra nos 10000, cerca e
casa ocupada matando, cinco casas virando a fase, tempo esgotado,
morte, game over e recomeço. **31/31 verificações em cada versão**
(CG6, mono RG6 e SG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.

Limites conhecidos: o quadro roda a ~7–10 fps (a velocidade do jogo
é compensada por dt e fica em tempo real, mas a amostragem da
entrada é por quadro); um jogador; sem a sapinha de bônus, o
jacaré nas casas nem a cobra do canteiro do arcade; 2–3 veículos/
troncos por faixa.
