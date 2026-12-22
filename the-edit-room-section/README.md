# The 'Edit-Room' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 586 da frente ZX 81 - MC 1000.
O rótulo EDIT-ROOM, dentro de COPY THE EDIT-LINE na Parte A da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o início de EDIT-ROOM, o que ele chama, o valor posto em ERR-NR, com o que copia a linha, o limite de DF-SZ, para onde vai quando a tela enche e para onde salta ao repetir, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Odellmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Edit-Room' Section**, rótulo **EDIT-ROOM** em **048A**, na **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, dentro de **COPY THE EDIT-LINE**, **EDIT-LINE** (0487) chama **CURSOR** (0537); **EDIT-ROOM** (048A) chama **LINE-ENDS** (0A1F), põe **ERR-NR** em **+FF**, copia com **COPY-LINE** (0766); se **DF-SZ** chega a **+18** ou ERR-NR volta com o bit 7, vai a **DISPLAY-6** (04C1); senão aumenta DF-SZ, procura **FREE-LINE** (04B1), pode chamar **RECLAIM-1** (0A5D) e salta de volta a EDIT-ROOM;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-edit-room-section`, título e fonte livro+ano+parte+seção (EDIT-ROOM início 048A, Parte A) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theeditroomsection`, `edit-room`, `editroom`) e as pastas paralelas das sequências 585 e 586 — livres. A pasta reservada `cogitado-odellmen-apprentice-rat/` foi renomeada para o slug final imediatamente após confirmar que o destino não existia, como reserva contra colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (EDIT-ROOM começa em 048A), **CHAMA?** (EDIT-ROOM chama LINE-ENDS, 0A1F), **ERR-NR?** (ERR-NR recebe +FF), **COPIA?** (copia com COPY-LINE, 0766), **DF-SZ?** (limite de DF-SZ é +18), **CHEIO?** (tela cheia vai a DISPLAY-6) e **REPETE?** (ao repetir, salta de volta a EDIT-ROOM).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0487/0472/04C1, 0766/0537/0918, +00/+76/+7F, 0A1F/0537/0A60, +02/+19/+FF, LOWER/UPPER/EDIT-RM, LOWER/UPPER/DISP-6); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Edit-Room' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (EDIT-ROOM 048A chama LINE-ENDS 0A1F, ERR-NR em +FF, copia com COPY-LINE 0766, DF-SZ até +18, cheia vai a DISPLAY-6 04C1, repete saltando a EDIT-ROOM, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-edit-room-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-edit-room-section.wav` / `.cas` | `the-edit-room-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-edit-room-section-mono.wav` / `.cas` | `the-edit-room-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-edit-room-section-sg6.wav` / `.cas` | `the-edit-room-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-edit-room-section` | `$3498` |
| `the-edit-room-section-basic` | `$3676` |
| `the-edit-room-section-mono` | `$34BB` |
| `the-edit-room-section-mono-basic` | `$3699` |
| `the-edit-room-section-sg6` | `$363C` |
| `the-edit-room-section-sg6-basic` | `$381A` |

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
