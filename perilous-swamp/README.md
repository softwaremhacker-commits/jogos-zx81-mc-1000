# Perilous Swamp (ZX81) — MC-1000

Conversão do **Perilous Swamp** da **Psion** para o **Sinclair
ZX81** (cassete *Fantasy Games*, 1981, lado A; 16K) para o
**CCE MC-1000**, recriada do zero em C (z88dk, alvo
`+mc1000`) a partir de descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código, texto, gráfico ou
som original foi copiado; textos em português, desenhos,
valores numéricos e sons são originais.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 11. Não publicado —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Nas descrições públicas consultadas (resenhas da época do
cassete *Fantasy Games* da Psion/Sinclair e relatos
posteriores), o Perilous Swamp é o jogo mais curto do
cassete, um aquecimento para o *Sorcerer's Island* do lado
B. Um tabuleiro em casas, como um tabuleiro de xadrez,
representa o pântano — **9×9** segundo um relato detalhado.
Nele estão o jogador (**X**) e a **princesa** (*****
marcada), que deve ser resgatada das garras de um mago
maligno e retirada do lugar, voltando em segurança. O
jogador anda **uma casa por vez, na vertical, horizontal
ou diagonal**, mas **não atravessa as casas pretas, que
são brejo** — só pelas casas secas claras. O mapa, que
pode ser chamado a qualquer momento, **muda a cada
partida**. No começo o jogador recebe uma quantidade de
**pontos de vida**; a cada passo rumo à princesa encontra
uma criatura guardando tesouro valioso, com **força**
própria, e precisa vencê-la **pelos números** para ficar
com o tesouro. Lutar é só uma opção: também pode
**subornar** a criatura ou **fugir**, e **magias** podem
ser encontradas e usadas na missão. Se os pontos de vida
acabarem, acabou: sem tesouro, sem princesa, sem vida.
Fontes: arquivo de títulos Sinclair/Psion
(https://www.zx-spectrum-archive.uk/titles/27458-fantasy-games),
resenha de época reproduzida em
https://spectrumcomputing.co.uk/zxsr.php?id=31800 e relato
do jogo 9×9 em
https://blog.tynemouthsoftware.co.uk/2025/11/perilous-swamp-zx81-basic-to-commodore-basic.html
(consultadas só as descrições; nenhum código foi lido ou
copiado).

## Esta versão

- **Pântano 9×9** sorteado a cada partida: **16 casas de
  brejo** intransponíveis, princesa longe da saída e
  **caminho seco garantido** (busca em largura na geração;
  corredor de reserva se o sorteio falhar). Você é o `X`,
  a princesa é o `*` e a **saída é o `S`** no canto
  inferior esquerdo: resgate a princesa e **volte ao `S`**
  para vencer. Painel com vida, tesouro, magia e passos.
- Começa com **200 pontos de vida, 0 de tesouro e 1
  magia**. Anda uma casa nas **8 direções** com
  `Q W E / A D / Z X C`; brejo e beira recusam o passo sem
  encontro. `M` mostra o **mapa ampliado** (o comando
  `MAP` do original) e `H` a ajuda; o mapa também fica
  sempre visível na tela principal.
- A cada passo em casa seca, **encontro**: uma criatura
  (ogro, troll, hidra, goblin, bruxa, lobo negro,
  serpente ou espectro) guarda um tesouro de **10–99**.
  A **força dela (8–45) é escondida** — a pista é o
  tamanho (pequena/média/enorme) — e a cobiça pelo
  suborno também.
  - **`L` Lutar**: digite quantos pontos de vida gastar.
    Se gastar **pelo menos a força dela**, vence e fica
    com o tesouro; se gastar menos, perde os pontos e
    ainda apanha (−5), e ela continua lá.
  - **`S` Subornar**: ofereça tesouro digitado; ela
    aceita se a oferta alcançar a cobiça escondida e
    some no brejo; se recusar, fica com a oferta e morde
    (−8 de vida).
  - **`F` Fugir**: 65% de voltar à casa anterior sem
    tesouro; se ela pegar você, perde vida e decide de
    novo.
  - **`M` Magia**: derrota a criatura sem custo e fica
    com o tesouro (se tiver magia).
- Às vezes o passo é de sorte (15%): fonte de vida
  (+20), magia achada (+1) ou bolsa de tesouro. Vencer
  uma luta também pode render uma magia (20%).
- **Pontos** na vitória: tesouro + vida restante + 25 por
  magia; recorde enquanto o programa estiver ligado. Som
  AY original: passo/encontro, luta, suborno, fuga,
  magia, vitória e morte.

Adaptações declaradas: a saída na casa inicial, o mapa
sempre visível (ampliável com `M`), começar com 1 magia,
os valores (vida 200, força 8–45, tesouro 10–99, 16
brejos, chances de fuga/sorte) e os nomes das criaturas
são regras próprias dentro do quadro descrito.

## Duas versões: colorida CG6 e fiel RG6

Mesmo fonte (`src/perilous-swamp.c`, `-DVIDEO_RG6=0/1`),
mesma lógica e grade lógica 128×192:

- **Colorida — CG6** (`perilous-swamp-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 =
  0x98` (CSS=0: verde, amarelo, azul, vermelho). Casas
  secas **verdes**, brejo **azul** com ondinhas, você e
  os textos **amarelos**, princesa e grade **vermelhas**.
- **Fiel monocromática — RG6** (`perilous-swamp-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, preto sobre branco,
  porta `0x80 = 0x9E` (CSS=1), como a tela do ZX81 —
  inclusive as **casas de brejo pretas** das descrições.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título: é um jogo de
mapa, painel e texto digitado — nome e tamanho da
criatura, tesouro guardado, quantidades de luta/suborno
digitadas e mensagens precisam coexistir com o tabuleiro
9×9, e no SG6 (64×48 elementos, uma cor por célula) o
texto viraria letras de bloco de 16 colunas, sem espaço
para painel, encontro e mensagens juntos. Registro de
hardware: no MC-1000 de fábrica o A/S da porta `$80` é
global (tela inteira em texto, SG4 ou SG6), sem misturar
texto com blocos, e o EMU1000 não renderiza SG6. A fiel
fica em **RG6** e a colorida em **CG6**.

## Controles

Jogo de teclado digitado (sem joystick):

| Ação | Tecla |
|---|---|
| Título/fim: começar/voltar | `ENTER` (ou espaço) |
| Andar 1 casa (8 direções) | `Q W E` / `A D` / `Z X C` |
| Mapa ampliado / ajuda | `M` / `H` (andando); `ENTER` volta |
| Encontro: lutar / subornar | `L` / `S`, digite o valor e `ENTER` (`DEL` apaga, `X` cancela) |
| Encontro: fugir / magia | `F` / `M` |

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`perilous-swamp-cg6.wav`**
(colorida) ou **`perilous-swamp-rg6.wav`** (fiel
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
7. Na tela de título, comece com **`ENTER`**.

### Se não carregar

- **Versão alternativa (BASIC):**
  `perilous-swamp-cg6-basic.wav` ou
  `perilous-swamp-rg6-basic.wav`, monte do mesmo jeito,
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
de 368 Hz, tesouro espelhado em `MC_SCOREA`/`MC_SCOREB`),
leitura direta da matriz completa pelo AY-3-8910 com o reg7
reescrito a cada varredura e telas redesenhadas por turno
(jogo por turnos; a linha da quantidade é atualizada sozinha
ao digitar).

- **Limite duro de 16 KB respeitado**: BSS termina em
  `$34C8` (CG6 gaming), `$36A6` (CG6 basic), `$34B6` (RG6
  gaming) e `$3694` (RG6 basic) — tudo abaixo de `$4000`,
  com folga de pilha de mais de 2,3 KB em todas as fitas.
  O `build.sh` confere isso a cada recompilação.
- Um jogador só; valores numéricos são regras próprias
  inspiradas na descrição pública.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py perilous-swamp-cg6 /tmp/cg6.ppm
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py perilous-swamp-rg6 /tmp/rg6.ppm
```

**20/20 verificações OK em cada versão**: vídeo (porta
`0x98` CG6 / `0x9E` RG6), página do modo de jogo
inicializada, título desenhado, começo com 200 de vida, 0
de tesouro e 1 magia, saída em (0,8) com **16 brejos,
princesa longe e caminho seco existindo**, beira oeste
recusada sem andar, **ajuda `H` e mapa `M` com volta**, e
um **herói automático digitando de verdade na matriz** —
fuga tentada na primeira criatura, **magia na segunda**,
**luta gastando exatamente a força escondida, com `DEL`
corrigindo**, **suborno pela cobiça exata**, e estratégia
de suborno/magia/luta/fuga daí em diante — até **resgatar
a princesa e voltar à saída (vitória)**, com pontos e
recorde; depois novo jogo e **morte** lutando com 1 ponto
por vez até a vida acabar. As prévias saem do framebuffer
desse teste (título e primeiro encontro).

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do teclado **não
estão provados até rodar no MAME4droid do Marcelo** — em
especial a RG6, que depende do modo RG6 do MC6847 no
emulador. Se algo sair deslocado, com cor errada ou sem
responder ao teclado, uma foto da tela resolve o diagnóstico.

## Arquivos

- `src/perilous-swamp.c` — código-fonte completo e original
  (as duas versões por `-DVIDEO_RG6`).
- `perilous-swamp-cg6.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$34C8`).
- `perilous-swamp-cg6-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$36A6`).
- `perilous-swamp-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$34B6`).
- `perilous-swamp-rg6-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3694`).
- `perilous-swamp-*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview-cg6.png` / `preview-title-cg6.png` — prévia do
  encontro e do título da colorida (framebuffer do smoke,
  ×4); `preview.png` / `preview-title.png` são cópias
  dessas.
- `preview-rg6.png` / `preview-title-rg6.png` — idem, da
  fiel monocromática.
