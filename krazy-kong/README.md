# Krazy Kong — MC-1000

Conversão homebrew do clássico **Krazy Kong** (PSS, 1983, Sinclair
ZX81; clone de Donkey Kong) para o CCE MC-1000. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`) a partir das regras
publicamente descritas: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Sequência 01 do conjunto
"Jogos ZX81 - MC 1000".

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

![Prévia do jogo](preview.png)

## O jogo

Um gorila no topo de uma estrutura de seis vigas inclinadas rola
barris que descem rolando de viga em viga, caindo pelas pontas e
invertendo o sentido a cada viga, até o tambor de óleo no pé da
estrutura. Suba pelas escadas — que alternam de lado a cada viga —
pulando os barris (**100 pontos**) ou destruindo-os com o martelo
temporário (**300 pontos**; com ele na mão não dá para subir
escada, como no clássico), e resgate a moça na viga do topo antes
que o bônus de 4000, que cai 100 por segundo, se esgote: o bônus
restante soma ao placar. Três vidas, vida extra a cada 10000
pontos e fases seguintes com barris mais rápidos e mais
frequentes.

## As três versões

Mesmo fonte (`src/krazy-kong.c`), mesma lógica, controles e
regras; muda a camada de desenho, por flag de compilação:

1. **Colorida pixel — CG6, 128×192, 4 cores** (padrão, porta
   $80 = $98, CSS=0: verde/amarelo/azul/vermelho — noite azul,
   vigas vermelhas de topo amarelo, escadas verdes).
   Fitas `krazy-kong.wav`/`.cas` e `krazy-kong-basic.wav`/`.cas`;
   prévias `preview.png` e `preview-title.png`.
2. **Fiel monocromática — RG6/HGR, 256×192, preto e branco**
   (`-DMONO`, porta $80 = $9E, CSS=1), como no ZX81: fundo
   branco, tinta preta. As coordenadas lógicas continuam 128×192
   e cada pixel lógico é dobrado na horizontal. Fitas
   `krazy-kong-mono.wav`/`.cas` e
   `krazy-kong-mono-basic.wav`/`.cas`; prévias `preview-mono.png`
   e `preview-title-mono.png`.

   ![Prévia monocromática](preview-mono.png)
3. **Fiel-colorida de blocos — SG6, 64×48 elementos** (`-DSG6`,
   porta $80 = $60: A/G=0, A/S=1, INT/EXT=1, CSS=0 —
   verde/amarelo/azul/vermelho + preto, 512 bytes de VRAM, uma
   cor por célula de 2×3 elementos). É a grade de blocos do ZX81
   (32×24 células de 2×2) já colorida: fundo preto, vigas
   vermelhas, escadas verdes, herói e barris amarelos, gorila e
   moça vermelhos, uma cor por entidade para não brigar com o
   atributo da célula. No MC-1000 de fábrica o A/S é global na
   porta $80 — tela inteira texto, SG4 ou SG6, sem mistura
   célula a célula (isso é fiação do CoCo/Dragon) — então placar,
   título e fim de jogo são desenhados em letras de bloco. No
   placar SG6, da esquerda para a direita: pontos, vidas
   (barrinhas), bônus e fase (F01, F02…), com a barra do martelo
   logo abaixo. Fitas `krazy-kong-sg6.wav`/`.cas` e
   `krazy-kong-sg6-basic.wav`/`.cas`; prévias `preview-sg6.png`
   e `preview-title-sg6.png`.

   ![Prévia SG6](preview-sg6.png)

   Ressalva: o EMU1000 só renderiza SG4, então a versão SG6 foi
   conferida em harness próprio — o smoke test renderiza o SG6
   pelo datasheet do MC6847 (D7:D6 = cor; D5:D4, D3:D2 e D1:D0
   são os pares de elementos de cima, do meio e de baixo, com o
   bit alto à esquerda; elemento apagado é preto) — e ainda não
   foi testada em hardware real nem no MAME4droid. No EMU1000, a
   fita SG6 aparece renderizada como SG4, ou seja, deformada:
   não é defeito da fita.

**SG4 avaliado e descartado para este título.** O SG4 (64×32
elementos, 8 cores + preto, porta $80 com A/S=1 e INT/EXT=0)
daria mais cores, mas só 32 linhas de elementos: o herói teria
2,3 elementos de altura, o barril 1,3 e o espaçamento entre
vigas 4,7 — tudo achatado e embolado, e o pulo mal se leria. No
SG6 são 3,5, 2 e 7 elementos, respectivamente, e a estrutura se
lê de relance. Fica a CG6 como versão pixel colorida, a RG6 como
fiel monocromática e a SG6 como fiel-colorida de blocos. Nota
para uma eventual variante SG4 futura: o EMU1000 mapeia os
quadrantes do SG4 com o bit 0 no canto superior esquerdo,
enquanto o datasheet do MC6847 põe o bit 3 nesse canto (bits
3–0 = superior esquerdo, superior direito, inferior esquerdo,
inferior direito) — conferir antes de desenhar para SG4.

Modo de jogo do MC-1000 nas três, com IRQ própria de 368 Hz e
desenho incremental (save-under nas versões pixel; na SG6, a cena
estática vive numa sombra de 512 bytes copiada para a VRAM a cada
quadro).

## Como carregar

Fita principal (modo de jogo): copie o `.wav` da versão escolhida
para a pasta `roms` ao lado do `mc1000.zip`, ligue a máquina até o
prompt do BASIC, monte e rebobine a fita (Gerenciador de Arquivos
→ Cassete), digite `TLOAD` e aperte Play no Controle da Fita. A
tela parada depois do `TLOAD`, antes do Play, é esperada: a
máquina está ouvindo a fita.

Alternativa: monte o `.wav` com `-basic` no nome, digite `LOAD`,
aperte Play e depois digite `RUN` (rebobine antes de tentar de
novo). Também há os `.cas` correspondentes. As fitas foram
geradas com `-Cz--fast`, para emulador; para hardware real,
recompilar sem essa opção.

## Controles

Quem começa escolhe o modo: **M/espaço** começa no teclado,
**fogo** começa no joystick — não misture os dois no meio do jogo
(o Q do teclado é a mesma linha do "baixo" do joystick 1).

- Teclado: **O/P** corre, **Q** sobe a escada / pula fora dela,
  **A** desce a escada, **M/espaço** pula.
- Joystick 1: direções correm e sobem/descem as escadas, **cima**
  ou **fogo** pula. No MAME4droid, o joystick só entra se a opção
  de mapeamento JOYSTICK A estiver ligada nas configurações da
  máquina.

## Arquivos

- `src/krazy-kong.c` — fonte completo das três versões
  (`-DMONO` para a monocromática, `-DSG6` para a de blocos).
- `build.sh` — recompila as seis fitas (usa o z88dk local do
  projeto do Freeway, se existir).
- `krazy-kong.wav` / `.cas` — colorida CG6, `TLOAD` (gaming);
  `krazy-kong-basic.wav` / `.cas` — idem, `LOAD`+`RUN`.
- `krazy-kong-mono.wav` / `.cas` — monocromática RG6, `TLOAD`;
  `krazy-kong-mono-basic.wav` / `.cas` — idem, `LOAD`+`RUN`.
- `krazy-kong-sg6.wav` / `.cas` — blocos SG6, `TLOAD`;
  `krazy-kong-sg6-basic.wav` / `.cas` — idem, `LOAD`+`RUN`.
- `preview.png` / `preview-title.png` — prévias da colorida;
  `preview-mono.png` / `preview-title-mono.png` — da
  monocromática; `preview-sg6.png` / `preview-title-sg6.png` —
  da SG6, todas geradas pelo smoke test.
- `tests/smoke_z80.py` — smoke test em emulador Z80 genérico
  (sem BIOS): simula AY/matriz, IRQ e VRAM, joga pelos dois modos
  de início e confere regras, placar, martelo, resgate e fases.
  Roda nas três versões, detectadas pelo nome do binário. Rodar
  da pasta do projeto, com um Python que tenha o módulo `z80`:
  `python3 tests/smoke_z80.py krazy-kong`,
  `python3 tests/smoke_z80.py krazy-kong-mono` e
  `python3 tests/smoke_z80.py krazy-kong-sg6`.
  Resultado em 18/12/2026: **31/31 verificações nas três**.

## Limites

Uma só tela de estrutura (a das vigas), que se repete mais rápida
a cada fase; sem as telas de rebites/elevadores de outras versões
do clássico, sem barris descendo pelas escadas e sem o gorila
subindo com a moça entre fases. Na SG6, o movimento é quantizado
na grade de elementos e cada célula de 2×3 elementos tem uma cor
só, então vizinhos de cores diferentes podem se tingir nas
bordas. O teste em emulador Z80 não prova carga por fita, cores
exatas, ritmo nem leitura de teclado no aparelho: isso só o teste
no MAME4droid confirma — e a SG6, que o EMU1000 não renderiza,
depende ainda mais desse teste ou de hardware real.
