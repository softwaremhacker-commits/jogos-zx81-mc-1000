# Tidy Up Your Programs! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 401 da frente ZX 81 - MC 1000. Arrume o
programa: o jogador lê a listagem curta e escolhe,
entre quatro cartões, o número que deixa o programa
arrumado — a linha que entra na folga, as linhas de
saída com o `PRINT` vazio, quantas linhas executam
fora os `REM` — antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Masons
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Tidy Up Your Programs!**, capítulo 6 de
  **Robin Norman**, no livro **ZX81 BASIC Book**
  (Newnes, **1982**), páginas **15–17**;
- o corpo da edição confere a mecânica: `PRINT`
  sozinho imprime uma linha em branco, `REM` é
  comentário ignorado pelo ZX81, a lista sai em
  ordem numérica mesmo digitando as linhas fora de
  ordem (10, 20, 15, 5), a folga entre os números
  deixa inserir linhas depois, digitar só o número
  apaga a linha, redigitar o número com o texto novo
  troca a linha, e o `RUBOUT` apaga caractere a
  caractere na linha em digitação.

Anti-duplicado: slug `tidy-up-your-programs`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres (as irmãs da 400
reivindicaram `a-little-punctuation-works-wonders`,
`arrays-of-strings`, `what-a-friendly-machine` e
`anyone-can-make-a-mistake`; as irmãs da 401, com os
cogitados dos aprendizes de carpinteiro, ferreiro e
pintor, reivindicam em paralelo, sem colisão
conhecida com este). A pasta reservada
`cogitado-masons-apprentice-rat/` foi renomeada
para `tidy-up-your-programs/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  arrumações), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com a pergunta no topo e a listagem de 4
  linhas (10–40): **insere na folga** (número do meio
  entre duas linhas), **PRINT vazio** (linhas de saída
  contando a em branco), **REM ignorado** (linhas que
  executam), **troca a linha** (total não muda ao
  redigitar), **ordem da lista** (primeira linha
  depois de ordenar), **folga entre** (números livres
  entre duas linhas) e **RUBOUT apaga** (letras que
  sobram).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas
  troca a linha e folga entre. **Cota:** 6 arrumações
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, arrumações/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a arrumar o primeiro
  programa no ZX81 BASIC; virou partida solo curta:
  escolher entre 4 cartões, 7 temas girando, limites
  sorteados, níveis, tempo, vidas, cota, pontos e
  bônus são acréscimos do padrão da frente. Do
  original vêm o `PRINT` vazio, o `REM` ignorado, a
  ordem automática da lista, a folga entre números, a
  troca de linha pelo número e o `RUBOUT`. As linhas
  de exemplo são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/tidy-up-your-programs.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tidy-up-your-programs.wav` / `tidy-up-your-programs.cas` | `tidy-up-your-programs-basic.wav` / `tidy-up-your-programs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tidy-up-your-programs-mono.wav` / `tidy-up-your-programs-mono.cas` | `tidy-up-your-programs-mono-basic.wav` / `tidy-up-your-programs-mono-basic.cas` |
| SG6 em blocos | `tidy-up-your-programs-sg6.wav` / `tidy-up-your-programs-sg6.cas` | `tidy-up-your-programs-sg6-basic.wav` / `tidy-up-your-programs-sg6-basic.cas` |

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
| `tidy-up-your-programs` | `$35BA` |
| `tidy-up-your-programs-basic` | `$3798` |
| `tidy-up-your-programs-mono` | `$35DD` |
| `tidy-up-your-programs-mono-basic` | `$37BB` |
| `tidy-up-your-programs-sg6` | `$375E` |
| `tidy-up-your-programs-sg6-basic` | `$393C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere pela fórmula do
  tema que o cartão certo é a resposta, move o cursor
  2×2 nos quatro sentidos, confirma a resposta certa
  até fechar a cota de 6 pelo teclado e um acerto
  pelo joystick 1, além de Q inerte, pausa, cota 10 e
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
