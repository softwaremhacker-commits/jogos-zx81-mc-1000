# Air Traffic Control — CCE MC-1000

**Edição ZX81 confirmada.** Os catálogos públicos
registram *Air Traffic Controll* (grafia do catálogo),
da **Hama Systems**, **1984**, para **ZX81 16K**, e um
anúncio de 1982 (*Your Computer*, fevereiro de 1982) de
um pacote de programas ZX81 16K traz *AIR TRAFFIC
CONTROL* descrito como tela de radar animada de um
aeroporto movimentado, em que o jogador deve trazer os
aviões para pousar. Não confundir com *Heathrow Air
Traffic Control* (Hewson) nem com o *Air Traffic
Control* da Mikro-Gen, ambos do ZX Spectrum. Fontes
públicas consultadas:
<https://en.wikipedia.org/wiki/List_of_ZX81_games>
(lista de jogos do ZX81: *Air Traffic Controll*, 1984,
Hama Systems),
<https://www.zx-spectrum-archive.uk/titles?letter=A&availability=available&page=12>
(catálogo: *Air Traffic Controll*, 1984, Hama Systems,
ZX81 16K) e
<https://archive.org/download/your-computer-magazine-1982-02/YourComputer_1982_02.pdf>
(anúncio do pacote ZX81 16K com a descrição do radar e
dos pousos).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
o radar, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 37 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você é o controlador de tráfego aéreo. Os aviões entram
na tela de radar pelas bordas, cada um com rumo,
**altitude de 1 a 3** (verde, amarelo e vermelho na
versão colorida; pontos no canto do avião indicam a
altitude) e **combustível** contando. Selecione um avião
(moldura amarela; o placar mostra letra, altitude e
combustível dele), dê o **rumo** e a **altitude** e
traga-o para pousar na **pista** no centro do radar,
chegando **pelo oeste, rumo leste, em altitude 1** —
sobrevoar a pista mais alto não pousa. Cada pouso vale
100 pontos mais bônus pelo combustível restante; a cada
5 pousos o **nível de tráfego sobe** (até o nível 6),
com mais aviões simultâneos, entradas mais frequentes e
voo mais rápido, e bônus de 250 pontos.

Perde-se uma das **3 vidas** quando dois aviões ocupam
a mesma casa **na mesma altitude** (colisão; em
altitudes diferentes cruzam sem problema, e a
proximidade na mesma altitude dispara o aviso
"PERIGO COLISAO"), quando um avião **sai do radar** sem
pousar ou quando o **combustível acaba**. De tempos em
tempos entra um **intruso** vermelho que não obedece a
ordens nem pode ser selecionado: desvie os seus aviões
dele. O recorde fica guardado só na sessão.

Adaptações declaradas: as descrições públicas do título
no ZX81 registram o radar animado e o objetivo de
pousar os aviões, mas não detalham regras, comandos nem
pontuação — as 3 altitudes, a pista com aproximação pelo
oeste, o combustível, o intruso, as 3 vidas, os 6 níveis
e os valores de pontos são escolhas desta conversão,
no espírito dos simuladores de controle de tráfego da
época. O ZX81 não tinha som; os efeitos pelo AY-3-8910
são acréscimo desta versão. Na versão SG6 o placar é
compacto (letras de bloco) e o combustível do avião
selecionado vai numa barra verde, sem número.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- Direção sozinha dá o **rumo** do avião selecionado
  (teclado: **5** oeste, **6** sul, **7** norte, **8**
  leste; joystick: direções).
- **Fogo + cima** sobe a altitude; **fogo + baixo**
  desce (fogo no teclado: **M**, **F** ou espaço).
- **Fogo + esquerda/direita** troca de avião; **fogo
  sozinho** também passa ao próximo.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte
(`src/air-traffic-control.c`), cada uma com fita
principal **gaming** (`TLOAD`) e alternativa **BASIC**
(`LOAD` + `RUN`), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `atc.wav/.cas`, `atc-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `atc-mono.wav/.cas`, `atc-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `atc-sg6.wav/.cas`, `atc-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco, a pista e os aviões em blocos
coloridos pela altitude, mais grosseiro que nas outras
versões. O **EMU1000 não renderiza SG6**; essa versão
foi conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 12295 B / $3107 (BASIC 12048 B / $32E5);
mono 12267 B / $30EB (BASIC 12020 B / $32C9);
SG6 12310 B / $3116 (BASIC 12063 B / $32F4).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só as células dos aviões são redesenhadas
a cada quadro).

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
teclado (nível 1, 3 vidas, avião na aproximação em
altitude 2), rumos 7/5/6/8, subir e descer com fogo
(respeitando os limites 1–3), trocar de avião com
fogo+direção e com fogo sozinho, pouso na pista pelo
oeste em altitude 1 pontuando e subindo o nível,
sobrevoo em altitude 2 sem pousar, intruso que não
obedece nem é selecionado, mesma casa em altitudes
diferentes sem colisão, colisão na mesma altitude
custando vida, falta de combustível, avião perdido
saindo do radar, pausa, abandono, fim de jogo ao perder
a última vida e, em máquina fresca, joystick (fogo
começa, I/Y/Q/1 dão rumo, fogo+baixo desce,
fogo+direita troca de avião, ENTER pausa). Resultado:
**42/42 verificações em cada versão** (CG6, RG6/HGR e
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
