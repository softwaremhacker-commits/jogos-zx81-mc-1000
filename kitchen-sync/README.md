# Kitchen Sync — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 433 da frente ZX 81 - MC 1000.
Virando a mesa contra o banco: dado o
financiamento da casa, achar o valor que falta
entre pagamento mensal, valor presente, taxa e
número de pagamentos. O jogador escolhe a
resposta certa entre quatro cartões, antes que
o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Daimyos Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **Kitchen Sync**, coluna de **Alan Groupe** na
  revista **SYNC**, **vol. 3, nº 6**,
  **novembro/dezembro de 1983**, páginas
  **11–12**, artigo **“Turning Tables on the
  Bank”**;
- o sumário e o corpo da edição foram conferidos:
  é um programa type-in para ZX81/TS1000 que
  calcula o financiamento da casa a partir de três
  dos quatro valores **P** (pagamento mensal),
  **V** (valor presente, o valor emprestado),
  **I** (taxa de juros do período) e **N** (número
  de pagamentos), pela fórmula da anuidade.

Anti-duplicado: slug `kitchen-sync`, título e
fonte revista+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. A
coluna Kitchen Sync é recorrente na SYNC; o
convertido é o artigo das pp. 11–12 da edição
acima, identificado pelo subtítulo.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre um de **12 cenários** de
  financiamento sorteado, com o enunciado no
  quadro (linhas 10–40): o pagamento mensal P
  dados V, I e N; o valor V dados P, I e N; a
  taxa anual I dados P, V e N; os meses N dados
  P, V e I; os anos do prazo; o total pago
  P × N; e os juros, total menos V. Nos
  cenários, V vai de 8000 a 24000, I de 6,0 a
  12,5 ao ano, N de 60 a 240 meses e P é o
  pagamento calculado pela fórmula da anuidade
  P = V·i/(1−(1+i)^−N), com i = I/1200 ao mês,
  arredondado ao inteiro.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (passo conforme a
  grandeza: 1, 10, 100 ou 1000; 0,5 na taxa;
  12 nos meses); **M** (ou fogo) confirma. Erro
  ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do total pago e dos
  juros. **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o utilitário que calcula qualquer
  um dos quatro valores P, V, I e N dados os
  outros três; virou partida solo curta: quiz de
  4 cartões sobre esses valores (mais anos, total
  pago e juros, derivados deles), 7 perguntas
  girando sobre 12 cenários fixos, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema, os quatro valores e a fórmula da
  anuidade.
- A taxa é mostrada ao ano (no original, I é a
  taxa do período mensal) e o pagamento P dos
  cenários é arredondado ao inteiro; total pago
  e juros usam esse P arredondado e só saem dos
  6 cenários curtos, para caber no inteiro de
  16 bits.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/kitchen-sync.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `kitchen-sync.wav` / `.cas` | `kitchen-sync-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `kitchen-sync-mono.wav` / `.cas` | `kitchen-sync-mono-basic.wav` / `.cas` |
| SG6 em blocos | `kitchen-sync-sg6.wav` / `.cas` | `kitchen-sync-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `kitchen-sync` | `$372B` |
| `kitchen-sync-basic` | `$3909` |
| `kitchen-sync-mono` | `$374E` |
| `kitchen-sync-mono-basic` | `$392C` |
| `kitchen-sync-sg6` | `$38CF` |
| `kitchen-sync-sg6-basic` | `$3AAD` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa do cenário (conferindo P pela
  fórmula da anuidade), confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
