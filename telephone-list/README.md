# Telephone List — MC-1000

Preparado por Marcelo Coelho Silva.

Conversão ZX 81 → MC-1000, sequência 383, item 2/4.

## Origem e troca declarada

O cogitado era **"The Waiter and the Rat"**. Nas buscas não foi
localizada nenhuma edição ZX81/TS1000 confirmada desse título — só
aparecem "Waiter" e "Waiter, Waiter" de ZX Spectrum; é
conto/fábula clássica, sem jogo ZX81 localizado. Aplicada a regra de
troca, o substituto é um programa ZX81 confirmado ainda não
convertido:

- **Telephone List**, programa 14 (16K) do Appendix 3 de
  **ZX81 BASIC Book**, de **Robin Norman** (Newnes, 1982),
  **pp. 144–147**.
- Corpo da edição conferido: banco de dados doméstico para ZX81 de
  nomes e números de telefone, com menu listar / novo / achar /
  apagar; a busca usa só as três primeiras letras do nome, de modo
  que achar um nome também traz os vizinhos de mesmas iniciais.

Nenhuma listagem, código, arte ou ROM do original foi copiada; a
mecânica foi recriada do título e da descrição pública, com as
adaptações declaradas abaixo.

## Anti-duplicado

- Slug `telephone-list`, título e variantes (com hífen, com espaço e
  tudo junto, `telephonelist`) livres no catálogo
  (`CATALOGO-ZX81.md`), no `repo/` e em todas as pastas
  `sequencia-*/` na conferência feita antes de renomear a pasta
  reservada `cogitado-waiter-rat/`.
- Fonte + edição + página (ZX81 BASIC Book, Newnes 1982, programa
  14, pp. 144–147) também livres; os demais programas do Appendix 3
  já estavam convertidos, exceto o programa 3.
- Candidato descartado na triagem: Random Barchart (programa 3,
  p. 124), vizinho de Bar Chart já convertido (sequência 347).
- Nenhum irmão da sequência 383 reivindicou este substituto
  (irmãos conferidos durante o trabalho: `machine-code-tutor`,
  `magic-square`, `printman`).

## Como jogar

Pedido de nome na agenda — por exemplo, "ACHE:RIBEIRO". A busca
pelas três primeiras letras traz **4 cartões com nomes vizinhos**
das mesmas iniciais (RIBEIRO, RIBAS, RIBOLI, RIBAMAR); escolha o
**nome exato**. O acerto revela o telefone ("FONE 4821 +pontos").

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
- A posição do cartão certo e os telefones são sorteados a cada
  busca; os grupos de vizinhos são nomes genéricos criados para
  esta conversão.

### Título

- **A** — nível: fácil (vizinhos de três iniciais, 60 s por busca),
  normal (mistura de grupos, 50 s) e difícil (vizinhos de quatro ou
  cinco iniciais, como MARIA/MARINA/MARIO/MARISA, 40 s).
- **B** — cota: **6 ou 10 buscas**.
- **H** — ajuda.
- **ENTER/M** joga no teclado; joystick 1 também começa.
- Pausa com **ESPAÇO**; na pausa, **ENTER** volta, **R** recomeça e
  **T** volta ao título.

## Adaptações declaradas

- O banco de dados original virou jogo de busca contra o relógio,
  com cartões de vizinhos, vidas, cota, níveis e pontuação — nada
  disso existia no programa do livro.
- O menu listar/novo/achar/apagar aparece na tela como referência,
  com o "F ACHE" destacado; só a operação de achar é jogável.
- Nomes e telefones são gerados/criados para esta conversão;
  nenhum dado do livro foi reproduzido.
- Cena de agenda/telefone desenhada do zero para o MC-1000.
- Na versão SG6 o menu da agenda é mostrado em duas colunas de
  blocos para caber legível na tela de blocos, sem misturar texto;
  o placar também é em blocos.

## Versões e fitas

Mesmo fonte C (`src/telephone-list.c`), três modos de vídeo, cada um
em gaming/TLOAD e em reserva BASIC — 6 builds, 12 arquivos WAV/CAS,
mais `.bin` e `.map` de cada build:

| Build | Vídeo | Carga |
|---|---|---|
| `telephone-list` | CG6 colorida | gaming/TLOAD |
| `telephone-list-basic` | CG6 colorida | reserva BASIC |
| `telephone-list-mono` | RG6 preto sobre branco (`-DMONO`) | gaming/TLOAD |
| `telephone-list-mono-basic` | RG6 preto sobre branco | reserva BASIC |
| `telephone-list-sg6` | SG6 blocos (`-DSG6`) | gaming/TLOAD |
| `telephone-list-sg6-basic` | SG6 blocos | reserva BASIC |

Compilado com z88dk `+mc1000` (o do Freeway), `-Cz--audio
-Cz--fast`. Gaming mode com IRQ própria, matriz de teclado pelo
AY-3-8910 com reg7 reescrito e desenho incremental. Reconstruir com
`./build.sh`.

### BSS_END dos 6 builds (todos < $4000)

| Build | BSS_END |
|---|---|
| CG6 gaming | $3A3B |
| CG6 BASIC | $3C19 |
| RG6 gaming | $39CC |
| RG6 BASIC | $3BAA |
| SG6 gaming | $37ED |
| SG6 BASIC | $39CB |

## Testes

Smoke test sem pokes em `tests/smoke_z80.py`, verde nas três versões
(título A/B/H, ajuda, Q inerte no teclado, erro em cartão, metade da
cota com vida extra, cota 6 completa com bônus, cota 10, nível
difícil com vizinhos de quatro/cinco iniciais, timeout, pausa
ESPAÇO com ENTER/R/T, joystick 1 com Q=baixo e derrota por vidas):

- CG6: **102/102**
- RG6: **103/103** (base + 1, checagem extra de preto sobre branco)
- SG6: **102/102**

Previews conferidos visualmente: `preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

## Ressalvas

- Testado em emulador (smoke Z80); sem teste em hardware real nem no
  MAME4droid registrado.
- Os WAV foram gerados com `-Cz--fast`; em hardware real, se a carga
  falhar, regerar sem `--fast`.
- Na SG6 a decoração do telefone é omitida para o menu e os cartões
  caberem legíveis em blocos; a mecânica é idêntica.
