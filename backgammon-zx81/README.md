# Backgammon (ZX81) — MC-1000

Conversão do **Backgammon** da **Psion** para o **Sinclair
ZX81 de 16K** (1982) para o **CCE MC-1000**, recriada do
zero em C (z88dk, alvo `+mc1000`) a partir de descrições
públicas das regras. Nenhuma ROM foi baixada e nenhum
código, texto, gráfico ou som original foi copiado; textos
em português, desenhos, avaliação da CPU e sons são
originais.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 11. Não publicado —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Nas descrições públicas consultadas (arquivo de títulos da
biblioteca Sinclair, manual da edição Timex/TS1000 e
análises do programa), o Backgammon da Psion é a edição de
**1982 para o ZX81 com 16K** (cassete G10 da Sinclair
Research, £5.95, com o programa **Dice** no lado B;
também vendido pela Timex para o TS1000). É o gamão
completo contra o computador, com **4 níveis de
habilidade**, tabuleiro gráfico, dados rolando e **cubo de
dobra**. Os **24 pontos são rotulados de A a X**: as peças
do jogador andam com o alfabeto (no topo da direita para a
esquerda, embaixo da esquerda para a direita) até a casa
interna **S–X**, de onde são retiradas; as do computador
andam ao contrário, com casa interna **A–F**. As regras
descritas são as clássicas: cada dado é jogado
separadamente e toda jogada tem de ser legal; **dupla vale
quatro jogadas**; ponto com **duas ou mais peças** do
adversário é **bloqueado**; peça sozinha (**blot**)
atingida vai para a **barra** e tem de reentrar antes de
qualquer outra jogada; a **retirada** só começa com todas
as peças na casa interna; o cubo começa no centro mostrando
**64 (que vale 1)** e quem recusa uma dobra perde os pontos
do cubo; vencer com o perdedor sem retirar nenhuma peça é
**gamão** (dobro) e, se ele ainda tiver peça na barra ou na
casa do vencedor, **backgammon** (triplo).

## Esta versão

- **Tabuleiro A–X** desenhado na tela: em cima L–A, embaixo
  M–X, barra central com o cubo, dados restantes na faixa
  central, placar, peças fora e na barra no cabeçalho.
  Posição inicial clássica (você: 2 em A, 5 em L, 3 em Q,
  5 em S; CPU: 2 em X, 5 em M, 3 em H, 5 em F).
- **Rolagem de abertura**: cada um rola um dado, o maior
  começa jogando os dois números (empate rola de novo).
- **Entrada digitada origem+destino**, ex. `SX`; **`Z`** é
  a barra (reentrada obrigatória antes de outra jogada) e
  **`Y`** é retirar a peça. Origem escolhida fica marcada;
  `DEL` cancela a seleção. Jogada ilegal é recusada com
  mensagem, sem consumir dado.
- Regras completas de movimento: dado a dado, dupla = 4
  jogadas, bloqueio com 2+, acerto em blot para a barra,
  retirada só com todas na casa interna e dado maior que a
  distância só do ponto ocupado mais distante da saída.
  Sem jogada possível, a vez passa automaticamente.
- **Cubo de dobra**: começa em 64 (=1) no centro. Na sua
  pré-rolagem, **`D`** dobra se o cubo estiver no centro ou
  for seu; a CPU aceita ou recusa pela avaliação da
  posição, e quem aceita fica dono do cubo (só o dono pode
  redobrar). A CPU também oferece dobra quando está bem na
  frente: **`A`** aceita, **`R`** recusa e perde os pontos
  do cubo. Gamão vale o dobro e backgammon o triplo do
  cubo; o placar acumula entre partidas.
- **CPU em 4 níveis** (teclas `1`–`4` no título, `ENTER` =
  nível 2): enumera todas as sequências legais dos dados e
  avalia a posição resultante (contagem de pips, peças
  fora/na barra, pontos feitos, blots expostos, âncoras);
  os níveis 1–3 acrescentam ruído decrescente à avaliação
  e o nível 4 joga sempre a melhor sequência encontrada.
  As jogadas da CPU são mostradas uma a uma (`CPU: X-Y`).
- Som AY original: dados, jogada, acerto, dobra, vitória e
  derrota. Ajuda na tela com `H` (título e pré-rolagem).

Adaptações declaradas: a obrigação de aproveitar o máximo
de dados (e o dado maior, quando só um cabe) **não é
imposta** — dado sem jogada escolhida se perde; não há
desfazer jogada; os limiares de aceitar/recusar dobra e a
avaliação da CPU são próprios; o programa Dice do lado B
da fita original não foi convertido.

## Duas versões: colorida CG6 e fiel RG6

Mesmo fonte (`src/backgammon-zx81.c`, `-DVIDEO_RG6=0/1`),
mesma lógica e grade lógica 128×192:

- **Colorida — CG6** (`backgammon-zx81-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). O CG6 não tem
  preto: o fundo é **azul**, os triângulos alternam
  **verde e vermelho**, suas peças são **amarelas** e as da
  CPU **vermelhas** com contorno amarelo.
- **Fiel monocromática — RG6** (`backgammon-zx81-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, branco sobre preto,
  porta `0x80 = 0x9E` (CSS=1), como a tela do ZX81.
  Triângulos alternam cheios e vazados; suas peças são
  brancas de centro preto e as da CPU pretas de contorno e
  centro brancos.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título: os 24 pontos
rotulados de A a X, as pilhas de até 15 peças, os dados, o
cubo, o placar e as mensagens precisam coexistir na mesma
tela, e no SG6 (64×48 elementos, uma cor por célula) os
rótulos e o texto virariam blocos ilegíveis junto do
tabuleiro. Registro de hardware: no MC-1000 de fábrica o
A/S da porta `$80` é global (tela inteira em texto, SG4 ou
SG6), sem misturar texto com blocos, e o EMU1000 não
renderiza SG6. A fiel fica em **RG6** e a colorida em
**CG6**.

## Controles

Jogo de teclado digitado (sem joystick):

| Ação | Tecla |
|---|---|
| Título: começar no nível 1–4 | `1`–`4` (`ENTER` = nível 2) |
| Ajuda | `H` (título e pré-rolagem), `ENTER` volta |
| Pré-rolagem: rolar os dados | `ENTER` |
| Pré-rolagem: dobrar o cubo | `D` |
| Jogada: origem + destino | letras `A`–`X`, ex. `SX` |
| Reentrar da barra / retirar | origem `Z` / destino `Y` |
| Cancelar a seleção | `DEL` |
| Dobra da CPU: aceitar / recusar | `A` / `R` |
| Fim de partida: voltar ao título | `ENTER` |

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`backgammon-zx81-cg6.wav`**
(colorida) ou **`backgammon-zx81-rg6.wav`** (fiel
monocromática).

1. Copie o `.wav` escolhido para a pasta **`MAME4droid/roms`**
   do celular (nome exato, sem sufixo `(1)`).
2. Abra o MAME4droid e inicie o **MC-1000 vazio**
   (`[Inicia vazio]`), até o prompt `OK` do BASIC.
3. Menu do MAME (**START+COIN** juntos) → **File Manager →
   Cassette** → selecione o `.wav`.
4. **Tape Control → Rewind**.
5. No BASIC, digite **`TLOAD`** e aperte Enter.
6. Menu do MAME → **Tape Control → Play** e aguarde carregar.
7. Na tela de título, escolha o nível com **`1`–`4`**.

### Se não carregar

- **Versão alternativa (BASIC):**
  `backgammon-zx81-cg6-basic.wav` ou
  `backgammon-zx81-rg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play
  depois do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Motor e limites declarados

Mesmo padrão das sequências 01–10: modo de jogo do MC-1000
inicializado com a IRQ da ROM **não** encadeada (tick próprio
de 368 Hz, placar do jogador espelhado em
`MC_SCOREA`/`MC_SCOREB`), leitura direta da matriz completa
pelo AY-3-8910 com o reg7 reescrito a cada varredura e telas
redesenhadas por jogada (jogo por turnos). Como o redesenho
do tabuleiro leva uma fração de segundo, uma tecla apertada
e solta exatamente durante o redesenho pode não registrar —
aperte de novo.

- **Limite duro de 16 KB respeitado**: BSS termina em
  `$3C34` (CG6 gaming), `$3E12` (CG6 basic), `$3CA7` (RG6
  gaming) e `$3E85` (RG6 basic) — tudo abaixo de `$4000`.
  O `build.sh` confere isso a cada recompilação.
- Na CG6, **fundo azul** em vez de preto. Um jogador só,
  contra a CPU; sem desfazer e sem imposição do máximo de
  dados, como declarado acima.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py backgammon-zx81-cg6 /tmp/cg6.ppm
python3 tests/smoke_z80.py backgammon-zx81-rg6 /tmp/rg6.ppm
```

**20/20 verificações OK em cada versão**: vídeo (porta
`0x98` CG6 / `0x9E` RG6), página do modo de jogo
inicializada, título desenhado, **ajuda com H e volta**,
começo no nível 1 com cubo 64 no centro e 15 peças de cada
lado, **dobra com D aceita pela CPU (cubo 2 dela)**, origem
inválida recusada, **seleção cancelada com DEL**, e um
**jogador automático digitando de verdade na matriz** —
enumera as sequências legais, digita origem+destino
(inclusive reentrada da barra com `Z`, acerto em peça da CPU
e retirada com `Y`) e aceita dobra da CPU quando oferecida —
até **retirar as 15 peças e vencer a partida completa**
(CG6: backgammon com cubo 2, 6 pontos, 66 turnos; RG6:
vitória normal com cubo 4 após aceitar a dobra da CPU,
4 pontos, 67 turnos), com placar conferido; depois volta ao
título e **nova partida no nível 2** com o tabuleiro
reiniciado. As prévias saem do framebuffer desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do teclado **não
estão provados até rodar no MAME4droid do Marcelo** — em
especial a RG6, que depende do modo RG6 do MC6847 no
emulador. Se algo sair deslocado, com cor errada ou sem
responder ao teclado, uma foto da tela resolve o diagnóstico.

## Arquivos

- `src/backgammon-zx81.c` — código-fonte completo e original
  (as duas versões por `-DVIDEO_RG6`).
- `backgammon-zx81-cg6.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3C34`).
- `backgammon-zx81-cg6-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3E12`).
- `backgammon-zx81-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3CA7`).
- `backgammon-zx81-rg6-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3E85`).
- `backgammon-zx81-*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview-cg6.png` / `preview-title-cg6.png` — prévia do
  tabuleiro e do título da colorida (framebuffer do smoke,
  ×4); `preview.png` / `preview-title.png` são cópias
  dessas.
- `preview-rg6.png` / `preview-title-rg6.png` — idem, da
  fiel monocromática.
