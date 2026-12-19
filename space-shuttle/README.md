# Space Shuttle — CCE MC-1000

**Confirmado no ZX81:** *Space Shuttle* (Accord Data
International Ltd, Sinclair ZX81, 1983, 16K) consta do
catálogo Sinclair Library; programas de navegação do
ônibus espacial para ZX81/TS1000 também são descritos
publicamente. Esta é uma implementação original a partir
dessas descrições públicas: pilotar o ônibus espacial no
lançamento até a órbita, no encontro com um satélite e no
pouso final. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; regras detalhadas,
desenhos, valores de pontuação e sons foram criados para
o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 14 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Cada missão tem três fases, com combustível, casco e
relógio próprios:

- **Lançamento (combustível 120):** suba da plataforma
  até a órbita, desviando dos detritos. Chegar ao topo
  vale **200**.
- **Encontro (combustível 80):** sem gravidade, aproxime-se
  do satélite **devagar** para capturá-lo (**300**).
  Chegar rápido demais bate e tira **25 do casco**.
- **Pouso (combustível 60):** desça suave sobre a pista
  (da missão 2 em diante há vento lateral). Pouso bom
  vale **400 + combustível restante** e repara **+25 de
  casco**; fora da pista ou rápido demais, bate.

Detritos tiram **25 de casco**; casco zero, batida ou
tempo esgotado custam uma vida e renasce na mesma fase.
Vida extra a cada **2000** pontos. Cada missão o satélite
anda mais rápido e o vento aparece no pouso. Recorde
mantido entre partidas, um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `space-shuttle.wav/.cas`, `space-shuttle-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `space-shuttle-sg6.wav/.cas`, `space-shuttle-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `space-shuttle-mono.wav/.cas`, `space-shuttle-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
azul, ônibus amarelo de asas vermelhas, detritos
vermelhos, solo verde. A **monocromática RG6** é a fiel
ao ZX81, preto sobre branco. A **SG6** é a leitura em
blocos sobre fundo preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
placar e mensagens da versão SG6 vão em letras de bloco.
Cada célula de caractere do SG6 (2×3 blocos) tem uma cor
só, então objetos vizinhos podem herdar a cor um do
outro nas células compartilhadas. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py
space-shuttle-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço/0** = teclado,
**fogo** = joystick (não misture no meio do jogo; a
tecla 9 divide a linha do fogo, por isso não começa
partida). No título, **H** abre a ajuda.

- Teclado: **Q** ou **M/espaço** propulsão, **O/P**
  direção, **A** freia (empurra para baixo).
- Joystick 1: direções guiam (cima também propulsa),
  **fogo** propulsão.

## Construção e testes

Fonte único em `src/space-shuttle.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910, desenho incremental). `./build.sh`
recompila as três versões nas duas fitas. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
< `$4000`): CG6 gaming 11303 bytes / `$2D27`, CG6 BASIC
11056 / `$2F05`; mono gaming 11319 / `$2D37`, mono BASIC
11072 / `$2F15`; SG6 gaming 11246 / `$2CEE`, SG6 BASIC
10999 / `$2ECC`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`): título, ajuda e
volta, início por M no lançamento, propulsão Q subindo
e gastando combustível, direção P/O, órbita valendo 200
com placar espelhado, fase de encontro, encontro rápido
danificando o casco, captura devagar valendo 300, fase
de pouso, pouso suave valendo 400+combustível com
reparo, missão 2, detrito tirando 25 de casco, batida
fora da pista custando vida, renascimento na mesma fase,
fim de jogo com recorde, recomeço limpo e início por
fogo (joystick) subindo, guiando e propulsionando.
**30/30 verificações em cada versão** (CG6, SG6 e mono
RG6), repetido sem falhas.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.
