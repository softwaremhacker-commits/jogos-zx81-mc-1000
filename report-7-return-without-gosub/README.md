# Report-7 - Return Without Gosub — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 498 da frente ZX 81 - MC 1000.
A seção do erro "return sem gosub" da ROM do ZX81 vira quiz: diante de uma pergunta sobre como o report 7 é dado, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Wrenchmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Report-7 - return without gosub**, seção da **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): a seção começa em **0EE5**, restaura a pilha (**EX (SP),HL** e **PUSH HL**) e dá o report 7 com **RST 0008, ERROR-1** e **DEFB +06**; quem salta para ela é a rotina **RETURN (0ED8)**, quando o H da linha de retorno tirada da pilha do GOSUB vale **+3E** (não é linha de verdade); se for linha, guarda **ERR-SP** e segue para **GOTO-2 (0E86)**;
- o sumário e o corpo da edição conferem: a Parte A lista "REPORT-7 - return without gosub" depois da rotina RETURN e antes da rotina INPUT, e o corpo traz REPORT-7 em 0EE5, a restauração da pilha e o DEFB +06. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `report-7-return-without-gosub`, título e fonte livro+ano+parte+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas paralelas da sequência 498 — livres (distinto de `report-1-next-without-for`, `report-4-out-of-ram`, `report-8-input-as-direct-command`, `report-codes`, `the-return-command-routine` e das demais seções do Logan já convertidas). A pasta reservada `cogitado-wrenchmen-apprentice-rat/` foi renomeada para `report-7-return-without-gosub/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (REPORT-7 em 0EE5), **ERRO?** (return sem GOSUB), **PILHA?** (restaura a pilha), **CHAMA?** (RST 0008), **BYTE?** (DEFB +06), **TESTA?** (RETURN testa H = 3E) e **PARTE?** (a seção fica na Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0ED8/0EE9/0F21, FOR/INPUT/RAM, TELA/LINHA/TECLA, 0010/0020/0028, +00/+03/+07, 3F/76/FF, PARTE B/PARTE C/TABELA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de CHAMA e TESTA. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção Report-7 - return without gosub, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (0EE5, return sem GOSUB, restauração da pilha, RST 0008, DEFB +06, teste H = 3E no RETURN 0ED8, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/report-7-return-without-gosub.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `report-7-return-without-gosub.wav` / `.cas` | `report-7-return-without-gosub-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `report-7-return-without-gosub-mono.wav` / `.cas` | `report-7-return-without-gosub-mono-basic.wav` / `.cas` |
| SG6 em blocos | `report-7-return-without-gosub-sg6.wav` / `.cas` | `report-7-return-without-gosub-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `report-7-return-without-gosub` | `$3486` |
| `report-7-return-without-gosub-basic` | `$3664` |
| `report-7-return-without-gosub-mono` | `$34A9` |
| `report-7-return-without-gosub-mono-basic` | `$3687` |
| `report-7-return-without-gosub-sg6` | `$362A` |
| `report-7-return-without-gosub-sg6-basic` | `$3808` |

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
