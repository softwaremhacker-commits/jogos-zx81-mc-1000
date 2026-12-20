# Alien — CCE MC-1000

**Correção/troca declarada.** O título pedido para a
sequência 36, *The Alien*, **não teve edição ZX81
confirmada** em descrições públicas: *The Alien* é
título de outras máquinas (Avalon Hill; UMI no VIC-20,
com regras próprias de armadilhas num labirinto). O
jogo do ZX81 é **Alien**, da **Personal Software
Services (PSS)**, **ZX81 16K**, 1982, de P. Merriman,
vendido no pacote *Space Pack* e ainda não convertido
neste conjunto. É ele o convertido aqui, na pasta
`alien-pss`.

As descrições públicas registram as regras: o
tripulante começa na **ponte**, separada do **porão de
carga** por um **campo de força**; o alien e as armas
estão no porão, então é preciso cruzar o campo, pegar
uma arma e torcer para ela funcionar. São **4
tripulantes** (vidas), um de cada vez. As armas são
indicadas por **letras**, com a **identidade sorteada**
a cada partida (laser, arma sônica, explosivos que
atordoam, gerador de força ineficaz, maçarico etc.). O
tiro alcança até **2 casas**; depois do uso, a arma
**cai à frente** de quem atirou — sem espaço para cair,
não atira — e a arma no chão **bloqueia o alien**. O
alien tem **200 de energia** e o dano depende da arma
(exemplos registrados: laser 60, sônica 40, explosivos
18 atordoando, gerador de força nenhum). Morto um
tripulante, as armas voltam aos lugares iniciais **sem
sortear de novo** as identidades, o dano já feito
permanece e entra o próximo tripulante. Fontes
públicas consultadas:
<https://zeitgame.net/archives/15321> (relato de
partida do *Alien* da PSS no ZX81, com as regras
acima) e
<https://www.zx-spectrum-archive.uk/titles?year=1982&page=2>
(catálogo: *Alien*, 1982, PSS, ZX81 16K).

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a nave, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 36 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você comanda os **4 tripulantes** de uma nave. Cada um
começa na ponte, à esquerda do **campo de força**, e
cruza pela porta central para o porão de carga, onde o
**alien** (200 de energia, barra no placar) caça você
pelos corredores — ele não cruza o campo de força, mas
espera junto à porta se você recuar para a ponte, e
fica mais rápido conforme perde energia.

No porão há **8 armas de letra (A–H)**. Pisar numa
pega a arma e revela o que ela é; pisar em outra
**troca** de arma, largando a anterior na casa. As
identidades são sorteadas a cada partida entre: laser
(60), sônica (40), explosivo (18 e atordoa), maçarico
(30), elétrico (25 e atordoa um pouco), rede (10 e
atordoa por mais tempo), gerador de força (0,
ineficaz) e ácido (35). **Fogo + direção** atira naquela
direção, a até **2 casas**; parede e arma no chão
bloqueiam o tiro. Depois de atirar, a arma **cai à
frente** (atrás do alien, se ele estiver colado) e você
fica desarmado até pegar outra; se não houver casa
livre para a arma cair, o tiro não sai. A arma caída
bloqueia a passagem do alien, que precisa contorná-la.

Se o alien encostar em você (ou você nele), o
tripulante morre: as armas voltam aos lugares, as
identidades e o dano acumulado ficam, e o próximo
tripulante entra pela ponte. Matar o alien vence, com
bônus pelos tripulantes restantes; perder os 4 encerra
o jogo. Pontos são o dano causado, mais o bônus de
vitória. O recorde fica guardado só na sessão.

Adaptações declaradas: as descrições públicas não
detalham o mapa da nave, a lista completa de armas nem
todos os danos — o porão 15×19, as 8 armas e os valores
acima (mantidos os exemplos registrados de laser,
sônica, explosivos e gerador) são escolhas desta
conversão, assim como a pontuação, o alien caçando por
busca de caminho e acelerando ferido, e o atordoamento
temporizado. No original o tiro era com a tecla **F**
segurada num ritmo de piscadas do BASIC; aqui é
fogo+direção direto, e **F** continua valendo como fogo
no teclado. O ZX81 não tinha som; os efeitos pelo
AY-3-8910 são acréscimo desta versão.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- Teclado: **5** esquerda, **6** baixo, **7** cima,
  **8** direita (como as teclas de cursor do ZX81);
  **M**, **F** ou espaço + direção atira.
- Joystick 1: direções movem; **fogo + direção** atira.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/alien.c`), cada uma
com fita principal **gaming** (`TLOAD`) e alternativa
**BASIC** (`LOAD` + `RUN`), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `alien.wav/.cas`, `alien-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `alien-mono.wav/.cas`, `alien-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `alien-sg6.wav/.cas`, `alien-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e a nave em pilares de bloco,
mais grosseiro que nas outras versões. O **EMU1000 não
renderiza SG6**; essa versão foi conferida no harness
de teste próprio, sem teste em hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 13949 B / $377D (BASIC 13702 B / $395B);
mono 13980 B / $379C (BASIC 13733 B / $397A);
SG6 14041 B / $37D9 (BASIC 13794 B / $39B7).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só as células dos personagens e das armas
alteradas são redesenhadas a cada quadro).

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
teclado (4 tripulantes, alien com 200, sem arma, na
ponte), cruzar a porta do campo de força, movimentos
nas quatro direções, parede bloqueando, pegar a arma A
revelando a identidade, trocar de arma largando a
anterior, laser acertando a 2 casas com a arma caindo
entre os dois, sem arma não atira, explosivo com **F**
colado atordoando e caindo atrás do alien, gerador de
força ineficaz, sem espaço para cair não atira, tiro
além do alcance errando, alien caçando e contornando
arma no chão, morte com armas de volta e dano/
identidade mantidos, pausa, abandono, vitória com o
laser final, fim por último tripulante e, em máquina
fresca, joystick (fogo começa, I/Q/Y/1 movem,
fogo+direção atira, ENTER pausa). Resultado:
**41/41 verificações em cada versão** (CG6, RG6/HGR e
SG6).

Isso não prova: carregamento real da fita, cores e
ritmo exatos, leitura do teclado/joystick no aparelho
nem a renderização SG6 fora do harness — falta o teste
no MAME4droid/hardware. As previews (`preview*.png`)
saíram do harness de teste e foram conferidas
visualmente.

## Reconstruir

`./build.sh` recompila as seis fitas com o z88dk
(`+mc1000`) e confere o BSS de cada uma.
