# List Option — MC-1000

Preparado por Marcelo Coelho Silva.

Conversão ZX 81 → MC-1000, sequência 382, item 2/4.

## Origem e troca declarada

O cogitado era **"The Captain and the Rat"**. Nas buscas não foi
localizada nenhuma edição ZX81/TS1000 confirmada desse título — é
conto/fábula clássica, sem jogo ZX81 localizado. Aplicada a regra de
troca, o substituto é um type-in ZX81 confirmado ainda não convertido:

- **List Option**, de **Stephen Bugg**, publicado em
  **ZX Computing, outubro/novembro de 1984, p. 99**.
- O índice de type-ins da ZX Computing classifica o programa como
  utilitário BASIC para ZX81 (`[U/1/B]`, em que 1 = ZX81) — não é
  Spectrum nem ZX80.

Nenhuma listagem, código, arte ou ROM do original foi copiada; a
mecânica foi recriada do título e da descrição pública, com as
adaptações declaradas abaixo.

## Anti-duplicado

- Slug `list-option`, título e variantes (com hífen, com espaço e
  tudo junto, `listoption`) livres no catálogo (`CATALOGO-ZX81.md`),
  no `repo/` e em todas as pastas `sequencia-*/` na conferência feita
  antes de renomear a pasta reservada `cogitado-captain-rat/`.
- Fonte + edição + página (ZX Computing, out/nov 1984, p. 99) também
  livres.
- Candidatos descartados na triagem por já convertidos ou variante
  de já convertido: 3-Dimensional Cubes (= Three-Dimensional Cubes,
  sequência 336), Biorhythm Calculator (~ Biorhythms), Calculating
  VAT (~ VAT), Gobang, 3D Bowling, All at Sea, Adding Machine,
  Elephant's Graveyard (= Elephants Graveyard) e House Name File
  (= House Names).
- Nenhum irmão da sequência 382 reivindicou este substituto
  (irmãos conferidos durante o trabalho: `reaction-timer`,
  `bugbite`, `met-plot`).

## Como jogar

Diante da listagem de **5 linhas numeradas** (número + palavra-chave
BASIC), escolha entre **4 cartões** a opção de LIST que cobre
exatamente as linhas pedidas — por exemplo, "LISTE 40 A 70" pede o
cartão `40-70`, sem faltar nem sobrar linha.

- **O/P** e **A/Z** movem o cursor entre os cartões; **M** confirma.
  Quem começa escolhe o controle: teclado (M/ENTER) ou joystick 1
  (fogo/direções), sem misturar os dois. **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Cartão errado sai do jogo (vira "ERRADO"), custa **50 pontos** e
  **5 segundos**; tentar o mesmo cartão de novo avisa "JA TENTOU!".
- Tempo esgotado custa uma vida. São **3 vidas**, com **vida extra na
  metade da cota**.
- Acerto vale **100 pontos + 2 por segundo restante**. Fechar a cota
  dá bônus de **300 + 100 por vida** restante.
- Distratores: começar uma linha antes, terminar uma linha depois e
  começar uma linha depois, com a posição do cartão certo sorteada a
  cada listagem.

### Título

- **A** — nível: fácil (linhas de 10 em 10 a partir de base baixa,
  60 s por listagem), normal (base maior, 50 s) e difícil (linhas de
  5 em 5, base maior ainda, 40 s).
- **B** — cota: **6 ou 10 listagens**.
- **H** — ajuda.
- **ENTER/M** joga no teclado; joystick 1 também começa.
- Pausa com **ESPAÇO**; na pausa, **ENTER** volta, **R** recomeça e
  **T** volta ao título.

## Adaptações declaradas

- O utilitário original de opção de listagem virou jogo de leitura
  de listagem contra o relógio, com cartões de faixa, distratores,
  vidas, cota, níveis e pontuação — nada disso existia no type-in.
- As linhas mostradas são geradas (número + palavra-chave genérica
  do BASIC: PRINT, GOTO, LET, IF, FOR, NEXT, INPUT, REM, POKE,
  PLOT); nenhuma linha do programa original foi reproduzida.
- Cena de listagem/folha desenhada do zero para o MC-1000.
- Na versão SG6 as cinco linhas são mostradas em duas colunas de
  blocos (3 + 2) para caberem legíveis na tela de blocos, sem
  misturar texto; o placar também é em blocos.

## Versões e fitas

Mesmo fonte C (`src/list-option.c`), três modos de vídeo, cada um em
gaming/TLOAD e em reserva BASIC — 6 builds, 12 arquivos WAV/CAS,
mais `.bin` e `.map` de cada build:

| Build | Vídeo | Carga |
|---|---|---|
| `list-option` | CG6 colorida | gaming/TLOAD |
| `list-option-basic` | CG6 colorida | reserva BASIC |
| `list-option-mono` | RG6 preto sobre branco (`-DMONO`) | gaming/TLOAD |
| `list-option-mono-basic` | RG6 preto sobre branco | reserva BASIC |
| `list-option-sg6` | SG6 blocos (`-DSG6`) | gaming/TLOAD |
| `list-option-sg6-basic` | SG6 blocos | reserva BASIC |

Compilado com z88dk `+mc1000` (o do Freeway), `-Cz--audio
-Cz--fast`. Gaming mode com IRQ própria, matriz de teclado pelo
AY-3-8910 com reg7 reescrito e desenho incremental. Reconstruir com
`./build.sh`.

### BSS_END dos 6 builds (todos < $4000)

| Build | BSS_END |
|---|---|
| CG6 gaming | $3663 |
| CG6 BASIC | $3841 |
| RG6 gaming | $35F4 |
| RG6 BASIC | $37D2 |
| SG6 gaming | $3474 |
| SG6 BASIC | $3652 |

## Testes

Smoke test sem pokes em `tests/smoke_z80.py`, verde nas três versões
(título A/B/H, ajuda, Q inerte no teclado, erro em cartão, metade da
cota com vida extra, cota 6 completa com bônus, cota 10, nível
difícil com passo 5, timeout, pausa ESPAÇO com ENTER/R/T, joystick 1
com Q=baixo e derrota por vidas):

- CG6: **101/101**
- RG6: **102/102** (base + 1, checagem extra de preto sobre branco)
- SG6: **101/101**

Previews conferidos visualmente: `preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

## Ressalvas

- Testado em emulador (smoke Z80); sem teste em hardware real nem no
  MAME4droid registrado.
- Os WAV foram gerados com `-Cz--fast`; em hardware real, se a carga
  falhar, regerar sem `--fast`.
- Na SG6 a decoração da folha é omitida para as linhas caberem
  legíveis em blocos; a mecânica é idêntica.
