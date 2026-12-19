# Gulpman — CCE MC-1000

Conversão homebrew do jogo de labirinto da **Campbell Systems**
para o CCE MC-1000, em implementação original a partir das
descrições públicas: no ZX81 ele saiu como **Gulp 2 / Gulp II**
(1982, 16K); a versão Spectrum/TS2068 chama-se **Gulpman** e o
anúncio da época diz que é o Gulp II "plus colour and sound"
(com cor e som). Nenhuma ROM foi baixada e nenhum código,
desenho, som ou labirinto do original foi copiado: os 15
labirintos, os desenhos e os sons foram criados para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 08 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## Regras confirmadas nas descrições públicas

Do manual público e das resenhas da época (Spectrum Computing):

- **15 labirintos** (pomares de maçãs) selecionáveis antes de
  jogar, com opções de **tempo** (velocidade geral) e de
  dificuldade dos perseguidores;
- o homenzinho percorre o labirinto **comendo as maçãs, 10
  pontos cada**, andando quadrado a quadrado (segurar a tecla
  mantém o movimento);
- **4 Wormoids** de cara amarrada perseguem o jogador — sorriem
  só quando o pegam; ser pego custa **1 das 9 vidas**;
- **não há pílulas de energia**: a defesa é uma **pistola laser
  de carga limitada**; o feixe vai na linha de tiro (quatro
  direções, até a parede) e o Wormoid atingido **volta ao seu
  canto**;
- limpar todas as maçãs do labirinto rende **lasers de bônus**
  e um novo pomar cheio;
- **a cada 1000 pontos os Wormoids andam um pouco mais
  rápido**; sem frutas de bônus nem túneis de fuga.

Parâmetros desta conversão (a descrição pública não dá os
números): o laser começa com **24 cargas** e ganha **+8** ao
limpar o pomar; o jogador anda um pouco mais rápido que os
Wormoids; Wormoid atingido fica atordoado um instante no
canto; ao perder uma vida, as maçãs já comidas continuam
comidas e todos voltam aos cantos/partida, com breve
invulnerabilidade piscando. Os Wormoids perseguem pelo
caminho mais curto nos corredores, cada um com um desvio
próprio. Labirintos de 14×12 células, 84–101 maçãs cada,
todos conexos; ao limpar o 15, volta ao 1 mais rápido.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `gulpman.wav/.cas`, `gulpman-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6 256×192, preto sobre branco, porta `$80=$9E` | `gulpman-mono.wav/.cas`, `gulpman-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `gulpman-sg6.wav/.cas`, `gulpman-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: o labirinto pede as três leituras. A **CG6**
é a paralela colorida em pixel (pomar verde, paredes azuis,
maçãs vermelhas, homenzinho amarelo, Wormoids vermelhos de
cara amarrada que sorriem ao pegar você). A **RG6** é a fiel
ao ZX81, preto sobre branco. A **SG6** é a de blocos: cada
célula do labirinto são 2 células de caractere (4×3 elementos)
sobre fundo preto — paredes verdes, maçãs vermelhas, Wormoids
azuis, jogador amarelo; o labirinto 14×12 de células 8×12 foi
alinhado às células do SG6 para o desenho ser direto nas três
versões.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso placar e mensagens da versão SG6 vão em
letras de bloco (placar compacto: pontos, `L` labirinto, `V`
vidas, `M` maçãs, `Z` laser), sem troca de porta no meio do
quadro. O **EMU1000 não renderiza SG6**: a versão foi testada
em harness próprio que decodifica o SG6
(`tests/smoke_z80.py gulpman-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie
a máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes de
tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção pelo
`build.sh`.

## Controles

No título: **O/P** escolhem o labirinto (1–15) e **Q/A** o
tempo (1–9). Quem começa escolhe o modo: **M/espaço** =
teclado, **fogo** = joystick (não misture no meio do jogo — o
Q é o "baixo" do joystick 1).

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce,
  **M/espaço** atira o laser na direção que o homenzinho olha.
- Joystick 1: as quatro direções andam, o botão atira.

O jogador anda quadrado a quadrado segurando a direção, como
no original; encostar na parede só vira o homenzinho para ela
(útil para mirar o laser). Fogo (M/espaço ou botão) começa o
jogo e volta do fim de jogo ao título.

## Construção e testes

Fonte único em `src/gulpman.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, desenho incremental
— só a célula que muda e as entidades, que apagam repintando a
célula sob elas; células e entidades são padrões de bytes
desenhados direto na VRAM). `./build.sh` recompila as três
versões nas duas fitas.

Todas cabem nos **16 KB** (fim do BSS abaixo de `$4000` nas
seis fitas):

| Fita | Binário | Fim do BSS |
|---|---:|---:|
| `gulpman` (CG6 gaming) | 14220 bytes | `$388C` |
| `gulpman-basic` (CG6 BASIC) | 13973 bytes | `$3A6A` |
| `gulpman-mono` (RG6 gaming) | 14192 bytes | `$3870` |
| `gulpman-mono-basic` (RG6 BASIC) | 13945 bytes | `$3A4E` |
| `gulpman-sg6` (SG6 gaming) | 14100 bytes | `$3814` |
| `gulpman-sg6-basic` (SG6 BASIC) | 13853 bytes | `$39F2` |

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título com escolha de
labirinto/tempo, início por teclado e por fogo, partida com 9
vidas/24 lasers/4 Wormoids nos cantos, andar quadrado a
quadrado comendo maçãs (+10) nos quatro sentidos nos dois
modos, parede barrando, Wormoids perseguindo pelo labirinto,
laser mandando o Wormoid da linha de tiro de volta ao canto
gastando carga (sem carga não atira; parede protege quem está
atrás), toque custando vida com as maçãs comidas ficando e
todos de volta aos cantos, comer a última maçã limpando o
pomar (+8 lasers, próximo labirinto), perder as vidas
encerrando e recomeçando. **36/36 verificações em cada
versão** (CG6, mono RG6 e SG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se o
driver do MAME renderiza o modo). Se algo sair errado, uma
foto da tela ajuda a diagnosticar.

Limites conhecidos: um jogador; sem modo demonstração nem
salvar recorde em fita (opções do original); a dificuldade
dos Wormoids sobe pelos pontos e pelos pomares limpos, sem
opção separada de "grade" no título; os números de carga do
laser são desta conversão, como dito acima.

## Fontes das regras

- Manual público do Gulpman (Softsync/Campbell Systems):
  https://spectrumcomputing.co.uk/pub/sinclair/games-info/g/Gulpman_2.pdf
- Resenhas e ficha do Gulpman/Gulp II (Spectrum Computing):
  https://spectrumcomputing.co.uk/reviews/2175
