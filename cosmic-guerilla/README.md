# Cosmic Guerilla — CCE MC-1000

**Substituto declarado de Corridors of Genon.** O
*Corridors of Genon* (New Generation Software, 1983)
**não teve edição ZX81**: as descrições públicas o listam
só para o **ZX Spectrum 48K** (Wikipedia: plataforma ZX
Spectrum; Spectrum Computing: sistema 48K Spectrum), e o
anúncio da época dizia aos donos de ZX81 para se
prepararem para a versão Spectrum. A primeira escolha de
substituto, *Super Glooper*, já estava sendo convertida
em paralelo na mesma sequência 28 como substituto do
*3D Tunnel*, então entrou outro clássico ZX81 confirmado
em descrição pública e ainda não convertido no conjunto:
**Cosmic Guerilla** (Quicksilva, ZX81), resenhado na
época como o defensor da cidade — a nave na base da tela
atira nos guerrilheiros espaciais, o saque dos abatidos
fica flutuando no céu, impervio aos mísseis e bloqueando
os tiros, os raiders desviam da trajetória do míssil,
exércitos sucessivos aparecem, velocidade a escolher
entre três e três vidas por partida.

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; os
desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 28 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você comanda a **nave na base da tela**, sobre a cidade
de **seis prédios**, contra uma formação de **12 raiders**
(3 fileiras de 4) que balança de um lado para o outro e
desce devagar. Um **míssil por vez**: acertar vale
**30/20/10 pontos** conforme a fileira (de cima para
baixo) e o raider abatido **deixa o saque flutuando onde
caiu** — o saque é impervio e **bloqueia os mísseis**,
então a fileira de baixo abatida vira uma fileira de
saques protegendo as de cima; é preciso atirar pelas
brechas. Metade dos raiders das fileiras de cima
**desvia da trajetória do míssil** quando ele se aproxima.
Periodicamente um raider **mergulha sobre a cidade**
mirando a nave: se cair num prédio, derruba o prédio
(seis prédios derrubados acabam o jogo); se acertar a
nave, ou uma **bomba** dos raiders acertar, perde-se uma
das **3 vidas** e a onda relança mantendo raiders e
saque. Limpar a onda traz o **exército seguinte**, mais
baixo, com mergulhos e bombas mais frequentes e a cidade
restaurada. A **velocidade (1–3)** é escolhida no título,
como no original.

Adaptações declaradas desta conversão: formação de 12
raiders e valores de pontos próprios (a resenha do ZX81
não os detalha); mergulho mirando a nave, prédios da
cidade como integridade, bombas e o desvio de metade das
fileiras de cima são a leitura jogável das regras
descritas ("defender a cidade", "desviam dos mísseis");
o saque some ao limpar a onda e tem teto de 24 blocos;
controles no padrão do conjunto (o original usava
6/7/0); pausa e suporte a joystick. Adaptação de cor: a
paleta CSS=0 do MC6847 não tem preto, então a versão
colorida usa **fundo azul, nave e saque amarelos,
raiders vermelho/verde/amarelo por fileira e cidade
verde**; na SG6 o fundo é preto e a cidade é azul.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `cosmic-guerilla.wav/.cas`, `cosmic-guerilla-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `cosmic-guerilla-mono.wav/.cas`, `cosmic-guerilla-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `cosmic-guerilla-sg6.wav/.cas`, `cosmic-guerilla-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, raiders pela cor da fileira. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é a cena em blocos sobre fundo preto,
com HUD em fonte mini 3×3; como a cor do SG6 é por byte
de 2×3 blocos, raiders, saque e cidade vizinhos dividem
a cor do byte e o desenho fica mais áspero que nas
outras duas — é o limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py cosmic-guerilla-sg6`) e ainda não
foi conferida no MAME4droid nem em hardware real.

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

No título: **1/2/3** escolhem a velocidade, **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture os dispositivos
no meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **M**/espaço (teclado) ou **fogo** (joystick) atira —
  segurar refira assim que o míssil anterior sai.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/cosmic-guerilla.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental da nave, do míssil, das bombas, dos
mergulhos, da faixa da formação e do HUD). `./build.sh`
recompila as três versões nas duas fitas e confere
BSS < `$4000`. Sem soma de comparações booleanas no fonte
(o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12829 bytes / `$331D`, CG6 BASIC
12582 / `$34FB`; mono gaming 12808 / `$3308`, mono BASIC
12561 / `$34E6`; SG6 gaming 12875 / `$334B`, SG6 BASIC
12628 / `$3529`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, escolha de velocidade 3 e
volta a 2, ajuda e volta, início pelo teclado na onda 1
com 12 raiders e cidade inteira, movimentos O/P, tiro
com M, raider abatido valendo 10 e deixando saque, saque
impervio bloqueando o míssil, mergulho derrubando
prédio, bomba matando e relançando mantendo onda e
saque, onda limpa avançando para a onda 2 com cidade
restaurada, pausa e retomada com ENTER, fim de jogo ao
perder a última vida com recorde, abandono com T e, em
máquina fresca, joystick (fogo começa, esquerda,
direita, fogo atira sem pausar, ENTER pausa/retoma).
**30/30 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/cosmic-guerilla.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `cosmic-guerilla.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$331D`).
- `cosmic-guerilla-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$34FB`).
- `cosmic-guerilla-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3308`).
- `cosmic-guerilla-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$34E6`).
- `cosmic-guerilla-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$334B`).
- `cosmic-guerilla-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3529`).
- `cosmic-guerilla*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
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
