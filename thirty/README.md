# Thirty — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 340 da frente ZX 81 - MC 1000. Seis pilhas de
contadores de 1 a 6, quatro de cada: você e o computador
tiram um contador por vez e somam ao total comum. Quem
fizer exatamente 31 vence a rodada; quem passar, estoura.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and
the Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Thirty**, type-in **ZX81 16K** de **J. H. Entwistle**;
- revista ***Sinclair User***, edição de **setembro de
  1983** (número 18), página **73**;
- o corpo da edição confere a mecânica: um conjunto de
  contadores, quatro de cada número de um a seis; você e
  o computador tiram um contador por vez, somando ao
  total; vence quem levar o total a 31; no original
  escolhe-se quem começa (M você, Y computador).

Anti-duplicado: slug `thirty`, variantes `thirty-one` e
`thirty one`, título, autor e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/` — livres. Candidato descartado:
**Mortgage**, da mesma edição (p. 72), que o corpo da
revista prova ser de Spectrum 48K, apesar de constar em
índice de type-ins ZX80/81. A pasta reservada
`cogitado-horse-cat/` foi renomeada para `thirty/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 vitórias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** ou **A/Z** escolhe a pilha (1 a 6) e **M** (ou
  fogo) tira um contador dela, somando o valor ao total.
  No joystick 1, as direções e o fogo fazem o mesmo.
  Pilha vazia não gasta a vez. Os pontinhos na base de
  cada pilha mostram quantos contadores restam.
- Depois da sua jogada, o computador joga. **Quem começa
  alterna por rodada:** na ímpar você, na par o
  computador.
- Fazer **exatamente 31** vence a rodada (100 pontos mais
  o tempo restante e 2 por contador que sobrou). Passar
  de 31 estoura e perde a rodada; se o computador
  estourar, a vitória é sua. O computador fazer 31, você
  estourar ou o **tempo da jogada** acabar custa uma vida.
- **Nível:** fácil — 40 s por jogada e o computador
  sorteia qualquer contador restante (pode estourar);
  normal — 30 s e ele sorteia entre os que não estouram;
  difícil — 20 s e ele faz 31 se der, senão deixa o total
  em 3, 10, 17 ou 24, fora do alcance de um contador só.
- **Cota:** 3 vitórias (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, vitórias/cota e vidas; os
  painéis mostram total e quanto falta para 31.

## Adaptações declaradas

- Passar de 31 **estoura e perde a rodada** (o corpo da
  edição só declara o alvo 31); quem começa **alterna por
  rodada** em vez da escolha M/Y do original.
- Tempo por jogada, níveis com computadores de força
  crescente, cota de vitórias, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm os contadores quatro de cada de 1 a 6,
  a retirada alternada somando ao total e o alvo 31.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/thirty.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `thirty.wav` / `thirty.cas` | `thirty-basic.wav` / `thirty-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `thirty-mono.wav` / `thirty-mono.cas` | `thirty-mono-basic.wav` / `thirty-mono-basic.cas` |
| SG6 em blocos | `thirty-sg6.wav` / `thirty-sg6.cas` | `thirty-sg6-basic.wav` / `thirty-sg6-basic.cas` |

Na CG6, fundo azul, mesa verde, painéis e pilhas
amarelos com cursor vermelho. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só painéis, pilhas e linhas
  alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `thirty` | `$3285` |
| `thirty-basic` | `$3463` |
| `thirty-mono` | `$32A1` |
| `thirty-mono-basic` | `$347F` |
| `thirty-sg6` | `$3362` |
| `thirty-sg6-basic` | `$3540` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  faz 31 ou deixa o total em 3/10/17/24 — fecha a cota
  de 3 vitórias pelo teclado, vence rodada pelo joystick
  1 e no difícil, testa pilha vazia sem gastar a vez,
  pausa, cota 5 e derrota estourando de propósito:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
