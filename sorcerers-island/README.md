# Sorcerer's Island (ZX81) — MC-1000

Conversão do **Sorcerer's Island** da **Psion** para o
**Sinclair ZX81** (cassete *Fantasy Games*, 1981, lado B;
16K) para o **CCE MC-1000**, recriada do zero em C (z88dk,
alvo `+mc1000`) a partir de descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código, texto, gráfico ou
som original foi copiado; textos em português, desenhos,
valores numéricos e sons são originais.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 12. Não publicado —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Nas descrições públicas consultadas (arquivo de títulos
Sinclair/Psion, resenhas de época do cassete *Fantasy
Games* e descrições posteriores), o Sorcerer's Island é o
jogo maior do cassete, depois do *Perilous Swamp* do lado
A (sequência 11). O jogador está **naufragado numa ilha e
precisa escapar dela**. Um **mapa detalhado pode ser
chamado a qualquer momento**; a cada turno, os **arredores
imediatos** são mostrados. O vocabulário é de **cerca de
dez palavras**. Pelo caminho há **monstros, tesouros e
outros perigos**, e personagens como o **Rei dos Anões** e
o **Grande Feiticeiro**, que podem ajudar na fuga — mas,
maltratados, viram adversários formidáveis; um relato de
época cita também o **Galrog**. **Itens achados importam**
(os nomes dão pistas do uso), dá para **viajar sobre a
água com a ajuda certa** e, ao encontrar a **Porta Dourada
Ornamentada**, a saída está perto. Fontes:
https://www.zx-spectrum-archive.uk/titles/27458-fantasy-games ,
resenha de época reproduzida em
https://spectrumcomputing.co.uk/zxsr.php?id=31800 e
descrição em https://ocean-of-games.com/platform/373/sinclair-zx81/new/5
(consultadas só as descrições; nenhum código foi lido ou
copiado).

## Esta versão

- **Ilha 11×11** sorteada a cada partida: **16 casas de
  água, 12 de floresta** e o **mar** cercando a saída no
  canto nordeste, com **caminho por terra garantido** até
  todos os objetivos (busca em largura na geração;
  corredor de reserva se o sorteio falhar). Você é o `X`
  na praia sudoeste; escape pelo **barco (`B`)** além da
  **Porta Dourada (`D`)**. Painel com vida, tesouro, magia,
  passos, itens e objetivo atual; o mapa fica sempre
  visível e `M` mostra a legenda.
- Começa com **260 pontos de vida, 0 de tesouro e 1
  magia**. Anda uma casa nas **8 direções** com
  `Q W E / A D / Z X C`. Água só se atravessa com
  **jangada ou vento favorável**; floresta fere (−3 de
  vida) sem o **amuleto**; o mar em volta da saída nunca
  se atravessa. A cada passo, os arredores são descritos
  (terra, floresta ou água) e muitas vezes há encontro.
- **Itens** sorteados na ilha: **Jangada (`J`)** atravessa
  a água; **Espada (`E`)** faz a luta render metade a
  mais; **Amuleto (`A`)** protege na floresta e o
  Feiticeiro o reconhece; **Poção (`P`)** cura 50 com `U`.
- **Rei dos Anões (`R`)**, no noroeste: fale com ele (`F`)
  e ofereça tesouro (`S`); por **60** ele entrega a
  **Chave Dourada** da porta. Oferta menor o ofende: ele
  fica com ela e você perde 5 de vida.
- **Grande Feiticeiro (`G`)**, no sudeste: levando o
  amuleto e falando com ele, ganha o **vento favorável**
  (atravessar a água), **+2 magias e +30 de vida**. Sem
  amuleto, ele vende uma magia por **40** de tesouro.
- **Galrog (`!`)** guarda a única passagem por terra até
  a porta: força 55, tesouro 120, cobiça 70. Bem tratado
  (suborno que baste), vira aliado e deixa passar; também
  pode ser vencido na luta ou dormido com magia.
- Encontros: criatura (ogro, troll, hidra, goblin, bruxa,
  lobo, serpente ou espectro) guarda tesouro de **15–109**;
  a **força dela (6–37) é escondida** — a pista é o
  tamanho (pequena/média/enorme) — e a cobiça também.
  - **`L` Lutar**: digite quantos pontos de vida gastar
    (com a espada, rende metade a mais). Se bastar para a
    força dela, vence e fica com o tesouro; se não, perde
    os pontos e ainda apanha (−5), e ela continua lá.
  - **`S` Subornar**: ofereça tesouro digitado; ela
    aceita se a oferta alcançar a cobiça escondida; se
    recusar, fica com a oferta e morde (−8 de vida).
  - **`F` Fugir**: 65% de voltar à casa anterior sem
    tesouro; se ela pegar você, perde vida e decide de
    novo.
  - **`M` Magia**: derrota a criatura sem custo e fica
    com o tesouro (se tiver magia).
- Às vezes o passo é tranquilo (arredores descritos) ou
  de sorte: fonte de vida (+25) ou magia achada (+1).
  Vencer um encontro também pode render uma magia (20%).
- **Pontos** na vitória: tesouro + vida restante + 25 por
  magia + 150 por escapar; recorde enquanto o programa
  estiver ligado. Som AY original: passo/encontro, luta,
  suborno, fuga, magia, vitória e morte.

Adaptações declaradas: o mapa 11×11 sempre visível (com
legenda em `M`, em vez de tela de mapa separada), o
vocabulário de cerca de dez verbos em teclas (andar, mapa,
ajuda, itens, lutar, subornar/oferecer, fugir, magia,
falar, usar, voltar), a cadeia de objetivos (chave com o
rei, Galrog na passagem, barco além da porta), as posições
fixas de Galrog/porta/barco, os valores (vida 260, força
6–37, tesouro 15–109, preços 60/40, 16 águas, 12
florestas, chances) e os nomes das criaturas são regras
próprias dentro do quadro descrito.

## Duas versões: colorida CG6 e fiel RG6

Mesmo fonte (`src/sorcerers-island.c`, `-DVIDEO_RG6=0/1`),
mesma lógica e grade lógica 128×192:

- **Colorida — CG6** (`sorcerers-island-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 =
  0x98` (CSS=0: verde, amarelo, azul, vermelho). Terra
  **verde**, água **azul** com ondinhas amarelas, floresta
  com troncos **vermelhos**, você e os textos **amarelos**.
- **Fiel monocromática — RG6** (`sorcerers-island-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, preto sobre branco,
  porta `0x80 = 0x9E` (CSS=1), como a tela do ZX81 —
  inclusive a **água preta**.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título: é um jogo de
mapa, painel e texto digitado — arredores, nome e tamanho
da criatura, tesouro guardado, quantidades de
luta/suborno/oferta digitadas e mensagens precisam
coexistir com o mapa 11×11, e no SG6 (64×48 elementos,
uma cor por célula) o texto viraria letras de bloco de 16
colunas, sem espaço para painel, encontro e mensagens
juntos. Registro de hardware: no MC-1000 de fábrica o A/S
da porta `$80` é global (tela inteira em texto, SG4 ou
SG6), sem misturar texto com blocos, e o EMU1000 não
renderiza SG6. A fiel fica em **RG6** e a colorida em
**CG6**.

## Controles

Jogo de teclado digitado (sem joystick):

| Ação | Tecla |
|---|---|
| Título/fim: começar/voltar | `ENTER` (ou espaço) |
| Andar 1 casa (8 direções) | `Q W E` / `A D` / `Z X C` |
| Legenda do mapa / ajuda / itens | `M` / `H` / `I` (andando) |
| Usar poção | `U` (andando) |
| Encontro: lutar / subornar | `L` / `S`, digite o valor e `ENTER` (`DEL` apaga, `X` cancela) |
| Encontro: fugir / magia | `F` / `M` |
| Rei/Feiticeiro: falar / oferecer / voltar | `F` / `S` (digite e `ENTER`) / `V` |

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`sorcerers-island-cg6.wav`**
(colorida) ou **`sorcerers-island-rg6.wav`** (fiel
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
7. Na tela de título, comece com **`ENTER`** (a geração da
   ilha leva um instante).

### Se não carregar

- **Versão alternativa (BASIC):**
  `sorcerers-island-cg6-basic.wav` ou
  `sorcerers-island-rg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play
  depois do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no
MAME, `.wav`. As fitas foram geradas com `-Cz--fast`
(timing rápido, para emulador); para hardware real,
recompilar sem esse flag.

## Motor e limites declarados

Mesmo padrão das sequências 01–11: modo de jogo do
MC-1000 inicializado com a IRQ da ROM **não** encadeada
(tick próprio de 368 Hz, tesouro espelhado em
`MC_SCOREA`/`MC_SCOREB`), leitura direta da matriz
completa pelo AY-3-8910 com o reg7 reescrito a cada
varredura e telas redesenhadas por turno (jogo por
turnos; a linha da quantidade é atualizada sozinha ao
digitar).

- **Limite duro de 16 KB respeitado**: BSS termina em
  `$3D04` (CG6 gaming), `$3EE2` (CG6 basic), `$3CEA`
  (RG6 gaming) e `$3EC8` (RG6 basic) — tudo abaixo de
  `$4000`. O `build.sh` confere isso a cada recompilação.
- Um jogador só; valores numéricos são regras próprias
  inspiradas na descrição pública.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador
Z80 genérico (sem BIOS): simula AY-3-8910 com a direção
do reg7 imposta (começando errada de propósito), porta
`0x80` e IRQ de 368 Hz, e lê variáveis do `.map`. A mesma
bateria roda nas duas versões:

```
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py sorcerers-island-cg6 /tmp/cg6.ppm
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py sorcerers-island-rg6 /tmp/rg6.ppm
```

**23/23 verificações OK em cada versão**: vídeo (porta
`0x98` CG6 / `0x9E` RG6), página do modo de jogo
inicializada, título desenhado, começo com 260 de vida, 0
de tesouro e 1 magia, praia em (0,10) com **16 águas, 12
florestas, 3 mares, itens em terra e caminho por terra
até todos os objetivos**, beira oeste recusada sem andar,
**`H`/`I`/`M` sem sair do andar**, e um **herói
automático digitando de verdade na matriz** — fuga
tentada na primeira criatura, **magia na segunda**, **luta
gastando exatamente a força escondida, com `DEL`
corrigindo**, **suborno pela cobiça exata**, e estratégia
daí em diante — até **pegar o amuleto, levá-lo ao Grande
Feiticeiro (vento favorável), comprar a chave do Rei dos
Anões por 60, passar o Galrog, abrir a Porta Dourada e
escapar pelo barco (vitória)**, com pontos e recorde;
depois novo jogo e **morte** lutando com 1 ponto por vez
até a vida acabar. As prévias saem do framebuffer desse
teste (título e primeiro encontro).

**O que ele não prova:** a carga da fita, as cores exatas,
o ritmo e o som no aparelho e a leitura real do teclado
**não estão provados até rodar no MAME4droid do Marcelo**
— em especial a RG6, que depende do modo RG6 do MC6847
no emulador. Se algo sair deslocado, com cor errada ou
sem responder ao teclado, uma foto da tela resolve o
diagnóstico.

## Arquivos

- `src/sorcerers-island.c` — código-fonte completo e
  original (as duas versões por `-DVIDEO_RG6`).
- `sorcerers-island-cg6.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3D04`).
- `sorcerers-island-cg6-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3EE2`).
- `sorcerers-island-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3CEA`).
- `sorcerers-island-rg6-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3EC8`).
- `sorcerers-island-*.map` — símbolos dos builds (o smoke
  lê as variáveis por eles).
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
