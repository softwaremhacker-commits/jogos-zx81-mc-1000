# The 'D-No-Loop' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 530 da frente ZX 81 - MC 1000.
O laço que percorre cada dimensão especificada na linha BASIC do DIM, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o avanço de CH-ADD, o limite posto em H, a chamada que avalia o parâmetro, o incremento do contador de dimensões, onde fica o total de bytes e o caractere que faz o laço repetir, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Loganberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'D-No-Loop' Section**, seção da **Parte B (0F55H–1DFFH)**, **p. 23**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **D-NO-LOOP** em **1435**, dentro de **DIM**, laço passado para cada dimensão especificada na linha BASIC, com o total de bytes dos elementos montado em DE — **RST 0020 (NEXT-CH)** avança CH-ADD, **LD H,40** põe o valor-limite e **CALL 12DD (INT-EXP1)** avalia o parâmetro (fora de faixa, **JP C,1231, REPORT-3**); **INC H** aumenta o contador de dimensões, **CALL 1305 (HL=HL\*DE)** multiplica e **EX DE,HL** deixa o total de bytes em DE; **CP 1A** (vírgula) e **JR Z,1435** repetem o laço se houver outra dimensão, e **CP 11** confere o fecha-parênteses;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-d-no-loop-section`, título e fonte livro+ano+parte+página+seção (D-NO-LOOP, início 1435) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thednoloopsection`, `d-no-loop`, `dnoloop`, `1435` — este só como distrator no README da seção DIM-Sizes da sequência 529) e as pastas paralelas da sequência 530 — livres (a paralela já renomeada ocupava `the-e-format-section`, seção distinta). A pasta reservada `cogitado-loganberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1435), **AVANCA?** (RST 20 avança CH-ADD), **LIMITE?** (H recebe 40), **AVALIA?** (INT-EXP1 em 12DD avalia o parâmetro), **CONTA?** (INC H conta a dimensão), **TOTAL?** (o total de bytes fica em DE) e **REPETE?** (vírgula repete o laço).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1409/1426/147F, RST 18/30/10, H=00/05/80, 1305/111C/099E, INC BC/DEC H/INC L, HL/BC/AF, PONTO/FECHA )/DOIS-PT); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'D-No-Loop' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1435, RST 20, limite H=40, chamada 12DD, INC H, total em DE, repetição na vírgula, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-d-no-loop-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-d-no-loop-section.wav` / `.cas` | `the-d-no-loop-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-d-no-loop-section-mono.wav` / `.cas` | `the-d-no-loop-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-d-no-loop-section-sg6.wav` / `.cas` | `the-d-no-loop-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-d-no-loop-section` | `$34DD` |
| `the-d-no-loop-section-basic` | `$36BB` |
| `the-d-no-loop-section-mono` | `$3500` |
| `the-d-no-loop-section-mono-basic` | `$36DE` |
| `the-d-no-loop-section-sg6` | `$3681` |
| `the-d-no-loop-section-sg6-basic` | `$385F` |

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
