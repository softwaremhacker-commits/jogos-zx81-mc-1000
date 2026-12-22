# Personal Money Management — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 372 da frente ZX 81 - MC 1000. No
livro-caixa da casa, cada mês traz receitas e
despesas: confira o saldo, some ou subtraia o
lançamento e escolha o cartão com o novo saldo
certo antes que o relógio acabe — e sem deixar
o cobrador roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mule
and the Rat”** (fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse
título — só a fábula. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **A Personal Money Management Program** (na
  tela de título do programa, “Money Manager”),
  de **Alan Pattison**, type-in ZX81/TS1000;
- revista ***SYNC***, volume 3, número 1,
  edição de **janeiro/fevereiro de 1983**,
  páginas **20-25**;
- o corpo da edição confere: programa de
  finanças domésticas para o ZX81, com receitas,
  despesas, balanço de ativos e passivos, fluxo
  de caixa, comparação com o orçamento e
  gráficos mês a mês.

Candidatos rejeitados na conferência do corpo
das edições: Cover the Box (Sinclair Programs,
jul/ago 1982, p. 42) é o Shut the Box já
convertido; Fire Brigade (idem, p. 28) é o Fire
Escape já convertido; Alphabet Sort (set/out
1982, p. 46) é o Alphabetical Sorting já
convertido; Generate e Paintpad são Spectrum;
Ol' Faithful é ZX80.

Anti-duplicado: slug `personal-money-management`,
título, variantes (`money manager`,
`money-manager`, `moneymanager`, com/sem hífen)
e fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. A pasta reservada
`cogitado-mule-rat/` foi renomeada para
`personal-money-management/` só após confirmar
que o destino não existia e que nenhum outro
conversor da sequência 372 reivindicava o mesmo
substituto.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  lançamentos), **H** abre a ajuda e **ENTER**
  começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o
  controle, sem misturar.
- O saldo inicial é **1200**. Cada rodada mostra
  um lançamento — receita (SALARIO, FREELANCE,
  VENDA, JUROS) com sinal `+` ou despesa
  (ALUGUEL, MERCADO, LUZ, AGUA, CARTAO, REMEDIO,
  ESCOLA, TRANSPORTE) com sinal `-` —, o valor
  em fichas sobre o balcão, a linha
  `SALDO ...` com o tempo ao lado e 4 cartões
  com o novo saldo possível. **O/P** e **A/Z**
  movem o cursor entre os cartões e **M** (ou
  fogo) posta o lançamento. No joystick 1, as
  direções e o fogo fazem o mesmo. O cartão do
  cursor fica vermelho e sublinhado.
- São **2 tentativas** por lançamento: cartão
  errado vira `X` e rouba 5 s; o segundo erro
  estorna o lançamento, custa uma vida e o
  saldo não muda. Acerto posta o valor no saldo
  (que segue para a rodada seguinte) e vale 50
  pontos, mais 25 por nível, mais os segundos
  restantes. Tempo esgotado também custa uma
  vida, sem postar. O **cobrador** cruza o topo
  da cena de tempos em tempos e rouba mais 5 s;
  uma moeda oscila acima das fichas. Saldo baixo
  pede receita e saldo alto pede despesa, para
  o caixa nunca estourar.
- **Níveis:** fácil, valores múltiplos de 50 e
  40 s; normal, múltiplos de 10 e 35 s; difícil,
  valores quebrados, cartões próximos (diferenças
  de 10 e de 1) e 25 s.
- **Cota:** 6 lançamentos postados (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, lançamentos/cota e
  vidas; as linhas de informação mostram o
  lançamento, o saldo e o tempo.

## Adaptações declaradas

- Do original vêm o título, o autor, a fonte e o
  tema (receitas, despesas, saldo e orçamento do
  mês). O livro-caixa em jogo de cartões com
  saldo que evolui rodada a rodada, os itens em
  português, as 2 tentativas, o erro e o
  cobrador roubando 5 s, os níveis por tipo de
  valor e tempo, vidas, pontos e cota de 6/10
  lançamentos são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick
  1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/personal-money-management.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `personal-money-management.wav` / `personal-money-management.cas` | `personal-money-management-basic.wav` / `personal-money-management-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `personal-money-management-mono.wav` / `personal-money-management-mono.cas` | `personal-money-management-mono-basic.wav` / `personal-money-management-mono-basic.cas` |
| SG6 em blocos | `personal-money-management-sg6.wav` / `personal-money-management-sg6.cas` | `personal-money-management-sg6-basic.wav` / `personal-money-management-sg6-basic.cas` |

Na CG6, fundo azul de banco, fichas do valor
vermelhas e verdes com dígitos amarelos, cofre,
banco e balcão verdes e destaques em vermelho.
Na RG6, desenhos pretos sobre fundo branco, com
os dígitos das fichas em branco sobre o bloco
preto. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas
  da cena 20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `personal-money-management` | `$3965` |
| `personal-money-management-basic` | `$3B43` |
| `personal-money-management-mono` | `$3914` |
| `personal-money-management-mono-basic` | `$3AF2` |
| `personal-money-management-sg6` | `$38A9` |
| `personal-money-management-sg6-basic` | `$3A87` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê o cartão certo, posta 6
  lançamentos pelo teclado conferindo o saldo
  postado e acerta pelo joystick 1, além de
  cartão errado roubando 5 s, cobrador roubando
  5 s, tempo esgotado, pausa, cota 10, nível
  difícil e derrota:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre
    branco);
  - SG6: **106/106**.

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
