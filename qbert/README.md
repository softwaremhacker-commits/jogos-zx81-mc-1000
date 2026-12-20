# Q*Bert — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Q*Bert** para Sinclair ZX81 1K
(YRS, 2013, da linha de jogos hires de 1K do Dr Beep —
edição ZX81 confirmada em listagem pública de títulos
ZX81) e das regras clássicas do jogo: pirâmide de **28
cubos** em vista isométrica, pular na diagonal de cubo
em cubo mudando a cor dos topos até a **cor-alvo**,
evitando o **Coily** (ovo que desce, choca na base e
persegue), as **bolas vermelhas**, o **Sam** verde que
desfaz as cores, **Ugg e Wrongway** pelas bordas e
usando os **discos flutuantes** para voltar ao topo.
Nenhuma ROM foi baixada e nenhum código, desenho ou som
do original foi copiado; desenhos e sons foram criados
para o hardware do MC-1000.

**Preparado por Marcelo Coelho Silva.**

Sequência 24 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O jogador começa no cubo do topo (que já nasce na
cor-alvo) e pula na diagonal entre cubos. Pousar muda a
cor do topo rumo à cor-alvo: **15 pontos** na cor
intermediária, **25** ao atingir o alvo. Os padrões
alternam em ciclo de 4 por nível: (1) um pouso basta e
fica; (2) dois pousos, passando pela intermediária;
(3) um pouso, mas pousar de novo desfaz; (4) dois
pousos e pousar de novo volta à intermediária. Completar
a pirâmide vale **bônus de 1000 + 250 por nível** (teto
5000) mais **50 por disco não usado**, e avança de
nível, com inimigos mais rápidos e frequentes. Pular
para fora da pirâmide custa uma das **3 vidas** (vida
extra aos 10000 pontos); sem vidas, fim de jogo com
recorde da sessão.

Inimigos e ajudas:

- **Bola vermelha** — desce pulando; contato é fatal.
- **Ovo / Coily** — desce até a base, choca e a cobra
  persegue o jogador cubo a cubo; contato é fatal.
- **Sam** (verde) — desce desfazendo as cores dos cubos
  onde pousa; pegar vale **300 pontos**.
- **Bola verde** — pegar vale **100 pontos** e congela
  os inimigos por alguns segundos.
- **Ugg e Wrongway** (do nível 2) — sobem pelas bordas
  da pirâmide; contato é fatal.
- **Discos flutuantes** — um de cada lado, saindo dos
  cubos das pontas da quarta fileira (pular para fora
  na direção do disco): levam de volta ao topo e somem
  após o uso. Se o Coily estiver perseguindo de perto,
  ele pula atrás e cai: **+500 pontos** e a pirâmide
  fica limpa de inimigos por um tempo.

Adaptações declaradas: a paleta CSS=0 do MC6847 não tem
roxo nem laranja — o Coily e as bolas fatais são
vermelhos, o jogador é amarelo com bico vermelho, Sam e
bola verde são verdes; na CG6 os topos vão de vermelho
(inicial) a verde (intermediária) a amarelo (alvo),
sobre fundo azul, com faces verde e vermelha. Ugg e
Wrongway sobem pelas bordas em linha (simplificação do
percurso pelas faces laterais). A queda do Coily no
disco exige perseguição próxima (até 2 cubos), como no
clássico. Um pulo por toque de direção.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `qbert.wav/.cas`, `qbert-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `qbert-mono.wav/.cas`, `qbert-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `qbert-sg6.wav/.cas`, `qbert-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
pirâmide isométrica sobre fundo azul, topos mudando de
cor. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco: topo inicial branco com contorno,
intermediário xadrez, alvo preto sólido, face direita
preta. A **SG6** é a pirâmide em blocos sobre fundo
preto, com cor uniforme por bloco de 2×3 elementos (a
cor é do byte no MC6847) e HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py qbert-sg6`) e ainda não foi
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

Os pulos são diagonais; as quatro direções valem:

- **O** (ou esquerda do joystick) — cima-esquerda
- **Q** (ou cima do joystick) — cima-direita
- **A** (ou baixo do joystick) — baixo-esquerda
- **P** (ou direita do joystick) — baixo-direita
- Também **5** esquerda, **7** cima, **6** baixo,
  **8** direita.
- **ENTER** pausa e retoma. **T** abandona e volta ao
  título. No fim, **M**/fogo volta ao título.

## Construção e testes

Fonte único em `src/qbert.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do cubo
pousado e do vizinho de cima; cubos pré-renderizados em
bytes na CG6/mono e em elementos na SG6). `./build.sh`
recompila as três versões nas duas fitas e confere BSS <
`$4000`. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12805 bytes / `$3305`, CG6 BASIC
12558 / `$34E3`; mono gaming 12835 / `$3323`, mono BASIC
12588 / `$3501`; SG6 gaming 13193 / `$3489`, SG6 BASIC
12946 / `$3667`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado no nível 1 (padrão de um pouso, topo já alvo,
2 discos), pulos nas quatro diagonais mudando cubos e
pontuando 25 por cubo, queda para fora custando vida e
renascendo no topo, disco levando ao topo com o Coily
caindo (+500), ovo chocando na base, Coily perseguindo,
Sam desfazendo uma cor e valendo 300 ao ser pego, bola
verde valendo 100 e congelando, bola vermelha custando
vida, pirâmide completa avançando com bônus, nível 2 de
dois pousos (15 + 15 + 25), Ugg/Wrongway surgindo no
nível 2, pausa e retomada com ENTER, fim de jogo sem
vidas com recorde, abandono com T e, em máquina fresca,
joystick (fogo começa, quatro pulos diagonais).
**35/35 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/qbert.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `qbert.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3305`).
- `qbert-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$34E3`).
- `qbert-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3323`).
- `qbert-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3501`).
- `qbert-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3489`).
- `qbert-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3667`).
- `qbert*.map` — símbolos dos builds (o smoke lê as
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
