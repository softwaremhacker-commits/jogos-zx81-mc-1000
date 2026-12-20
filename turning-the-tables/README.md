# Turning the Tables — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 289 da frente ZX 81 - MC 1000. Desta vez quem
adivinha é o computador: escolha um número, e o místico
palpita tentando acertar — responda menor, maior ou
acertou, e fuja dele até cumprir a cota.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hare and the
Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **Turning the Tables**, listagem **ZX81** de **Trevor
  Sharples**;
- livro ***Making the Most of Your ZX81***, de Tim Hartnell
  (Reston, **1981**), página **75**;
- o corpo da edição confere a mecânica: em vez de o
  computador pensar um número para o jogador adivinhar,
  vira-se a mesa e o místico do programa tenta adivinhar o
  número de **1 a 100** pensado pelo jogador, que responde
  se ele acertou ou se o número é **maior ou menor**.

Anti-duplicado: slug `turning-the-tables`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-hare-and-the-lion/` foi renomeada para
`turning-the-tables/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **Escolha o número:** **O/P** muda de 1 em 1, **A/Z** muda
  de 10 em 10 e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **O místico palpita** um número sorteado dentro do
  intervalo que ele já conhece. Responda **O** se o seu
  número é **menor**, **P** se é **maior** e **M** se ele
  **acertou**. A barra verde mostra o intervalo restante e
  o marcador vermelho, o palpite atual.
- Resposta certa vale 10 pontos e estreita o intervalo.
  Resposta errada custa 5 pontos e 3 segundos do tempo de
  resposta. Se o tempo acabar, ou se você confirmar que ele
  acertou, perde uma vida.
- **Virar a mesa:** **A** (ou cima no joystick), uma vez por
  rodada, faz o místico esquecer o intervalo e voltar a
  palpitar na faixa inteira, por 30 pontos.
- **Níveis:** fácil, número de 1 a 50, 4 palpites e 15
  segundos por resposta; normal, 1 a 100, 5 palpites e 10
  segundos; difícil, 1 a 100, 6 palpites e 7 segundos.
- Sobreviver a todos os palpites do nível conta uma
  **fuga** (+100 pontos e 2 por segundo restante). **Cota:**
  6 fugas (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram o palpite e o tempo (`PALPITE 30 T14`)
  e o intervalo conhecido (`ENTRE 16 E 50`).

## Adaptações declaradas

- No original o número é só pensado; aqui ele é **escolhido
  na tela**, para o programa conferir as respostas e cobrar
  a resposta errada.
- O palpite sorteado dentro do intervalo conhecido segue o
  espírito do original; faixa por nível, limite de palpites,
  tempo de resposta, virar a mesa uma vez por rodada, cota
  de fugas, vidas, pontos e bônus são acréscimos do padrão
  da frente para partida solo curta. Do original vêm o
  místico, a inversão de papéis, a faixa de 1 a 100 no nível
  normal e as respostas menor/maior/acertou.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/turning-the-tables.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `turning-the-tables.wav` / `turning-the-tables.cas` | `turning-the-tables-basic.wav` / `turning-the-tables-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `turning-the-tables-mono.wav` / `turning-the-tables-mono.cas` | `turning-the-tables-mono-basic.wav` / `turning-the-tables-mono-basic.cas` |
| SG6 em blocos | `turning-the-tables-sg6.wav` / `turning-the-tables-sg6.cas` | `turning-the-tables-sg6-basic.wav` / `turning-the-tables-sg6-basic.cas` |

Na CG6, noite azul, estrelas, bola de cristal e textos
amarelos, turbante e palpite vermelhos, mesa e intervalo
verdes. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `turning-the-tables` | `$315E` |
| `turning-the-tables-basic` | `$333C` |
| `turning-the-tables-mono` | `$3101` |
| `turning-the-tables-mono-basic` | `$32DF` |
| `turning-the-tables-sg6` | `$313F` |
| `turning-the-tables-sg6-basic` | `$331D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  escolhe o número do meio da faixa, responde honestamente
  menor/maior/acertou e vira a mesa quando o intervalo
  aperta — fecha a cota de 6 fugas pelo teclado e uma fuga
  pelo joystick 1, além de ajuste do número de 1 e de 10,
  resposta errada, virar a mesa, pausa, cota 10 e derrota
  por tempo esgotado:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
