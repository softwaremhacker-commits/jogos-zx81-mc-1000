# Z-XTRICATOR — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 30 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Quest Adventure não é ZX81

O título pedido para esta vaga, *Quest Adventure* (Hewson
Consultants, 1983, de Kim Topley), é só do **ZX Spectrum 48K**:
as descrições públicas (Wikipedia, ZXDB/Spectrum Computing,
TheGamesDB) listam apenas o Spectrum, sem edição ZX81. Por
isso ele foi substituído por **Z-Xtricator**, clássico hi-res
da **Software Farm** para **ZX81 16K** (1984) — o terceiro dos
jogos hi-res da Software Farm (com *Forty Niner* e *Rocket
Man*, já convertidos neste conjunto) — ainda não convertido
nas sequências 01–29.

## O jogo

Shooter lateral tipo *Defender*, **só para a direita**, sobre
um chão que rola sem parar. A nave tem **laser** contra os
inimigos e poucas **superbombas (Super Zapper)** que destroem
todos os inimigos da tela. No chão aparecem **prisioneiros**:
para resgatar, é preciso **voar baixo e perto** deles — e a
**gravidade puxa a nave para baixo** o tempo todo, então o
resgate é uma rasante perigosa, perto do chão. Prisioneiro que
sai pela esquerda se perde.

Nesta conversão: três tipos de inimigo (drone que ondula,
caçador que persegue sua altura e disco rápido), que também
atiram; 3 vidas (colisão, tiro inimigo ou bater no chão custam
uma, com invulnerabilidade breve ao renascer); pontos por
abate (100/150/200) e por resgate (250); resgatar 5
prisioneiros sobe a **onda** (inimigos mais frequentes e +1
bomba). Começa com 3 bombas.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida:

- **Teclado** (começa com `M` ou `ESPAÇO`): `O`/`P` esquerda/
  direita (direita acelera a rolagem), `I` sobe (empuxo contra
  a gravidade), `Q` desce, `M`/`ESPAÇO` laser, `B` (ou `X`)
  bomba Zapper, `ENTER` pausa, `T` abandona para o título,
  `H` no título abre a ajuda.
- **Joystick 1** (começa com o **fogo**; `Q` é o baixo do
  joystick 1 na matriz): direções movem a nave, fogo atira o
  laser, **baixo + fogo** usa a bomba Zapper.

A entrada é lida direto da matriz do teclado pelo AY-3-8910,
com o registrador 7 reescrito a cada varredura. No MAME, o
joystick só entra na matriz com a opção de mapeamento
JOYSTICK A ligada nas configurações da máquina.

## Versões e fitas

Três versões do mesmo fonte (`src/z-xtricator.c`), cada uma em
modo de jogo (principal, `TLOAD`) e BASIC (alternativa,
`LOAD` + `RUN`), com fitas WAV e CAS geradas com `-Cz--fast`:

| Versão | Modo de vídeo | Gaming (TLOAD) | BASIC (LOAD+RUN) |
| --- | --- | --- | --- |
| Colorida | CG6 128×192, 4 cores, porta `$80=$98` | `z-xtricator.wav/.cas` | `z-xtricator-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática, `$80=$9E` | `z-xtricator-mono.wav/.cas` | `z-xtricator-mono-basic.wav/.cas` |
| Blocos | SG6 64×48, `$80=$60` | `z-xtricator-sg6.wav/.cas` | `z-xtricator-sg6-basic.wav/.cas` |

Tamanhos dos binários e fim do BSS (limite duro de 16 KB,
BSS abaixo de `$4000` conferido no `build.sh`):

| Binário | Bytes | BSS_END |
| --- | ---: | --- |
| `z-xtricator.bin` | 12586 | `$322A` |
| `z-xtricator-basic.bin` | 12339 | `$3408` |
| `z-xtricator-mono.bin` | 12621 | `$324D` |
| `z-xtricator-mono-basic.bin` | 12374 | `$342B` |
| `z-xtricator-sg6.bin` | 12554 | `$320A` |
| `z-xtricator-sg6-basic.bin` | 12307 | `$33E8` |

Na versão SG6 o A/S do MC6847 é global no MC-1000 de fábrica:
não há mistura de texto com blocos célula a célula, então o
placar SG6 usa letras de bloco 3×3 e as telas de texto usam
linhas de bloco. O EMU1000 não renderiza SG6; a versão de
blocos foi conferida pelo datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita (Gerenciador de Arquivos → Cassete), digite
`TLOAD`, aperte Play no Controle da Fita e espere (a tela fica
parada enquanto a máquina escuta). Alternativa BASIC: monte o
WAV `-basic`, digite `LOAD`, Play, depois `RUN`; rebobine
antes de repetir. As fitas usam `-Cz--fast`, pensado para
emulador; para hardware real, recompilar sem esse parâmetro.

## Adaptações e limites

- As regras confirmadas nas descrições públicas são as do
  núcleo (voo só para a direita, laser, superbombas que
  destroem todos, resgate voando perto dos prisioneiros no
  chão, gravidade). Tipos de inimigo, tiro inimigo, pontos,
  ondas de 5 resgates, 3 vidas e 3 bombas iniciais são
  desenho próprio desta conversão, no espírito do original.
- O resgate é instantâneo ao rasante (voar baixo e perto);
  não há carregar o prisioneiro nem base de entrega.
- O chão é plano com faixas rolando (o hi-res do original
  tinha relevo); bater no chão custa uma vida.
- Desenho incremental (só sprites, estrelas e faixas são
  apagados/redesenhados), movimento em pixels nas três
  versões; na SG6 os sprites viram blocos grosseiros.
- Modo de jogo do MC-1000: página de variáveis reinicializada,
  placar espelhado nas variáveis do modo, IRQ da ROM não
  encadeada, tick próprio de 368 Hz.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico,
simulando AY-3-8910 (com a direção do registrador 7 errada de
propósito) e a porta `$80`, digitando de verdade na matriz
simulada, com o mesmo roteiro nas três versões: título, ajuda,
início pelo teclado, movimentos nos quatro rumos, gravidade,
laser que abate, Zapper que destrói todos (e bomba vazia sem
efeito), resgate voando baixo, alto demais não resgata,
prisioneiro perdido, nova onda com bomba extra, pausa,
colisão, tiro inimigo e chão custando vida, fim de jogo,
abandono e, em máquina fresca, início, movimento, laser e
Zapper (baixo+fogo) pelo joystick.

Resultado: **35/35 verificações nas três versões** (CG6, RG6 e
SG6). Os previews `preview.png`, `preview-title.png`,
`preview-mono.png`, `preview-title-mono.png`, `preview-sg6.png`
e `preview-title-sg6.png` foram gerados do framebuffer pelo
próprio smoke test e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a renderização
SG6 no MAME (o EMU1000 não renderiza SG6). Se algo parecer
errado na tela, uma foto ajuda a diagnosticar.
