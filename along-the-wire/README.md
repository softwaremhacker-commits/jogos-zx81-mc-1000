# Along the Wire — ZX 81 → MC-1000

Preparado por Marcelo Coelho Silva.

Conversão para o CCE MC-1000 (16 KB, modo de jogo) do type-in
**Along the Wire**, de **Daniel Haywood**, publicado na revista
**ZX Computing**, edição de **outubro/novembro de 1982, p. 114**
(jogo em BASIC para ZX81, conforme a lista de type-ins da revista,
que registra título, autor, edição, página e máquina).

## Troca declarada

O cogitado da sequência 343 era a fábula de Esopo **"The Horse and
the Wolf"**. Não foi localizada edição ZX81/TS1000 confirmada desse
título: é uma fábula, sem jogo ZX81 localizado nas buscas. Por isso
entra, como substituto declarado, o type-in ZX81 confirmado
**Along the Wire** (ZX Computing, out/nov 1982, p. 114), ainda não
convertido — título e slug conferidos livres no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (com/sem hífen, revista + edição
+ página), e o corpo da edição conferido pela lista de type-ins:
3D Noughts and Crosses, Earth Attack, Graphical Golf, Planet,
Statistics e Treasure Trail da mesma edição são programas Spectrum;
3D Maze é ZX80; Grand Prix Driver e Death Race já foram convertidos.
A pasta reservada `cogitado-horse-wolf/` foi renomeada para
`along-the-wire/` só após confirmar o destino livre.

Sem ROM, código, arte ou listagem copiados: a mecânica foi recriada
a partir do título e da descrição pública — seguir um percurso
paralelo ao fio desenhado na tela, sempre por cima dele, até o fim —
com as adaptações declaradas abaixo.

## Como jogar

Uma faísca avança sozinha, de coluna em coluna, por cima de um fio
torto esticado entre dois postes. Você sobe e desce para acompanhar
o fio sem tocar nele e chegar ao poste do fim.

- **A/Z** (ou joystick 1 cima/baixo): sobe/desce a faísca.
- Pontos pela proximidade a cada coluna nova: colado no fio
  (distância 1) vale 15, distância 2 vale 8, distância 3 vale 3;
  mais longe não vale nada, e **3 colunas seguidas longe demais**
  custam uma vida ("perdeu o fio"). **Tocar o fio** também custa
  uma vida.
- **M** (ou fogo do joystick): salto de 2 casas para cima, com
  **3 cargas**; cada travessia completa recarrega 1 carga.
- Chegar ao poste do fim completa a travessia: 50 pontos (+25 por
  nível) além dos pontos de proximidade. A cada 5 travessias o fio
  é **dourado** e vale o dobro.
- Nos níveis normal e difícil, **rajadas de vento** cruzam o topo e
  empurram a faísca uma casa para baixo (sem encostar no fio).
- **A** no título escolhe o nível (fácil lento e sem vento, normal,
  difícil rápido e com o fio mais torto); **B** escolhe a cota
  (**6 ou 10 travessias**); **H** abre a ajuda. ENTER começa no
  teclado; quem começa escolhe o controle (teclado ou joystick 1),
  sem misturar. Q é inerte no teclado (é o "baixo" do joystick 1).
- **ESPAÇO** pausa: ENTER volta, R recomeça, T volta ao título.
- 3 vidas; metade da cota dá vida extra; cumprir a cota rende bônus
  de 300 + 100 por vida restante.

Textos em pt-BR sem acentos, como pede o conjunto.

## Versões e fitas

Mesmo fonte C (`src/along-the-wire.c`), três versões de vídeo, cada
uma com build gaming/TLOAD e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas (WAV/CAS), mais `.bin`/`.map` de cada build.

| Build | Vídeo | Carga |
|---|---|---|
| `along-the-wire` | CG6 colorida | gaming/TLOAD |
| `along-the-wire-basic` | CG6 colorida | BASIC |
| `along-the-wire-mono` | RG6 fiel, preto sobre branco (`-DMONO`) | gaming/TLOAD |
| `along-the-wire-mono-basic` | RG6 fiel, preto sobre branco (`-DMONO`) | BASIC |
| `along-the-wire-sg6` | SG6 em blocos (`-DSG6`) | gaming/TLOAD |
| `along-the-wire-sg6-basic` | SG6 em blocos (`-DSG6`) | BASIC |

Build com z88dk `+mc1000` local, `-Cz--audio -Cz--fast`, via
`./build.sh`. `BSS_END` dos seis builds (todos < `$4000`):

- `along-the-wire.bin` — BSS_END `$3534`
- `along-the-wire-basic.bin` — BSS_END `$3712`
- `along-the-wire-mono.bin` — BSS_END `$34C3`
- `along-the-wire-mono-basic.bin` — BSS_END `$36A1`
- `along-the-wire-sg6.bin` — BSS_END `$3289`
- `along-the-wire-sg6-basic.bin` — BSS_END `$3467`

Modo de jogo, IRQ própria, matriz de teclado direta via AY-3-8910
com reg7 reescrito, desenho incremental da cena.

## Testes

`tests/smoke_z80.py` (sem pokes) verde nas três versões:

- CG6: 104/104
- RG6 (`-DMONO`): 105/105 (checagem extra de preto sobre branco)
- SG6 (`-DSG6`): 104/104

O smoke cobre título, nível, cota, ajuda, teclado e joystick,
Q inerte, subir/descer, salto com M e recarga, travessias colado
no fio pilotadas pela leitura do fio, tocar o fio custando vida,
metade da cota com vida extra, travessia dourada, cota cumprida e
vitória, pausa (ENTER/R/T), cota 10, nível difícil, vento no
joystick, derrota e `BSS_END < $4000`.

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

## Ressalvas

- Na versão SG6 a cena é em blocos de cor, sem os desenhos finos da
  CG6/RG6; o placar e os textos seguem legíveis.
- Ainda sem teste no MAME4droid/hardware real; validado no simulador
  Z80 do smoke.
