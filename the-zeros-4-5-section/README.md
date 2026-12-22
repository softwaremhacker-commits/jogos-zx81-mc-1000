# The 'Zeros-4/5' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 537 da frente ZX 81 - MC 1000.
O trecho que zera o addend (e, no near underflow, produz só 4 bytes zero), dentro de THE 'SHIFT ADDEND' SUBROUTINE, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o rótulo anterior, o que é zerado, a marca de sinal, o DE final, como fecha e quantos bytes zero saem no underflow, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Yaquinamen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Zeros-4/5' Section**, rótulo **ZEROS-4/5** em **1738**, dentro de **THE 'SHIFT ADDEND' SUBROUTINE** (SHIFT-FP em 171A), logo após **ADDEND-0** (1736), **pp. 38-39** da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, ZEROS-4/5 zera o addend em D', E', D e E junto com sua marca L' (00 para positivo, FF para negativo), com **LD L,+00**, **LD D,A**, **LD E,L**, **EXX**, **LD DE,+0000** e **RET**; chamada para o near underflow (em 1836), produz só 4 bytes zero;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-zeros-4-5-section`, título e fonte livro+ano+parte+páginas+seção (ZEROS-4/5, início 1738, Parte B, pp. 38-39) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`zeros-4-5`, `zeros45`, `zeros-45`, `zeros 4/5`) e as pastas paralelas da sequência 537 — livres como título convertido (as menções a ZEROS-4/5 no catálogo são referências dentro das seções Near-Zero e Addend-0, não conversão desta seção). A pasta reservada `cogitado-yaquinamen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1738), **ANTES?** (antes vem 1736, ADDEND-0), **ZERA?** (zera o addend), **MARCA?** (marca L' 00/FF), **DE?** (DE final 0000), **FECHA?** (fecha com RET) e **UNDER?** (no underflow, 4 bytes zero).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1736/171A/1741, 171A/1722/1741, augend/ponteiro/contador, só 00/só FF/80/00, DE FFFF/HL 0000/BC 0000, DJNZ/JR NZ/CALL, 5/3/2 bytes); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Zeros-4/5' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1738, anterior 1736, addend zerado, marca 00/FF, DE 0000, RET, 4 bytes no underflow, Parte B, pp. 38-39).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-zeros-4-5-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-zeros-4-5-section.wav` / `.cas` | `the-zeros-4-5-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-zeros-4-5-section-mono.wav` / `.cas` | `the-zeros-4-5-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-zeros-4-5-section-sg6.wav` / `.cas` | `the-zeros-4-5-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-zeros-4-5-section` | `$34B2` |
| `the-zeros-4-5-section-basic` | `$3690` |
| `the-zeros-4-5-section-mono` | `$34D5` |
| `the-zeros-4-5-section-mono-basic` | `$36B3` |
| `the-zeros-4-5-section-sg6` | `$3656` |
| `the-zeros-4-5-section-sg6-basic` | `$3834` |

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
