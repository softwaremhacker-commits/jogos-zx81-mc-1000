# Arithmetic Mean — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 386 da frente ZX 81 - MC 1000. A **série de
números** do programa original vira partida: de quatro a
seis números aparecem na tela e o jogador completa
**“MEDIA = ?”** escolhendo um de **quatro cartões** —
somar tudo e dividir pela quantidade, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pedlar and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Arithmetic Mean**, programa do livro **Getting
  Acquainted With Your ZX81**, de Tim Hartnell (Creative
  Computing Press, **1982**), página **11**;
- o corpo da edição confere a mecânica: o programa
  pergunta quantos números serão digitados, aceita a
  série um a um (mostrando quantos faltam) e imprime o
  total e a média (mean), truncada a duas casas decimais.

Anti-duplicado: slug `arithmetic-mean`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`arithmetic-series-quiz`, `arithmetic-with-a-smile` e
`arithmetic-race` — são outros programas; o
`Echochamber` do mesmo livro já foi convertido como
`echo-chamber` por outra fonte, e a página 11 desse
livro estava livre. A pasta reservada
`cogitado-pedlar-rat/` foi renomeada para
`arithmetic-mean/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 386
(`pattern-master`, `random-bar-chart`) não reivindicavam
o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra a **série de números** em duas fileiras,
  o lembrete “SOME E DIVIDA”, a pergunta “MEDIA = ?” em
  destaque e **quatro cartões** de resposta em grade
  2×2, com o cursor “>” no cartão escolhido. A série é
  montada em pares simétricos em torno da média, logo a
  média é sempre inteira; os distratores são valores
  vizinhos acima e abaixo dela, embaralhados.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma série nova.
  Erro ou tempo esgotado mostra “ERA …” com a média
  certa, zera a sequência e custa **uma vida**.
- **Nível (A):** 4 números com média 5–20 / 5 números
  com média 10–40 / 6 números com média 20–80 e tempo
  por série de 20/15/10 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da série, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era um utilitário sem jogador: ele só
  recebia a série digitada e imprimia total e média.
  Escolher a média entre quatro cartões, os distratores
  vizinhos, a média sempre inteira (pares simétricos), o
  tempo por série, os níveis de quantidade/faixa, as
  vidas, a cota de 6/10 acertos, os pontos e os bônus
  são acréscimos do padrão da frente para partida solo
  curta. Do original vem a série de números cuja média
  é o resultado procurado.
- Na SG6 a tela vai em blocos, com série, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/arithmetic-mean.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arithmetic-mean.wav` / `arithmetic-mean.cas` | `arithmetic-mean-basic.wav` / `arithmetic-mean-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arithmetic-mean-mono.wav` / `arithmetic-mean-mono.cas` | `arithmetic-mean-mono-basic.wav` / `arithmetic-mean-mono-basic.cas` |
| SG6 em blocos | `arithmetic-mean-sg6.wav` / `arithmetic-mean-sg6.cas` | `arithmetic-mean-sg6-basic.wav` / `arithmetic-mean-sg6-basic.cas` |

Na CG6, fundo azul com série e cartões amarelos e os
números em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (série,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `arithmetic-mean` | `$2D67` |
| `arithmetic-mean-basic` | `$2F45` |
| `arithmetic-mean-mono` | `$2D8A` |
| `arithmetic-mean-mono-basic` | `$2F68` |
| `arithmetic-mean-sg6` | `$2E93` |
| `arithmetic-mean-sg6-basic` | `$3071` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê média, soma, números, cartões e cursor da memória e
  confere que a soma dos números é média × quantidade —
  movimentos do cursor nas quatro direções, Q inerte no
  teclado, cota de 6 acertos pelo teclado com vida extra
  na metade, pausa, cota 10, acerto pelo joystick 1 e
  derrota por erros:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
