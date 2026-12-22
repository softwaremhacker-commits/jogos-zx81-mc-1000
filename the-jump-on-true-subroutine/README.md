# The 'Jump on True' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 504 da frente ZX 81 - MC 1000.
A sub-rotina que salta se o último valor da calculadora for verdadeiro, na seção CALCULATOR da Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço e o teste da seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Washermen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Jump on True' Subroutine** (offset **00**, `jump-true`), na seção **CALCULATOR** da **Parte B (0F55H–1DFFH)**, **p. 64**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **jump-true** em **1C2F** executa um salto condicional se o "último valor" da pilha da calculadora, o número apontado por **DE**, for verdadeiro; busca o **expoente** com `LD A,(DE)`, testa com `AND A` e salta **NZ** para **JUMP** em **1C23** (mais precisamente, no não-falso); se for falso, `EXX`/`INC HL` pula o **tamanho** do salto e a rotina volta;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-jump-on-true-subroutine`, título e fonte livro+ano+parte+seção+página foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thejumpontruesubroutine`, `jump-true`, `jump-on-true`) e as pastas paralelas da sequência 504 — livres (a seção só era citada dentro da tabela de endereços já convertida, sem conversão própria). A pasta reservada `cogitado-washermen-apprentice-rat/` foi renomeada para `the-jump-on-true-subroutine/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (jump-true é o offset 00), **INICIO?** (começa em 1C2F), **APONTA?** (o número é apontado por DE), **BUSCA?** (`LD A,(DE)` busca o expoente), **DESTINO?** (salta NZ para JUMP em 1C23), **FALSO?** (se falso, pula o tamanho do salto) e **PARTE?** (a seção é da Parte B, p. 64).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (01/02/34, 1C23/19E3/19F6, HL/BC/AF, MANTISS/SINAL/TOKEN, 1C2F/1C37/002B, VALOR/OFFSET/EXPOENT, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de BUSCA e FALSO. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Jump on True' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 00, início 1C2F, DE aponta o número, busca do expoente, salto NZ para 1C23, falso pula o tamanho, Parte B p. 64).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-jump-on-true-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-jump-on-true-subroutine.wav` / `.cas` | `the-jump-on-true-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-jump-on-true-subroutine-mono.wav` / `.cas` | `the-jump-on-true-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-jump-on-true-subroutine-sg6.wav` / `.cas` | `the-jump-on-true-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-jump-on-true-subroutine` | `$34DF` |
| `the-jump-on-true-subroutine-basic` | `$36BD` |
| `the-jump-on-true-subroutine-mono` | `$3502` |
| `the-jump-on-true-subroutine-mono-basic` | `$36E0` |
| `the-jump-on-true-subroutine-sg6` | `$3683` |
| `the-jump-on-true-subroutine-sg6-basic` | `$3861` |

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
