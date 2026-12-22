# Flowcharts — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 399 da frente ZX 81 - MC 1000. Siga as setas do
fluxograma: o oval de início dá o A, a caixa de processo faz
o B, o losango de decisão pergunta e desvia pelo SIM ou pelo
NÃO — e o jogador aponta o valor de C no oval de fim, entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boatwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Flowcharts**, capítulo 13 de **Robin Norman**, no livro
  **ZX81 BASIC Book** (Newnes, **1982**), páginas **40–41**;
- o corpo da edição confere a mecânica: o fluxograma divide
  a operação em etapas separadas, cada etapa numa caixa, e
  as caixas são ligadas por setas que mostram a ordem; o
  oval marca início ou fim, a caixa de processo é uma etapa
  sem decisão e o losango de decisão faz uma pergunta e
  desvia para cada lado conforme a resposta; o exemplo é a
  vassoura do aprendiz enchendo o tanque a partir do poço,
  com o losango ocupando o lugar do `IF...THEN`.

Anti-duplicado: slug `flowcharts`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo as variantes
`flowchart`, `flow-chart` e `flow chart` — livres. A irmã da
399 que reivindicou `loops-within-loops` em paralelo não
colide com este. A pasta reservada `cogitado-boatwright-rat/`
foi renomeada para `flowcharts/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fluxos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por um dos **7 fluxos**, em ciclo, com os
  desvios no topo (`SIM+5 NAO-3`) e as quatro etapas:
  `INICIO A=2`, `CAIXA B=A+A`, `LOSANGO MENOR15?` e
  `FIM C=?`. O jogador calcula o B na caixa, responde ao
  losango e aplica o desvio do SIM ou do NÃO para achar o C.
  Os fluxos são: B=A+3 com B>10 (SIM+2/NAO-4), B=A+A com
  B menor que 15 (SIM+5/NAO-3), B=A+6 com B>=12
  (SIM-7/NAO+1), B=A+A+A com B>20 (SIM-9/NAO+4), B=A+9 com
  B até 15 (SIM-5/NAO+2), B=A+A+1 com B>=15 (SIM-6/NAO+3) e
  B=A+4 com B menor que 10 (SIM+6/NAO-2).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** A–D em 2×2, com valores de C
  embaralhados; **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra o C certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras quando o desvio é o
  do SIM. **Cota:** 6 fluxos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fluxos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é um guia de fluxogramas para o ZX81
  BASIC; virou partida solo curta: fluxo de 4 etapas com
  A sorteado, 7 combinações de caixa/losango/desvios,
  cartões com valores de C, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente. Do
  original vêm o oval de início/fim, a caixa de processo, o
  losango que desvia pelo SIM ou pelo NÃO e a ordem das
  setas. Os fluxos de exemplo são novos e curtos para caber
  na tela; a multiplicação é escrita como soma repetida
  (`B=A+A`) porque a fonte da frente não tem o sinal de
  vezes, e “menor que”/“até” substituem os sinais que a
  fonte também não tem.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/flowcharts.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `flowcharts.wav` / `flowcharts.cas` | `flowcharts-basic.wav` / `flowcharts-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `flowcharts-mono.wav` / `flowcharts-mono.cas` | `flowcharts-mono-basic.wav` / `flowcharts-mono-basic.cas` |
| SG6 em blocos | `flowcharts-sg6.wav` / `flowcharts-sg6.cas` | `flowcharts-sg6-basic.wav` / `flowcharts-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (desvios,
  etapas, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `flowcharts` | `$31CD` |
| `flowcharts-basic` | `$33AB` |
| `flowcharts-mono` | `$31F0` |
| `flowcharts-mono-basic` | `$33CE` |
| `flowcharts-sg6` | `$32F9` |
| `flowcharts-sg6-basic` | `$34D7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  fluxo e A, recalcula B, o SIM/NÃO do losango e o C,
  confere que o cartão certo é esse C, move o cursor 2×2
  nos quatro sentidos, confirma o C certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
