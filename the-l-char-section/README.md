# The 'L-Char' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 528 da frente ZX 81 - MC 1000.
O trecho que transfere as letras de um nome longo de variável nova, dentro da rotina LET na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o avanço no nome, o espaço ignorado, o salto se é espaço, a transferência da letra, a repetição do laço e a marca da última letra, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Blueberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'L-Char' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro da rotina **LET**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **L-CHAR** (134B) é o laço que transfere as letras de um nome longo de variável nova, exceto a primeira: **INC HL** avança no nome, **LD A,(HL)** pega a letra, **AND A** testa se é espaço e **JR Z,134B** volta ignorando espaços; **INC DE** avança no espaço de trabalho e **LD (DE),A** transfere a letra; **DJNZ 134B** repete até o nome inteiro; ao fim, **OR 80** prepara a marca da última letra e **LD (DE),A** a grava, seguindo para L-SINGLE (1359);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-l-char-section`, título e fonte livro+ano+parte+seção (L-CHAR, início 134B, dentro de LET) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thel-charsection`, `l-char`, `lchar`, endereço `134B`) e as pastas paralelas da sequência 528 — livres (Eyeball Characters é outro jogo; The 'L-Each-Ch' Section, The 'L-Length' Section e The 'Let' Command Routine são outras seções/rotina; a paralela the-l-new-section é outra seção). A pasta reservada `cogitado-blueberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 134B), **AVANCA?** (avança no nome com INC HL), **ESPACO?** (espaço no nome é ignorado), **SE ESPACO?** (salta com JR Z), **TRANSFERE?** (transfere com (DE)=A), **REPETE?** (repete com DJNZ) e **ULTIMA?** (marca a última com OR 80).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (132D/1359/1361, INC DE/DEC HL/INC BC, PARA/COPIA/MARCA, JR NZ/JR C/JR NC, (HL)=A/(DE)=B/A=(DE), JR Z/LDIR/RET, OR 40/AND 7F/XOR A); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'L-Char' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 134B, avança INC HL, espaço ignorado, se espaço JR Z, transfere (DE)=A, repete DJNZ, última OR 80). No cartão, LD (DE),A aparece abreviado (DE)=A, para caber.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-l-char-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-l-char-section.wav` / `.cas` | `the-l-char-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-l-char-section-mono.wav` / `.cas` | `the-l-char-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-l-char-section-sg6.wav` / `.cas` | `the-l-char-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-l-char-section` | `$3503` |
| `the-l-char-section-basic` | `$36E1` |
| `the-l-char-section-mono` | `$3526` |
| `the-l-char-section-mono-basic` | `$3704` |
| `the-l-char-section-sg6` | `$36A7` |
| `the-l-char-section-sg6-basic` | `$3885` |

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
