# Phoenix — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Phoenix**. A edição ZX81 foi
**confirmada em descrição pública**: *Winged Avenger*,
versão do arcade Phoenix para o ZX81 com sete níveis, da
Work Force (£5,95), foi noticiada em 17/06/1982; e
*Omega Phoenix* (Bukster Games, 2021) consta de catálogo
público como jogo ZX81 16K. Não confundir com *Phoenix
Adventure* (CDS Microsystems, 1982), aventura diferente
também do ZX81. As regras seguem as descrições públicas
do clássico: nave na base que se move na horizontal e
atira, **campo de força** que protege mas imobiliza,
fases de **aves pequenas** que mergulham e soltam
bombas, **aves grandes** cujas asas protegem o corpo e a
**nave-mãe** final com barreira de escudo e piloto no
centro. Nenhuma ROM foi baixada e nenhum código, desenho
ou som do original foi copiado; desenhos e sons foram
criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 25 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Cinco fases em ciclo; ao fechar o ciclo o nível sobe e
tudo fica mais rápido e agressivo:

1. **Aves pequenas** — 8 aves em duas fileiras cruzam a
   tela, mergulham na nave e soltam bombas.
2. **Aves pequenas, mais bravas** — mergulhos e bombas
   mais frequentes, bombas mais rápidas.
3. **Aves grandes** — 4 aves cujas **asas** (2 tiros
   cada) protegem o corpo: tiro no corpo com asa viva
   não mata. Asa destruída vale **50**, o corpo sem asas
   vale **200**. Soltam bombas como ovos.
4. **Aves grandes, mais bravas** — asas de 3 tiros.
5. **Nave-mãe** — cruza o topo soltando bombas das
   torretas, protegida por uma **barreira de 8 blocos de
   escudo** (50 por bloco furado). O casco não sofre
   dano: só o tiro que passar pela brecha e acertar o
   **piloto** no centro (1000 pontos) fecha o ciclo.

A nave tem **um tiro por vez** e um **campo de força**:
segurar o escudo protege de bombas e aves — o que toca
no campo é destruído —, mas **imobiliza a nave e impede
atirar**, e consome uma carga (barra no canto inferior)
que recarrega devagar. Ave pequena vale **100**. São
**3 vidas**, com vida extra a cada 5.000 pontos; morrer
relança a mesma fase. Há uma breve trégua ao entrar em
cada fase.

Adaptações declaradas desta conversão: os valores exatos
de pontos, a carga/recarga do campo de força, a trégua
inicial, pausa, suporte a joystick e as velocidades por
fase/nível. Adaptação de cor: a paleta CSS=0 do MC6847
não tem preto, então a versão colorida usa **fundo azul,
aves vermelhas, nave verde, nave-mãe e escudos
amarelos**; na SG6 o fundo é preto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `phoenix.wav/.cas`, `phoenix-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `phoenix-mono.wav/.cas`, `phoenix-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `phoenix-sg6.wav/.cas`, `phoenix-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul estrelado, aves vermelhas, nave verde,
nave-mãe amarela com piloto vermelho. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o jogo em blocos sobre fundo preto,
com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py phoenix-sg6`) e ainda não foi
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
- **M** atira (teclado); **fogo** atira (joystick). Um
  tiro por vez.
- **A** ou **espaço** levanta o campo de força
  (teclado); **baixo** levanta o campo (joystick).
  Segurando o escudo a nave não se move nem atira.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/phoenix.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental da nave,
das aves, da nave-mãe, dos tiros, das bombas e do HUD).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14474 bytes / `$398A`, CG6 BASIC
14227 / `$3B68`; mono gaming 14516 / `$39B4`, mono BASIC
14269 / `$3B92`; SG6 gaming 14493 / `$399D`, SG6 BASIC
14246 / `$3B7B`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado na fase 1 com 8 aves, movimentos O/P, tiro que
abate ave pequena por 100, campo de força que imobiliza,
bloqueia bomba, consome carga e destrói ave no contato,
bomba que mata sem escudo, ave em mergulho que mata no
contato, fase limpa avançando para a fase 2, ave grande
da fase 3 com corpo protegido pelas asas, asas
destruídas por 50 cada e corpo sem asas por 200,
nave-mãe da fase 5 com bloco de escudo furado por 50 e
piloto abatido por 1000 fechando o ciclo no nível
seguinte, pausa e retomada com ENTER, fim de jogo ao
perder a última vida com recorde, abandono com T e, em
máquina fresca, joystick (fogo começa, esquerda, direita,
baixo levanta o escudo e fogo atira). **35/35
verificações em cada versão** (CG6, mono RG6 e SG6). As
prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/phoenix.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `phoenix.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$398A`).
- `phoenix-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3B68`).
- `phoenix-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$39B4`).
- `phoenix-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3B92`).
- `phoenix-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$399D`).
- `phoenix-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3B7B`).
- `phoenix*.map` — símbolos dos builds (o smoke lê as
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
