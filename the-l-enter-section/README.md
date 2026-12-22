# The 'L-Enter' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 529 da frente ZX 81 - MC 1000.
O trecho que copia a string do espaço de trabalho para o lugar dela na área de variáveis, dentro da rotina LET na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, a troca dos ponteiros, o teste do comprimento, o retorno se é zero, o que o PUSH salva, a instrução que move e o que volta em HL, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Cranberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido. Um primeiro substituto cogitado, The 'L-String' Section, foi abandonado porque uma pasta paralela da sequência 529 o reivindicou antes; o substituto final é:

- **The 'L-Enter' Section**, seção da **Parte B (0F55H–1DFFH)**, **p. 21**, dentro da rotina **LET**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **L-ENTER** em **13AE** copia a string do espaço de trabalho para o seu lugar na área de variáveis — trecho também usado para transferir valores numéricos; **EX DE,HL** troca os ponteiros, **LD A,B** e **OR C** testam o comprimento e **RET Z** volta se ele é zero (não há o que mover), **PUSH DE** salva o endereço do elemento, **LDIR** move a string ou o número e **POP HL** devolve o endereço do elemento em HL, com **RET** encerrando as variáveis de matriz;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-l-enter-section`, título e fonte livro+ano+parte+página+seção (L-ENTER, início 13AE, dentro de LET) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thelentersection`, `l-enter`, `lenter`, endereço `13AE`) e as pastas paralelas da sequência 529 — livres como título (13AE só citado como distrator/alvo em seções vizinhas já convertidas; Enterprise, da sequência 203, é outro jogo; a paralela the-l-string-section é outra seção). A pasta reservada `cogitado-cranberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 13AE), **TROCA?** (troca os ponteiros com EX DE,HL), **TESTA?** (testa o comprimento com B OR C), **SE ZERO?** (volta com RET Z), **SALVA?** (salva o elemento com PUSH DE), **MOVE?** (move com LDIR) e **VOLTA?** (volta o endereço com POP HL).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (13AB/13B7/13CE, AF,AF/HL,DE/SP,HL, A AND B/CP +00/BIT 6 C, RET NZ/JR Z/JP Z, PUSH HL/PUSH BC/POP DE, LDDR/LDI/LDD, POP DE/POP BC/PUSH HL); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'L-Enter' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 13AE, troca EX DE,HL, teste B OR C, RET Z se zero, PUSH DE, LDIR, POP HL, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-l-enter-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-l-enter-section.wav` / `.cas` | `the-l-enter-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-l-enter-section-mono.wav` / `.cas` | `the-l-enter-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-l-enter-section-sg6.wav` / `.cas` | `the-l-enter-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-l-enter-section` | `$34C9` |
| `the-l-enter-section-basic` | `$36A7` |
| `the-l-enter-section-mono` | `$34EC` |
| `the-l-enter-section-mono-basic` | `$36CA` |
| `the-l-enter-section-sg6` | `$366D` |
| `the-l-enter-section-sg6-basic` | `$384B` |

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
