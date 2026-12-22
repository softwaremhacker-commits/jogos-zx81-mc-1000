# Anyone Can Make a Mistake! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 400 da frente ZX 81 - MC 1000. Qualquer um
pode errar: o jogador lê a listagem curta e corrige o
erro — para onde vai o ponteiro da linha atual, quantas
letras sobram depois do `RUBOUT`, que linha o `EDIT`
traz, quantas linhas ficam ao renumerar — entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cobblers
Apprentice and the Rat”** (conto/fábula clássica). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente, ele
foi substituído por um programa ZX81 confirmado ainda
não convertido:

- **Anyone Can Make a Mistake!**, capítulo 10 de
  **Robin Norman**, no livro **ZX81 BASIC Book**
  (Newnes, **1982**), páginas **29–31**;
- o corpo da edição confere a mecânica: corrigir com
  `RUBOUT` na linha em digitação, apagar ou trocar uma
  linha digitando o número dela, e o `EDIT` (SHIFT 1)
  para trazer a linha do ponteiro de linha atual para o
  rodapé e corrigi-la com as setas do cursor, sem
  redigitar tudo. O capítulo ensina a mover o ponteiro
  linha a linha, com `LIST` (vai ao início) e `LIST n`
  (começa na linha n), a renumerar uma linha pelo
  `EDIT` — a linha velha continua lá até ser apagada
  pelo número — e o remédio `CLS` quando o `EDIT` falha
  com a memória quase cheia.

Anti-duplicado: slug `anyone-can-make-a-mistake`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. As irmãs da 400
reivindicaram em paralelo
`a-little-punctuation-works-wonders` (e os cogitados
dos aprendizes de padeiro, açougueiro e alfaiate),
sem colisão com este. A pasta reservada
`cogitado-cobblers-apprentice-rat/` foi renomeada
para `anyone-can-make-a-mistake/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 correções),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com a pergunta no topo e a listagem de 4
  linhas (10–40): **ponteiro desce** e **ponteiro
  sobe** (linha atual andando de 10 em 10), **RUBOUT
  apaga** (letras que sobram), **EDIT traz linha**
  (número da linha editada), **quantas linhas** ficam
  ao renumerar sem apagar a velha, **LIST começa em**
  (primeira linha mostrada pelo `LIST n`) e **cursor
  na linha** (posição final andando para a direita).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas
  renumerar e `LIST n`. **Cota:** 6 correções (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, correções/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a corrigir erros no ZX81
  BASIC; virou partida solo curta: corrigir entre 4
  cartões, 7 temas girando, limites sorteados, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o ponteiro de
  linha atual, o `EDIT`, o `RUBOUT`, o `LIST n`, a
  renumeração que mantém a linha velha e o cursor que
  anda pela linha. As linhas de exemplo são novas e
  curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/anyone-can-make-a-mistake.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `anyone-can-make-a-mistake.wav` / `anyone-can-make-a-mistake.cas` | `anyone-can-make-a-mistake-basic.wav` / `anyone-can-make-a-mistake-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `anyone-can-make-a-mistake-mono.wav` / `anyone-can-make-a-mistake-mono.cas` | `anyone-can-make-a-mistake-mono-basic.wav` / `anyone-can-make-a-mistake-mono-basic.cas` |
| SG6 em blocos | `anyone-can-make-a-mistake-sg6.wav` / `anyone-can-make-a-mistake-sg6.cas` | `anyone-can-make-a-mistake-sg6-basic.wav` / `anyone-can-make-a-mistake-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, listagem, cartões, placar) são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `anyone-can-make-a-mistake` | `$357B` |
| `anyone-can-make-a-mistake-basic` | `$3759` |
| `anyone-can-make-a-mistake-mono` | `$359E` |
| `anyone-can-make-a-mistake-mono-basic` | `$377C` |
| `anyone-can-make-a-mistake-sg6` | `$371F` |
| `anyone-can-make-a-mistake-sg6-basic` | `$38FD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere que o cartão certo
  é a resposta, move o cursor 2×2 nos quatro sentidos,
  confirma a resposta certa até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
