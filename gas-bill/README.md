# Gas Bill — ZX 81 → MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 320 da frente ZX 81 - MC 1000.

## Origem e troca declarada

O cogitado desta sequência era **"The Thief and His Mother"**, fábula de
Esopo. Não foi localizada edição ZX81/TS1000 confirmada dele: é fábula,
sem jogo ZX81 confirmado nas buscas. Entra, portanto, como **troca
declarada**, e o substituto convertido é um type-in ZX81 confirmado ainda
não convertido:

- **Gas Bill**, de George Skinner, **Home Computing Weekly nº 30**,
  27 de setembro a 3 de outubro de 1983, **p. 23** (matéria nas
  pp. 22–23). O corpo da edição confere: são três programas simples para
  o **ZX81** do autor — Horse Racing, Gas Bill e Electricity Bill — para
  calcular ganhos nas corridas e contas de energia. O Gas Bill confere/
  prevê a conta de gás informando a leitura atual do medidor, a leitura
  da conta anterior, os BTU por pé cúbico, os pence por therm e a taxa
  fixa (standing charge).

Anti-duplicado feito antes de renomear a pasta reservada
(`cogitado-thief-mother/` → `gas-bill/`): título e slug livres no catálogo
da frente, em `repo/` e em todas as `sequencia-*/`, incluindo variantes
com e sem hífen (`gas-bill`/`gasbill`), o título "Gas Bill", o autor e a
fonte (revista + edição + página). O "Thief" da Sinclair Programs de
dezembro de 1983 é programa de Spectrum no corpo da edição, e
"Electricity Bill" já foi convertido de outra fonte — nenhum dos dois é
este jogo.

Sem ROM, código, arte ou listagem copiados: a mecânica foi recriada a
partir do título e da descrição pública no corpo da edição, com as
adaptações abaixo declaradas.

## Como jogar

Cada rodada é uma conta de gás. A tela mostra a leitura anterior e a
atual do medidor (com a diferença **D**), os **BTU** por pé cúbico, o
preço por therm em pence e a taxa fixa **T**, também em pence. A conta
certa é:

- therms = diferença × BTU / 1000
- total (pence) = therms × preço + taxa fixa

Quatro cartões com totais em pence aparecem na parte de baixo da tela;
só um é o total certo (os outros esquecem a taxa fixa ou erram o consumo
em alguns therms). Escolha o cartão certo antes de o relógio zerar.

- **O/P** (ou **A/Z**) escolhe o cartão; **M** confirma. No joystick 1,
  esquerda/direita (ou cima/baixo) escolhe e o fogo confirma. Quem
  começa a partida escolhe o controle, sem misturar teclado e joystick;
  **Q** é inerte no teclado (é o "baixo" do joystick 1).
- Cartão errado ou relógio zerado custa uma vida; são 3 vidas.
- **A** no título muda o nível (fácil/normal/difícil): relógio de
  60/45/30 segundos e faixas de BTU e preço mais largas nos níveis
  maiores. **B** muda a cota: **6 ou 10 contas** certas. **H** abre a
  ajuda com a fórmula.
- Metade da cota dá vida extra; cumprir a cota dá bônus de 300 pontos
  mais 100 por vida restante. Cada conta certa vale
  100 + 2 × segundos restantes + 25 × nível.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T volta ao título).

## Adaptações declaradas

- O utilitário de cálculo virou jogo de escolher o total certo entre 4
  cartões, contra o relógio, com vidas, cota, níveis e placar — nada
  disso existe no type-in original.
- Leitura do medidor em centenas de pés cúbicos e 1 therm = 100.000 BTU,
  de modo que therms = diferença × BTU / 1000 sai inteiro com os valores
  sorteados (BTU 1000 no fácil; 1000/1200 no normal; 800/1000/1200 no
  difícil), para a conta ser feita de cabeça.
- Casa, medidor, chama, cano e cartões são desenho novo em grade 20×10,
  com desenho incremental; textos em pt-BR sem acentos.

## Versões e fitas

Mesmo fonte C (`src/gas-bill.c`), três versões, cada uma em modo de jogo
(gaming/TLOAD) e em reserva BASIC — 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build:

| Build | Versão | Fitas |
|---|---|---|
| `gas-bill` | CG6 colorida, gaming/TLOAD | `gas-bill.wav` / `.cas` |
| `gas-bill-basic` | CG6 colorida, reserva BASIC | `gas-bill-basic.wav` / `.cas` |
| `gas-bill-mono` | RG6 fiel preto sobre branco (`-DMONO`), gaming/TLOAD | `gas-bill-mono.wav` / `.cas` |
| `gas-bill-mono-basic` | RG6, reserva BASIC | `gas-bill-mono-basic.wav` / `.cas` |
| `gas-bill-sg6` | SG6 em blocos (`-DSG6`), gaming/TLOAD | `gas-bill-sg6.wav` / `.cas` |
| `gas-bill-sg6-basic` | SG6 em blocos, reserva BASIC | `gas-bill-sg6-basic.wav` / `.cas` |

Compilação com o z88dk `+mc1000` local do Freeway, `-Cz--audio
-Cz--fast`, via `./build.sh`, que confere `BSS_END < $4000` em todos os
builds:

- CG6 gaming: `BSS_END=$362F`
- CG6 BASIC: `BSS_END=$380D`
- RG6 gaming: `BSS_END=$35CF`
- RG6 BASIC: `BSS_END=$37AD`
- SG6 gaming: `BSS_END=$35C1`
- SG6 BASIC: `BSS_END=$379F`

## Teste

Smoke sem pokes em `tests/smoke_z80.py` (simulação Z80, matriz de
teclado via AY-3-8910 com reg7 reescrito, IRQ própria): título, A/B/H,
início por teclado e por joystick, Q inerte, fórmula e cartões
conferidos, piloto calculando a conta até a metade (vida extra) e até a
cota de 6, bônus, pausa ENTER/R/T, cota de 10, cartão errado custando
vida e derrota por vidas zeradas. Verde nas três versões: CG6 83/83,
RG6 84/84 (checagem extra preto sobre branco), SG6 83/83. Os 6 previews
(`preview*.png`) foram conferidos visualmente.

## Ressalvas

- Na versão SG6 a tela é cheia em blocos e o placar também é em blocos,
  sem misturar texto e blocos célula a célula; os números das contas
  ficam mais rudes de ler que na CG6/RG6.
- Sem teste registrado no MAME4droid nem em hardware real; a conferência
  foi por simulação Z80 e pelos previews.
