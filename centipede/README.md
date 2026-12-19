# Centipede — CCE MC-1000

Conversão homebrew do clássico **Centipede** (arcade da Atari, 1981;
clones para o Sinclair ZX81) para o CCE MC-1000, em implementação
original: nenhuma ROM foi baixada e nenhum código, desenho ou som do
original foi copiado. Grade, sprites e sons foram criados para o
hardware do MC-1000 a partir das regras publicamente descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 02 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Uma centopeia segmentada desce pelo campo de cogumelos (grade de
32×21 células; as 5 fileiras de baixo são a área do jogador). Ao bater
num cogumelo ou na parede, a cabeça desce uma fileira e inverte o
sentido. O tiro parte a centopeia em duas: o segmento atingido vira
cogumelo e o seguinte vira uma cabeça nova. Chegando à área do
jogador, ela passa a rondar por ali, subindo e descendo entre as
fileiras de baixo.

Os bichos do arcade estão todos aqui:

- **Aranha** — entra pela lateral e ziguezagueia na área do jogador
  comendo os cogumelos sob o corpo. Vale 300, 600 ou 900, conforme a
  distância do atirador quando é atingida.
- **Pulga** — desce semeando cogumelos quando a área do jogador fica
  com menos de 5; precisa de dois tiros (o primeiro só fere e ela
  acelera). Vale 200.
- **Escorpião** — atravessa o campo envenenando os cogumelos sob o
  corpo (eles mudam de cor); cabeça que bate num cogumelo envenenado
  mergulha direto para a área do jogador. Vale 1000.

Pontos: cabeça 100, corpo 10, cogumelo destruído 1 (quatro tiros;
o dano aparece no desenho), cogumelo danificado restaurado na morte
ou na troca de fase 5. Três vidas, vida extra a cada 12000. A cada
fase a centopeia fica mais rápida e mais curta, com cabeças extras
entrando pelo topo (até 5). Um tiro por vez, como no arcade, e os
cogumelos da área do jogador bloqueiam o atirador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `centipede.wav/.cas`, `centipede-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel-colorida SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `centipede-sg6.wav/.cas`, `centipede-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6 256×192, preto sobre branco, porta `$80=$9E` | `centipede-mono.wav/.cas`, `centipede-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: jogo de grade pede as duas leituras coloridas. A
**CG6** é a paralela colorida em pixel (fundo azul, cogumelos
vermelhos, corpo verde, cabeça e atirador amarelos, aranha vermelha),
com sprites desenhados célula a célula. A **SG6** é a fiel já
colorida: cada célula do jogo é um bloco de 2×2 elementos na grade de
blocos do ZX81 (32×24 células de 2×2), sobre fundo preto. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco, com os
mesmos sprites em pixel (amarelo vira branco com contorno preto).
SG4 não foi usado: com 64×32 blocos ele achataria as 21 fileiras do
campo (1,5 elemento por fileira) e o HUD de letras de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global** na
porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar texto
com blocos** (a mistura é fiação CoCo/Dragon). Por isso placar e
mensagens da versão SG6 vão em letras de bloco, sem troca de porta no
meio do quadro. Cada célula de caractere do SG6 (2×3 blocos) tem uma
cor só, então blocos vizinhos podem herdar a cor um do outro. O
**EMU1000 só renderiza SG4**: a versão SG6 nele aparece como SG4; ela
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py centipede-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela fica
parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware real
pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** = joystick
(não misture no meio do jogo — o Q é o "baixo" do joystick 1).

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce,
  **M/espaço** atira.
- Joystick 1: direções e fogo atira.
- O atirador só anda na área do jogador (5 fileiras de baixo).

## Construção e testes

Fonte único em `src/centipede.c` (as três versões saem de `-DMONO` e
`-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do MC-1000 (IRQ
da ROM não encadeada, tick próprio de 368 Hz, matriz lida direto pelo
AY-3-8910, desenho incremental — o campo só redesenha a célula que
muda e a centopeia só quando anda ou é atingida). `./build.sh`
recompila as três versões nas duas fitas.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado e por fogo,
mover nos quatro sentidos e atirar, virada na parede e no cogumelo,
tiro partindo a centopeia (segmento vira cogumelo, seguinte vira
cabeça), cabeça valendo 100 com vida extra nos 12000, mergulho após
cogumelo envenenado, aranha comendo cogumelo e morrendo por tiro,
pulga de dois tiros, escorpião envenenando e valendo 1000, fase
limpa subindo de nível, morte, game over e recomeço.
**41/41 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no MAME4droid
do Marcelo confirma (e, para o SG6, se o driver do MAME renderiza o
modo). Se algo sair errado, uma foto da tela ajuda a diagnosticar.

Limites conhecidos: a centopeia anda de célula em célula (sem
interpolação pixel a pixel, como nos clones de grade do ZX81); um
jogador; sem o modo de dois jogadores alternados do arcade.
