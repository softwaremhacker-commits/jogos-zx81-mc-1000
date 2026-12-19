# Kongs Revenge — CCE MC-1000

**Nota de origem:** não se confirmou um jogo de ZX81 chamado
apenas “Kong” — os títulos “Kong” catalogados são de ZX Spectrum
(16K/48K, 1983) e o “Kong” do Fruitcake é de ZX80. O substituto
confirmado é **Kongs Revenge** (Stephen Hartley Computing,
Sinclair ZX81 16K, 1983), variante de Donkey Kong descrita
publicamente assim: salvar a moça no topo subindo escadas e
pulando entre plataformas; a escada é subida automaticamente ao
entrar nela e não dá para descer (algumas fases têm elevador
para descer); para não subir uma escada é preciso pular por ela,
e então ela é destruída; Kong solta barris e bolas de fogo;
barril pode ser pulado, bola de fogo não se evita pulando; bola
de fogo destrói a escada que atinge, o que pode tornar a fase
impossível; cinco vidas e, após o fim de jogo, dá para recomeçar
da fase atual.

Conversão homebrew em implementação original a partir dessas
descrições públicas: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Gorila, herói, moça,
barris, bolas de fogo e sons foram criados para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 10 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Você é o herói: suba as **vigas inclinadas** até a moça no topo,
desviando dos **barris** que o gorila rola (eles caem da ponta de
cada viga e invertem o sentido na de baixo) e das **bolas de
fogo** que vagueiam pelas vigas.

- **Escada sobe sozinha**: entrar no pé de uma escada já começa a
  subida, sem tecla — e **não dá para descer** escada. Para
  passar direto por uma escada, **pule por ela**: o pulo a
  **destrói** (50 pontos) e ela some da estrutura.
- **Bola de fogo** pode subir uma escada e, ao chegar ao topo,
  **destrói essa escada** — o que pode deixar a fase impossível,
  como no original. Morrer restaura as escadas (adaptação
  declarada para não travar a partida). Pular não protege do
  fogo: contato mata.
- **Elevador** nas telas 2 e 4 de cada ciclo de 4 telas (as
  posições das escadas mudam a cada tela): pisar na plataforma
  entra, e ela leva nos dois sentidos — é o jeito de descer.
- Pular por cima de um barril vale 100 pontos. Chegar à moça
  vence a fase e soma o **bônus** decrescente (4000, −100 por
  segundo; zerar custa uma vida). Pontuação e bônus são adaptação
  declarada, pois a descrição pública só menciona placar.
- **Cinco vidas**, vida extra a cada 10000 pontos, fases cada vez
  mais rápidas com barris mais frequentes. Um jogador. No fim de
  jogo, **M/fogo recomeça da fase atual** e **O volta ao título**,
  como no original.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `kongs-revenge.wav/.cas`, `kongs-revenge-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `kongs-revenge-sg6.wav/.cas`, `kongs-revenge-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `kongs-revenge-mono.wav/.cas`, `kongs-revenge-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — noite azul,
vigas vermelhas de topo amarelo, escadas verdes, gorila vermelho
de rosto amarelo e bolas de fogo vermelhas de miolo amarelo. A
**SG6** é a leitura em blocos sobre fundo preto, no espírito dos
blocos do ZX81 já coloridos. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco, com os mesmos desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos**. Por isso placar e mensagens da versão SG6 vão
em letras de bloco, sem troca de porta no meio do quadro. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos de vigas vizinhas podem herdar a cor um do outro nas
células compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py kongs-revenge-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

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
joystick (não misture no meio do jogo).

- Teclado: **O/P** corre, **M/espaço** (ou **Q**) pula. Escada
  sobe sozinha ao entrar; **A** não desce nada.
- Joystick 1: esquerda/direita corre, cima ou fogo pula; baixo
  não desce escada.

No fim de jogo: **M/fogo** recomeça da fase atual, **O** (ou
esquerda) volta ao título.

## Construção e testes

Fonte único em `src/kongs-revenge.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo
do MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz lida direto pelo AY-3-8910 com reg7 reescrito a cada
varredura, desenho incremental com save-under; na SG6 a cena
estática vive numa sombra de 512 bytes). `./build.sh` recompila
as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS < `$4000`):
CG6 gaming 15435 bytes / `$3D4B`, CG6 BASIC 15188 / `$3F29`;
mono gaming 15421 / `$3D3D`, mono BASIC 15174 / `$3F1B`;
SG6 gaming 15074 / `$3BE2`, SG6 BASIC 14827 / `$3DC0`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado (M) e por
fogo (joystick), correr e pular nos dois modos, escada subindo
sozinha sem tecla e sem descer (A/baixo), barril rolando, caindo
da ponta e invertendo, barril matando, pulo sobre barril
pontuando, pulo por escada destruindo-a (+50 e vida extra), bola
de fogo subindo e destruindo escada, contato com fogo matando e
morte restaurando escadas, resgate somando bônus e acelerando,
elevador da tela 2 carregando o herói, bônus esgotado matando,
game over com recomeço da fase atual (M) e volta ao título (O).
**36/36 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.
