# Copy the Edit-Line — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 495 da frente ZX 81 - MC 1000.
A seção que copia a linha de edição para a parte de baixo da tela do ZX81 vira quiz: diante de uma pergunta sobre a cópia da edit-line, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Pinmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Copy the Edit-Line**, seção da **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): a parte de baixo da tela é formada copiando a linha de edição do workspace; **LOWER** começa em **0472** (com **EDIT-INP** em **046F**, para EDIT em resposta ao INPUT), os números de ponto flutuante marcados com **7E** são removidos (**6 bytes** via **RECLAIM-2**), o fim da linha é o byte **76**, a cópia é feita com **COPY-LINE (0766)** e a parte de baixo da tela (**DF-SZ**) é expandida se necessário, até **18**;
- o sumário e o corpo da edição conferem: a Parte A lista "COPY THE EDIT-LINE" depois de "PRODUCE THE BASIC LISTING" e antes de "WAITING FOR A KEY", e o corpo traz EDIT-INP/LOWER, a remoção dos números FP, o fim 76, o COPY-LINE e a expansão do DF-SZ. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `copy-the-edit-line`, título e fonte livro+ano+parte foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas criadas em paralelo na sequência 495 — livres (distinto das demais seções do Logan já convertidas, como Waiting for a Key, Mode Sorting e Clear-One, e das seções reivindicadas em paralelo nesta sequência: Input, Slow e Report-8 — um primeiro substituto, a rotina INPUT, foi abandonado ao surgir pasta com o mesmo slug de outro conversor). A pasta reservada `cogitado-pinmen-apprentice-rat/` foi renomeada para `copy-the-edit-line/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (LOWER começa em 0472), **TIRA?** (tira FP marcado 7E), **BYTES?** (RECLAIM-2 tira 6 bytes), **FIM?** (fim da linha 76), **COPIA?** (copia com a COPY-LINE), **CRESCE?** (DF-SZ cresce até 18) e **PARTE?** (a seção fica na Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (046F/0487/04C1, 76/7F/0B, 5/1/2 bytes, 7E/7F/00, CURSOR/LOWER/UPPER, 16/20/24, PARTE B/PARTE C/TABELA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de BYTES e CRESCE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da cópia da edit-line, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (LOWER 0472, EDIT-INP 046F, marca FP 7E, 6 bytes, fim 76, COPY-LINE 0766, DF-SZ até 18, Parte A). COPY-LINE vira COPY-LN nos cartões e na ajuda, por largura.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/copy-the-edit-line.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `copy-the-edit-line.wav` / `.cas` | `copy-the-edit-line-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `copy-the-edit-line-mono.wav` / `.cas` | `copy-the-edit-line-mono-basic.wav` / `.cas` |
| SG6 em blocos | `copy-the-edit-line-sg6.wav` / `.cas` | `copy-the-edit-line-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `copy-the-edit-line` | `$34D2` |
| `copy-the-edit-line-basic` | `$36B0` |
| `copy-the-edit-line-mono` | `$34F5` |
| `copy-the-edit-line-mono-basic` | `$36D3` |
| `copy-the-edit-line-sg6` | `$3676` |
| `copy-the-edit-line-sg6-basic` | `$3854` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da seção, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
