# Bouncing Bert — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga da
sequência 33 era *Farmer Jack*, mas ele **não é ZX81**:
as descrições públicas mostram a trilogia *Farmer Jack*
(Bob Smith / Cronosoft, 2006–2008 — *Harvest Havoc!*,
*Hedge Monkeys!* e *Treasure Trove*, labirintos estilo
Pac-Man/Mr. Do! de coletar frutas e destruir monstros
com pedras e bombas) só para **ZX Spectrum 48K/128K**,
sem edição ZX81 confirmável. O substituto é **Bouncing
Bert** (Software Farm, **ZX81 16K, 1985**), ainda não
convertido no conjunto (conferido contra as pastas do
repositório e o catálogo) e confirmado em descrições
públicas — a resenha da época transcrita no Spectrum
Computing e a lista de jogos ZX81 descrevem: Bert é um
personagem **grande**, que anda para frente e para trás
e **pula**; o objetivo é guiá-lo **de plataforma em
plataforma para coletar as chaves — três no total — e
devolvê-las ao início**; os perigos incluem **ervas
daninhas e caveiras mortais**; e tudo é em escala
grande, de modo que **só uma parte do cenário aparece
na tela de cada vez**. Fontes públicas consultadas:
<https://spectrumcomputing.co.uk/zxsr.php?id=31540>
(resenha da época) e
<https://en.wikipedia.org/wiki/List_of_ZX81_games>
(Bouncing Bert, 1985, Software Farm). Para o
*Farmer Jack*:
<https://worldofspectrum.org/pub/sinclair/games-info/f/FarmerJackInHarvestHavoc.txt>
(regras e controles da edição Spectrum) e
<https://www.zx-spectrum-archive.uk/titles?letter=F&availability=available&page=6>
(Farmer Jack só ZX-Spectrum 48K/128K; o "Farmer" ZX81
de 1983 é outro jogo, sem regras confirmáveis).

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 33 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Bert anda e pula por um cenário de plataformas **maior
que a tela** (a câmera o segue). Há **três chaves** em
plataformas altas; Bert carrega **uma de cada vez** e
precisa **devolver cada uma ao início** (a bandeira),
voltando para buscar a próxima. **Ervas daninhas**
fixas e **caveiras** em patrulha matam ao toque, e cair
num buraco também: perde-se uma vida e Bert renasce no
início, com a chave que levava de volta ao lugar dela.
São **3 vidas**; entregar as 3 chaves limpa o nível,
rende bônus e vida extra, e o nível seguinte traz mais
ervas e caveiras mais rápidas, no mesmo cenário.

Pontuação desta conversão: **50** por chave pega,
**200** por chave entregue e bônus de nível de
**300 + 50 por vida** restante. O recorde fica guardado
só na sessão.

Adaptações declaradas: as descrições públicas não
detalham pontuação, vidas, disposição do cenário nem
se as chaves são levadas uma a uma — o cenário, os
valores, as 3 vidas, o carregar uma chave por vez, as
caveiras em patrulha (a resenha só as cita como
perigo), os buracos no chão e a progressão de níveis
são escolhas desta conversão. As plataformas são
atravessadas por baixo e pousadas por cima, para o
pulo ser legível nas três versões.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- Teclado: **5**/**8** (ou **O**/**P**) andam,
  **7** ou **M**/espaço pulam, **H** ajuda no título,
  **ENTER** pausa, **T** abandona para o título.
- Joystick 1: esquerda/direita andam, **cima** ou
  **fogo** pulam, **ENTER** pausa.

## Versões e fitas

Três versões do mesmo fonte (`src/bouncing-bert.c`),
cada uma com a fita principal **gaming** (`TLOAD`) e a
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
com `-Cz--fast`:

- **CG6 colorida** (principal): `bouncing-bert.wav` /
  `.cas` e `bouncing-bert-basic.wav` / `.cas` —
  128×192, 4 cores (CSS=0: verde, amarelo, azul,
  vermelho), porta $80=$98.
- **RG6/HGR monocromática fiel**: `bouncing-bert-mono.*`
  e `bouncing-bert-mono-basic.*` — 256×192 lógico,
  preto sobre branco, porta $80=$9E.
- **SG6 de blocos**: `bouncing-bert-sg6.*` e
  `bouncing-bert-sg6-basic.*` — 64×48 elementos,
  porta $80=$60, placar em letras de bloco (o pino A/S
  é global no MC-1000: sem mistura de texto com
  blocos). **O EMU1000 não renderiza SG6**; esta
  versão é conferida no harness do smoke test.

Limite duro de 16 KB respeitado: o `build.sh` confere
**BSS abaixo de $4000** nos seis builds (CG6 $2C07,
CG6-BASIC $2DE5, mono $2C35, mono-BASIC $2E13, SG6
$2996, SG6-BASIC $2B74; binários de 10.143 a 11.061
bytes). Para regravar as fitas para hardware real,
recompile sem `-Cz--fast`.

Motor no padrão do conjunto: modo de jogo do MC-1000
(`-subtype=gaming`, página de variáveis reinicializada,
placar espelhado, IRQ da ROM não encadeada, tick
próprio de 368 Hz), matriz do teclado direto pelo
AY-3-8910 com reg7 reescrito a cada varredura, desenho
incremental (só o que se move é redesenhado; a câmera
redesenha a cena ao rolar).

## Como carregar

Copie o WAV para a pasta `roms`, ao lado do
`mc1000.zip`, inicie a máquina até o prompt BASIC,
monte e rebobine a fita (Gerenciador de Arquivos →
Cassette), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa: monte o WAV `-basic`,
digite `LOAD`, aperte Play e depois `RUN` (rebobine
antes de qualquer nova tentativa).

## Testes e limites

`tests/smoke_z80.py` joga de verdade na matriz
simulada, mesmo roteiro nas três versões: título,
ajuda, partida, andar com a câmera rolando, pulo com 7
e com M pousando em plataforma, pegar chave (+50), não
pegar a segunda levando uma, devolver ao início
(+200), erva e caveira matando, queda no buraco
devolvendo a chave, 3 chaves avançando de nível, pausa
ENTER, abandono T, fim por última vida e, em máquina
fresca, joystick (fogo começa, esquerda/direita, fogo
e cima pulam, ENTER pausa). Resultado: **35/35 nas
três versões** (CG6, mono e SG6), previews de título e
de jogo gerados e conferidos visualmente
(`preview*.png`).

Não provado: carga de fita, cores exatas, ritmo e
leitura de teclado/joystick em hardware ou MAME4droid
reais; a versão SG6 não é renderizada pelo EMU1000 e
só foi conferida no harness próprio. O cenário é
único (níveis repetem o mapa com mais ervas e caveiras
mais rápidas).
