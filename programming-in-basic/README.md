# Programming in BASIC — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 403 da frente ZX 81 - MC 1000. Programe
a vassoura: o jogador lê a listagem curta e
escolhe a linha certa — os dialetos do BASIC, os
quatro passos de encher o tanque, o `GOTO` que faz
o laço, os 16 pedaços sem o `IF`, a palavra mágica
`IF`, o programa final de sete linhas e o laço
eterno — entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Fishermans Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Programming in BASIC**, capítulo 3 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **7–8**;
- o corpo da edição confere a mecânica: o BASIC
  tem muitos dialetos, nasceu em Dartmouth (EUA) e
  o do ZX81 vive em ROM de 8K; o aprendiz programa
  a vassoura para encher o tanque em quatro passos
  numerados (pegar o balde, encher, levar,
  despejar); a linha 5 `GOTO 1` cria o laço e a
  vassoura não para, até ser cortada em 16
  pedaços; todo laço precisa do teste de saída com
  a palavra mágica `IF` (salto condicional) dentro
  dele; o programa final tem sete linhas e reporta
  o tanque cheio.

Anti-duplicado: slug `programming-in-basic`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. As irmãs da 403
reivindicaram em paralelo `what-do-computers-do`,
`glossary-of-terms` e `the-16k-ram-pack`, sem
colisão com este. A pasta reservada
`cogitado-fishermans-apprentice-rat/` foi renomeada
para `programming-in-basic/` só após confirmar o
destino livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 linhas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  capítulo, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **dialetos** (ROM
  de 8K), **quatro passos** (encher o tanque),
  **GOTO laço** (linha do `GOTO 1`), **sem o IF**
  (pedaços da vassoura), **IF mágico** (letras da
  palavra), **final sete** (linhas do programa
  final) e **loop eterno** (para sozinho?).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas sem o IF e final sete. **Cota:** 6
  linhas (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, linhas/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina o que é programar em
  BASIC com a vassoura do aprendiz; virou partida
  solo curta: escolher a linha entre 4 cartões, 7
  temas girando, níveis, tempo, vidas, cota, pontos
  e bônus são acréscimos do padrão da frente. Do
  original vêm Dartmouth e os dialetos, a ROM de
  8K, os quatro passos, a linha 5 `GOTO 1`, os 16
  pedaços, o `IF` dentro do laço e as sete linhas
  finais. As linhas de exemplo são novas e curtas
  para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/programming-in-basic.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `programming-in-basic.wav` / `programming-in-basic.cas` | `programming-in-basic-basic.wav` / `programming-in-basic-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `programming-in-basic-mono.wav` / `programming-in-basic-mono.cas` | `programming-in-basic-mono-basic.wav` / `programming-in-basic-mono-basic.cas` |
| SG6 em blocos | `programming-in-basic-sg6.wav` / `programming-in-basic-sg6.cas` | `programming-in-basic-sg6-basic.wav` / `programming-in-basic-sg6-basic.cas` |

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
| `programming-in-basic` | `$32A2` |
| `programming-in-basic-basic` | `$3480` |
| `programming-in-basic-mono` | `$32C5` |
| `programming-in-basic-mono-basic` | `$34A3` |
| `programming-in-basic-sg6` | `$3446` |
| `programming-in-basic-sg6-basic` | `$3624` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere que o cartão
  certo é a resposta do tema, move o cursor 2×2 nos
  quatro sentidos, confirma a resposta certa até
  fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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
