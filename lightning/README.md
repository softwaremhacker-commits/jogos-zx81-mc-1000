# Lightning — ZX 81 → MC-1000

Preparado por Marcelo Coelho Silva.

Conversão para o CCE MC-1000 (16 KB, modo de jogo) do type-in
**Lightning**, publicado na revista **Sinclair Programs**, edição de
**setembro/outubro de 1982, p. 32**. O sumário da edição grafa o título
como "Lightening"; a lista de programas ZX80/ZX81 da revista registra
"Lightning". Autor não localizado no texto digitalizado da edição.

## Troca declarada

O cogitado da sequência 340 era a fábula de Esopo **"The Lion and the
Dog"**. Não foi localizada edição ZX81/TS1000 confirmada desse título:
é uma fábula, sem jogo ZX81 localizado nas buscas. Por isso entra, como
substituto declarado, o type-in ZX81 confirmado **Lightning** (Sinclair
Programs, set/out 1982, p. 32), ainda não convertido — título e slug
conferidos livres no catálogo, no `repo/` e em todas as pastas
`sequencia-*/` (com/sem hífen, revista + edição + página), e o corpo da
edição conferido: Paintpad, Clearance, Generate/Graphic Generator,
Amaze, Cube Rotate, Earth Defence e Pattern Maker da mesma edição são
programas Spectrum; Bean Cup é ZX80; Twos Up e Alphabetical Sorting já
foram convertidos; Cover the Box (jul/ago 1982) é o Shut the Box já
feito. A pasta reservada `cogitado-lion-dog/` foi renomeada para
`lightning/` só após confirmar o destino livre.

Sem ROM, código, arte ou listagem copiados: a mecânica foi recriada a
partir do título, com as adaptações declaradas abaixo.

## Como jogar

Uma tempestade ameaça a vila. A nuvem carrega no topo da tela e o raio
desce em zigue-zague, derivando para os lados a cada fileira. Você move
o para-raios sobre rodas para aparar o raio antes que ele caia na vila.

- **O/P** (ou joystick 1 esquerda/direita): move o carro do para-raios.
- **A/Z** (ou joystick cima/baixo): ergue/baixa a ponta. Erguida, ela
  apara o raio uma fileira antes, mas só na coluna exata; baixa, apara
  com tolerância de uma casa para cada lado.
- Cada raio aparado enche **1 das 3 cargas da bateria** e vale pontos
  (50, +25 por nível, +25 se aparar na coluna exata; raio dourado a
  cada 5 raios vale +100).
- **M** (ou fogo do joystick): descarrega a bateria por 40 pontos por
  carga, com o carro parado por 1 segundo. Aparar um raio com a bateria
  cheia causa **sobrecarga** e custa uma vida — descarregue antes!
- Se o raio cair na vila, ou o tempo da rodada acabar, custa uma vida.
- Nos níveis normal e difícil, **rajadas de vento** cruzam o topo e
  empurram o carro uma casa.
- **A** no título escolhe o nível (fácil sem rajada, normal, difícil
  mais rápido); **B** escolhe a cota (**8 ou 12 raios aparados**);
  **H** abre a ajuda. ENTER começa no teclado; quem começa escolhe o
  controle (teclado ou joystick 1), sem misturar. Q é inerte no teclado
  (é o "baixo" do joystick 1).
- **ESPAÇO** pausa: ENTER volta, R recomeça, T volta ao título.
- 3 vidas; metade da cota dá vida extra; cumprir a cota rende bônus de
  300 + 100 por vida restante.

Textos em pt-BR sem acentos, como pede o conjunto.

## Versões e fitas

Mesmo fonte C (`src/lightning.c`), três versões de vídeo, cada uma com
build gaming/TLOAD e reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas
(WAV/CAS), mais `.bin`/`.map` de cada build.

| Build | Vídeo | Carga |
|---|---|---|
| `lightning` | CG6 colorida | gaming/TLOAD |
| `lightning-basic` | CG6 colorida | BASIC |
| `lightning-mono` | RG6 fiel, preto sobre branco (`-DMONO`) | gaming/TLOAD |
| `lightning-mono-basic` | RG6 fiel, preto sobre branco (`-DMONO`) | BASIC |
| `lightning-sg6` | SG6 em blocos (`-DSG6`) | gaming/TLOAD |
| `lightning-sg6-basic` | SG6 em blocos (`-DSG6`) | BASIC |

Build com z88dk `+mc1000` local, `-Cz--audio -Cz--fast`, via
`./build.sh`. `BSS_END` dos seis builds (todos < `$4000`):

- `lightning.bin` — BSS_END `$352D`
- `lightning-basic.bin` — BSS_END `$370B`
- `lightning-mono.bin` — BSS_END `$34BC`
- `lightning-mono-basic.bin` — BSS_END `$369A`
- `lightning-sg6.bin` — BSS_END `$323E`
- `lightning-sg6-basic.bin` — BSS_END `$341C`

Modo de jogo, IRQ própria, matriz de teclado direta via AY-3-8910 com
reg7 reescrito, desenho incremental da cena.

## Testes

`tests/smoke_z80.py` (sem pokes) verde nas três versões:

- CG6: 106/106
- RG6 (`-DMONO`): 107/107 (checagem extra de preto sobre branco)
- SG6 (`-DSG6`): 106/106

O smoke cobre título, nível, cota, ajuda, teclado e joystick, Q inerte,
ponta erguida/baixa, aparar, cair na vila custando vida, bateria cheia,
descarga com M, metade da cota com vida extra, cota cumprida e vitória,
pausa (ENTER/R/T), cota 12, nível difícil, rajada, derrota e
`BSS_END < $4000`.

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

## Ressalvas

- Na versão SG6 a cena é em blocos de cor, sem os desenhos finos da
  CG6/RG6; o placar e os textos seguem legíveis.
- Ainda sem teste no MAME4droid/hardware real; validado no simulador
  Z80 do smoke.
