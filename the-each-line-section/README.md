# The 'Each-Line' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 575 da frente ZX 81 - MC 1000.
O laço de cada linha da varredura do teclado, na Parte A da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço, a subrotina em que fica, o que vem antes, o que faz no rótulo, o que vem depois e por onde se volta a ele, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Glendalemen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Each-Line' Section**, na **Parte A (0000H–0F54H)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **EACH-LINE** em **02C5** é o laço de cada linha da subrotina de varredura do teclado **KEYBOARD** (02BB), que lê as oito linhas da matriz; antes do rótulo vem **OR 01**, no rótulo faz **OR E0** e depois **LD D,A**, voltando-se ao rótulo por **JR C** enquanto houver linha a varrer;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-each-line-section`, título e fonte livro+ano+parte+seção (EACH-LINE, início 02C5) foram conferidos nos 3 catálogos (principal e faixas B e C), em `repo/` e em todas as pastas `sequencia-*/` das três faixas, incluindo variantes com e sem hífen (`theeach-linesection`, `each-line-section`, `the-eachline-section`, `each-line`, `eachline`) e as pastas paralelas das sequências 575/576 — livres (as seções vizinhas KEYBOARD SCANNING, DISPLAY-1 e DISPLAY ROUTINES já convertidas são outros jogos, com outros endereços). A pasta reservada `cogitado-glendalemen-apprentice-rat/` foi renomeada para `the-each-line-section/` logo ao decidir o substituto, após confirmar que o destino não existia, e as pastas de 575/576 foram reconferidas antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 02C5), **DENTRO?** (fica dentro da varredura do teclado), **ANTES?** (antes vem OR 01), **ACAO?** (no rótulo faz OR E0), **DEPOIS?** (depois vem LD D,A), **VEM DE?** (volta por JR C) e **PARTE?** (a seção é da Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (02BB/02C2/02E7, DISPLAY/SAVE/LOAD, OR E0/RLC B/RET, OR 01/RLC B/JR C, CPL/RET/OR B, JR NC/CALL/JP, B/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de ACAO e VEM DE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Each-Line' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 02C5, dentro de KEYBOARD 02BB, OR 01 antes, OR E0 no rótulo, LD D,A depois, volta por JR C, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-each-line-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-each-line-section.wav` / `.cas` | `the-each-line-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-each-line-section-mono.wav` / `.cas` | `the-each-line-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-each-line-section-sg6.wav` / `.cas` | `the-each-line-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-each-line-section` | `$3491` |
| `the-each-line-section-basic` | `$366F` |
| `the-each-line-section-mono` | `$34B4` |
| `the-each-line-section-mono-basic` | `$3692` |
| `the-each-line-section-sg6` | `$3635` |
| `the-each-line-section-sg6-basic` | `$3813` |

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
