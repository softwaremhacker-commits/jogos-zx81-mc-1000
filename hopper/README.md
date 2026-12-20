# Hopper — CCE MC-1000

**Edição ZX81 confirmada.** *Hopper* teve edição para o
**ZX81 16K** pela **Personal Software Services (PSS)**
(1981/82, conforme a fonte), confirmada em descrições
públicas: a resenha retrospectiva do Indie Retro News
descreve o jogo como um clone de *Frogger* para o ZX81
16K, citando a descrição do editor — tráfego de
velocidades variadas, **rodovia de 4 faixas, troncos,
crocodilos, vitórias-régias e bônus decrescente**, tudo
em código de máquina — e registra os **controles pelas
teclas de cursor** e a **ausência de som** no ZX81. O
catálogo Sinclair Library também lista *Hopper* (PSS)
para ZX81 16K, distinto da edição Spectrum posterior.
Fontes públicas consultadas:
<https://www.indieretronews.com/2016/04/hopper-zx81-retro-review-by-steve-trower.html?m=0>
e <https://www.zx-spectrum-archive.uk/titles?letter=H&availability=available&page=13>.

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 34 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O sapo parte da margem de baixo e precisa chegar às
**5 vitórias-régias-casa** do topo, uma travessia por
casa. Primeiro cruza a **rodovia de 4 faixas** (carros
e um caminhão, cada faixa com direção e velocidade
próprias): ser tocado por um veículo mata. A margem do
meio é segura. Depois cruza o **rio** pulando sobre
**troncos**, **crocodilos** (o corpo é plataforma, a
**cabeça mata**) e **vitórias-régias** à deriva; cair
na água mata, e a correnteza carrega o sapo — ser
levado para fora da tela também mata. Pousar numa casa
já ocupada, ou fora das casas, mata.

Cada travessia tem um **bônus decrescente** (começa em
300): chegar à casa soma **100 + o bônus restante**, e
se o bônus zerar antes, perde-se um sapo. Fileira nova
alcançada vale **10**. São **5 vidas**; encher as 5
casas limpa o nível (+500 e uma vida extra, até 9) e o
nível seguinte acelera as faixas. O recorde fica
guardado só na sessão.

Adaptações declaradas: as descrições públicas não
detalham pontuação, número de vidas nem a disposição
exata das faixas — os valores acima, as 5 vidas, as
velocidades, o bônus zerar custar um sapo, a cabeça do
crocodilo matar (regra clássica do gênero) e a
progressão de níveis são escolhas desta conversão. O
ZX81 não tinha som; os efeitos pelo AY-3-8910 são
acréscimo desta versão. Note que o conjunto já tem o
*Frogger* licenciado do ZX81 (sequência 03); este é o
clone da PSS, com a rodovia de 4 faixas que o editor
anunciava.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- Teclado: **5** esquerda, **6** baixo, **7** cima,
  **8** direita (como as teclas de cursor do ZX81).
  Cada toque é um pulo; segurar repete devagar.
- Joystick 1: direções pulam; fogo só começa no título.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/hopper.c`), cada uma
com fita principal **gaming** (`TLOAD`) e alternativa
**BASIC** (`LOAD` + `RUN`), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `hopper.wav/.cas`, `hopper-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `hopper-mono.wav/.cas`, `hopper-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `hopper-sg6.wav/.cas`, `hopper-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco. O **EMU1000 não renderiza
SG6**; essa versão foi conferida no harness de teste
próprio, sem teste em hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 11640 B / $2E78 (BASIC 11393 B / $3056);
mono 11680 B / $2EA0 (BASIC 11433 B / $307E);
SG6 11163 B / $2C9B (BASIC 10916 B / $2E79).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só as fileiras que se movem são
redesenhadas).

## Como carregar

Copie o WAV para a pasta `roms`, ao lado do
`mc1000.zip`. Inicie a máquina até o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa BASIC: monte o arquivo
`-basic`, digite `LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Testes

`tests/smoke_z80.py` roda o binário gaming num
emulador Z80 com AY, porta $80 e interrupt de 368 Hz
simulados, digitando de verdade na matriz, com o mesmo
roteiro nas três versões: título, ajuda, partida pelo
teclado, pulos nas quatro direções, correnteza levando
o sapo, mortes por carro, água, cabeça do crocodilo,
casa ocupada, bônus zerado e saída pela borda, corpo
do crocodilo como plataforma, casa com bônus, 5 casas
avançando de nível, pausa, abandono, fim de jogo e, em
máquina fresca, o joystick (fogo começa, I/Q/Y/1
pulam, ENTER pausa). Resultado: **35/35 verificações
em cada versão** (CG6, RG6/HGR e SG6).

Isso não prova: carregamento real da fita, cores e
ritmo exatos, leitura do teclado/joystick no aparelho
nem a renderização SG6 fora do harness — falta o teste
no MAME4droid/hardware. As previews (`preview*.png`)
saíram do harness de teste.

## Reconstruir

`./build.sh` recompila as seis fitas com o z88dk
(`+mc1000`) e confere o BSS de cada uma.
