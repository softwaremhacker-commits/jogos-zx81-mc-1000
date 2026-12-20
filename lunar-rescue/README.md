# Lunar Rescue — CCE MC-1000

**Substituto declarado do Pooyan** na sequência 27: o
*Pooyan* (arcade de 1982) **não teve edição ZX81** — as
listas públicas de plataformas trazem arcade, Atari
2600/8-bit, C64, Dragon, MSX, Apple II, Famicom e
outros, sem Sinclair. No lugar entra o **Lunar Rescue**,
clássico com **edição ZX81 confirmada em catálogo
público**: a Sinclair Library lista *Lunar Rescue* da
**Mikro-Gen Ltd, 1982, ZX81 16K** (a MobyGames também
lista a edição ZX81 de 1982), a partir do arcade de
1979. Conversão homebrew em implementação original a
partir das descrições públicas das regras. Nenhuma ROM
foi baixada e nenhum código, desenho ou som do original
foi copiado; desenhos e sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 27 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você comanda o **módulo de resgate** da nave-mãe. São
**seis astronautas** na superfície e **800 de
combustível por onda**, sem reabastecer entre os
resgates. O mesmo botão muda de função no meio do
caminho:

- **Descida**: o módulo sai da baia da nave-mãe (aperte
  o botão para soltar no momento certo; se demorar, a
  nave ejeta sozinha) e cai em velocidade constante por
  **seis fileiras de asteroides**, desviando só para os
  lados. Segurar o botão liga o **retrofoguete**, que
  freia a queda **gastando o combustível da onda** —
  sem combustível, não freia. Bater num asteroide custa
  uma vida.
- **Pouso**: pouse numa das **seis plataformas** —
  largas valem **50**, médias **100**, estreitas
  **150** — e a plataforma usada **some**. Pousar fora
  quebra o módulo. Um astronauta corre e **embarca**.
- **Subida**: os asteroides viram **quatro fileiras de
  discos voadores** (pequeno **50**, grande **30**) que
  **soltam bombas**. O módulo sobe sozinho; o botão
  agora **atira** (um tiro por vez) e **acelera a
  subida**, sem gastar combustível. Da onda 2, um
  **cometa** cruza a subida na diagonal. Bater em
  disco, bomba ou cometa custa uma vida e o astronauta
  a bordo.
- **Acoplagem**: entre pela **baia** da nave-mãe (ela
  para de se mover quando você chega perto). **Raspar o
  casco** derruba o astronauta, sem perder vida; **errar
  a nave** explode o módulo.
- **Fim da onda**: resgatados ou perdidos os seis, o
  bônus paga o **combustível que sobrou**, o **valor por
  astronauta resgatado** conforme a onda (**50/100/150/
  300**, teto na onda 4) e **500** por resgatar os seis.
  A onda seguinte é mais rápida. São **3 vidas**, com
  **vida extra aos 3000** pontos.

Adaptações declaradas desta conversão: as fontes
divergem sobre as plataformas (três empilhadas ou seis,
uma por astronauta) — aqui são seis em terraços, duas
de cada valor; a frota de discos tem quatro fileiras e
se renova a cada subida, com bombas soltadas pelo disco
próximo; o cometa aparece só na subida, da onda 2, e é
indestrutível; a nave-mãe para perto da acoplagem; as
taxas de queima do retrofoguete, o desvio lateral sem
custo, 3 vidas, vida extra aos 3000, teto de 30000
pontos, pausa e suporte a joystick. Adaptação de cor:
a paleta CSS=0 do MC6847 não tem preto, então a versão
colorida usa **fundo azul, nave-mãe e astronautas
amarelos, módulo verde/amarelo/vermelho, asteroides e
discos vermelhos com amarelo, plataformas verde (50),
amarela (100) e vermelha (150) sobre solo verde**. Na
SG6 as plataformas não levam número: vale a cor.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `lunar-rescue.wav/.cas`, `lunar-rescue-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `lunar-rescue-mono.wav/.cas`, `lunar-rescue-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `lunar-rescue-sg6.wav/.cas`, `lunar-rescue-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, nave-mãe amarela, asteroides vermelhos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o jogo em blocos sobre fundo preto,
com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py lunar-rescue-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo dirige de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **M**/espaço (teclado) ou **fogo** (joystick): solta o
  módulo da nave-mãe; na descida, segurar freia gastando
  combustível; na subida, atira e acelera.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/lunar-rescue.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do módulo,
da nave-mãe, dos asteroides/discos, do tiro, das bombas e
do cometa, com apagamento só da faixa exposta; entidades se
movem em grupos escalonados para caber no quadro).
`./build.sh` recompila as três versões nas duas
fitas e confere BSS < `$4000`. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15468 bytes / `$3D6C`, CG6 BASIC
15221 / `$3F4A`; mono gaming 15507 / `$3D93`, mono BASIC
15260 / `$3F71`; SG6 gaming 15589 / `$3DE5`, SG6 BASIC
15342 / `$3FC3`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado acoplado com 800 de combustível, 6 astronautas,
6 plataformas e 24 asteroides, soltura com M, movimentos
O/P, retrofoguete freando e gastando combustível, sem
combustível não freia, ejeção automática, batida em
asteroide custando vida, pouso na plataforma de 150 com
embarque e subida com 16 discos, tiro em disco pequeno
por 50, bomba soltada e bomba matando com astronauta a
bordo, cometa da onda 2 aparecendo e matando, acoplagem
pela baia, raspão no casco derrubando o astronauta sem
perder vida, erro da nave explodindo, pouso fora da
plataforma quebrando, onda completa pagando combustível
restante + resgatados + 500 dos seis e onda 2
reabastecida, vida extra aos 3000, pausa e retomada com
ENTER, fim de jogo sem vidas com recorde, abandono com T
e, em máquina fresca, joystick (fogo começa acoplado,
fogo solta, esquerda, direita e fogo atira na subida).
**38/38 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/lunar-rescue.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `lunar-rescue.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3D6C`).
- `lunar-rescue-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3F4A`).
- `lunar-rescue-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3D93`).
- `lunar-rescue-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3F71`).
- `lunar-rescue-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3DE5`).
- `lunar-rescue-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3FC3`).
- `lunar-rescue*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem, da
  fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.

Preparado por Marcelo Coelho Silva.
