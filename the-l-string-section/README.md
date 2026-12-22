# The 'L-String' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 529 da frente ZX 81 - MC 1000.
A seção que entra a string nova nas variáveis, dentro de LET, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, como o nome é salvo, a chamada que busca os parâmetros, como se acha o fim+1, o total com os caracteres, como o espaço é aberto e como a string é copiada, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Gooseberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'L-String' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro da rotina **LET**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **L-STRING** em **13CE** entra a string nova nas variáveis — **PUSH AF** salva o nome, **CALL 13F8 (STK-FETCH)** busca os parâmetros da string, **EX DE,HL** troca os ponteiros e **ADD HL,BC** acha o fim da string nova +1; **INC BC** três vezes dá o total (caracteres + 3) e **RST 0030 (BC-SPACES)** abre o espaço no work space; **LDDR** copia a string para o espaço preparado e o comprimento é gravado na variável;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-l-string-section`, título e fonte livro+ano+parte+seção (L-STRING, início 13CE, dentro de LET) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thelstringsection`, `l-string`, `lstring`, endereço `13CE`) e as pastas paralelas da sequência 529 — livres como título (L-STRING/13CE só citado como alvo de chamada em L-ADD$/L-NEW$ já convertidos; as paralelas the-l-enter-section, the-l-clear-section e the-dim-sizes-section são outras seções). A pasta reservada `cogitado-gooseberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 13CE), **SALVA?** (salva o nome com PUSH AF), **CHAMA?** (chama STK-FETCH em 13F8), **FIM+1?** (fim+1 é HL+BC), **SOMA?** (total é caracteres + 3), **ESPACO?** (abre espaço com RST 0030) e **COPIA?** (copia a string com LDDR).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (13C8/13B7/13E7, PUSH HL/PUSH BC/POP AF, 0030/14C7/13E7, HL-BC/DE+BC/HL+DE, +1/+2/+5, RST28/RST18/RST10, LDIR/LDI/RET); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'L-String' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 13CE, PUSH AF salva o nome, STK-FETCH 13F8, fim+1 HL+BC, total caracteres + 3, RST 0030 abre espaço, LDDR copia, Parte B). No cartão, RST 0030 aparece abreviado RST30, para caber.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-l-string-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-l-string-section.wav` / `.cas` | `the-l-string-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-l-string-section-mono.wav` / `.cas` | `the-l-string-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-l-string-section-sg6.wav` / `.cas` | `the-l-string-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-l-string-section` | `$34CC` |
| `the-l-string-section-basic` | `$36AA` |
| `the-l-string-section-mono` | `$34EF` |
| `the-l-string-section-mono-basic` | `$36CD` |
| `the-l-string-section-sg6` | `$3670` |
| `the-l-string-section-sg6-basic` | `$384E` |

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
