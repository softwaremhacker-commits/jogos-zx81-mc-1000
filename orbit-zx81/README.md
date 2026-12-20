# Orbit ZX81 — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 66 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **World of Warcraft**. Nas descrições públicas
consultadas não se confirmou edição para o Sinclair ZX81: é o MMORPG
da Blizzard lançado para PC em 2004, sem versão para o ZX81 (1981).
O substituto é um clássico confirmado do ZX81 e ainda não convertido
neste conjunto: **Orbit**, da *Cassette 1 - Games* da Sinclair
Research para o ZX81 (1981), ao lado de Sniper, Meteors, Life,
Wolfpack e Golf. A troca também está declarada no cabeçalho da fonte.

## O jogo

Sua nave orbita uma estrela e uma carga valiosa está em outra
órbita. Mudar para um anel externo diminui a rotação; para um anel
interno, aumenta. No mesmo anel a velocidade é igual à da carga,
então é preciso mudar de anel para acertar a fase e voltar ao anel
da carga no momento certo. Ao alcançá-la, ela entra no porão e o
placar é dado pelos dias gastos: o bom capitão faz o rendezvous
mais rápido possível, pois combustível e salários são caros.

Adaptações declaradas desta recriação original (nenhuma ROM, código,
desenho ou texto do original foi copiado):

- missão de **5 cargas** em sequência;
- **5 anéis** discretos, do interno (mais rápido) ao externo
  (mais lento), com a carga em anel sorteado a partir da segunda;
- cada volta completa da nave conta **1 dia**, com limite por carga
  conforme a dificuldade (60 / 45 / 30 dias); estourar o prazo
  encerra a missão;
- pontos por carga: **500 − 10 por dia**, mínimo de 50;
- o botão de fogo dispara a **garra**, que captura um pouco mais
  longe que o encontro direto, mas um erro custa 1 dia;
- dificuldade com **Z/X** no título (muda o limite de dias e a
  separação inicial da primeira carga).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da partida:

- **Teclado:** **M** (ou espaço/ENTER) começa; **I** ou **O** anel
  interno, **A** ou **P** anel externo, **M**/espaço garra.
- **Joystick 1:** **fogo** começa e dispara a garra; **cima** ou
  **esquerda** anel interno, **baixo** (tecla **Q** na matriz) ou
  **direita** anel externo. No MAME4droid, a opção de mapeamento
  JOYSTICK A precisa estar ligada nas configurações da máquina.
- **H** ajuda no título, **Z/X** dificuldade, **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma com a fita principal de modo de jogo
(**TLOAD**) e a alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS (12 fitas, geradas com `-Cz--fast`, para emulador):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `orbit-zx81.wav/.cas`, `orbit-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (`$80=$9E`) | `orbit-zx81-mono.wav/.cas`, `orbit-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `orbit-zx81-sg6.wav/.cas`, `orbit-zx81-sg6-basic.wav/.cas` |

Na versão SG6 o A/S é global na porta `$80`: a tela inteira é de
blocos, sem mistura de texto com blocos, e o placar vai em letras
de bloco. O EMU1000 não renderiza SG6; essa versão foi conferida
pelo datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita no Gerenciador de Arquivos/Cassette, digite
`TLOAD`, depois Play no Controle da Fita e aguarde (a tela fica
parada enquanto a máquina escuta). Alternativa: monte a fita
`-basic`, digite `LOAD`, Play, e depois `RUN`, rebobinando antes
de qualquer nova tentativa.

## Construção e teste

`./build.sh` recompila as seis variantes com z88dk `+mc1000`
(modo de jogo com página reinicializada, placar espelhado, IRQ
própria de 368 Hz sem encadear a da ROM, matriz de teclado pelo
AY com o registrador 7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos seis
builds.

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer os módulos Python `z80` e Pillow):
título, ajuda, dificuldade, início pelo teclado, mudança de anel
nas quatro teclas, garra errada, captura acertando a fase sem
pokes no essencial, próxima carga, fim de missão, prazo esgotado
e, em máquina fresca, início e captura pelo joystick. Os previews
`preview*.png` (título e partida das três versões) saem desse
smoke. O teste não prova carga por fita, cores exatas, ritmo nem
leitura de teclado no aparelho; isso só o teste no MAME4droid ou
no hardware confirma.
