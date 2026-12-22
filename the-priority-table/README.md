# The Priority Table — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 580 da frente ZX 81 - MC 1000.
A tabela de prioridades dos operadores binários, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre qual operador manda mais, qual cede, quanto valem AND, as comparações, soma/menos e vezes/divide, e onde a tabela começa, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Seasidemen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The Priority Table**, seção da **Parte B (0F55H–1DFFH)**, logo após a **'Scanning' Subroutine**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, a tabela ocupa **110F–111B** e guarda a prioridade de cada operador binário — **OR 2**, **AND 3**, comparações (**<=**, **>=**, **<>**, **>**, **<**, **=**) **5**, **+** e **-** **6**, **\*** e **/** **8** e **\*\*** (potência) **10**; na varredura da expressão, prioridade maior amarra mais ("binds tighter") e a menor cede, de modo que as operações enfileiradas são executadas na ordem certa;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-priority-table`, título e fonte livro+ano+parte+seção (The Priority Table, 110F–111B, Parte B) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/` das três faixas, incluindo variantes com e sem hífen (`priority-table`, `prioritytable`, `priority`, `110F` — nenhuma ocorrência como título/slug) e as pastas paralelas das sequências 579 e 580 — livres. A pasta reservada `cogitado-seasidemen-apprentice-rat/` foi renomeada para o slug final logo ao decidir o substituto, como reserva imediata, e as pastas de 579/580 foram reconferidas antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **MAIOR?** (a potência manda, prioridade 10), **MENOR?** (o OR cede, prioridade 2), **AND?** (vale 3), **COMPARA?** (=, <> e >= valem 5), **SOMA?** (soma e menos valem 6), **VEZES?** (vezes e divide valem 8) e **INICIO?** (a tabela começa em 110F).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria tabela (VEZES 8/DIV 8/SOMA 6, AND 3/IGUAL 5/SOMA 6, os valores vizinhos 2/5/6/8/10 e os endereços 104C/111B/10BC); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The Priority Table, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (tabela em 110F–111B, OR 2, AND 3, comparações 5, soma/menos 6, vezes/divide 8, potência 10, prioridade maior amarrando mais, Parte B). Nos cartões, a potência aparece como POT, a divisão como DIV e o igual como IGUAL, por largura do cartão e da fonte.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-priority-table.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-priority-table.wav` / `.cas` | `the-priority-table-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-priority-table-mono.wav` / `.cas` | `the-priority-table-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-priority-table-sg6.wav` / `.cas` | `the-priority-table-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-priority-table` | `$34DF` |
| `the-priority-table-basic` | `$36BD` |
| `the-priority-table-mono` | `$3502` |
| `the-priority-table-mono-basic` | `$36E0` |
| `the-priority-table-sg6` | `$3683` |
| `the-priority-table-sg6-basic` | `$3861` |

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
