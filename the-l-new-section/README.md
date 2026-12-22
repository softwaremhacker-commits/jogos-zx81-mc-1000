# The 'L-New$' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 528 da frente ZX 81 - MC 1000.
A seção que cria a string simples nova, dentro de LET, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o valor carregado em A, de onde vem o nome, como ele é marcado, em que seção cai, como o nome é salvo e que chamada busca os parâmetros da string, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Strawberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'L-New$' Section**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, dentro de **LET**, **L-NEW$** em **13C8** cria a string simples nova; **LD A,+60** prepara a marca do nome, **HL,(DEST)** busca o endereço do nome e **XOR (HL)** marca o nome; cai em **L-STRING** (13CE), onde **PUSH AF** salva o nome e **CALL 13F8,STK-FETCH** busca os parâmetros da string;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-l-new-section`, título e fonte livro+ano+parte+seção (L-NEW$, início 13C8) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thelnewsection`, `l-new`, `l new`, `lnew`, `13C8`) e as pastas paralelas da sequência 528 — livres como título (L-NEW$/13C8 só citado como alvo de salto em LET/L-EACH-CH já convertidos). A pasta reservada `cogitado-strawberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 13C8), **A VALE?** (LD A,+60), **NOME DE?** (o nome vem de DEST), **MARCA?** (marca com XOR HL), **CAI EM?** (cai em L-STRING, 13CE), **SALVA?** (salva o nome com PUSH AF) e **CHAMA?** (chama STK-FETCH em 13F8).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (13B7/13CE/136E, +40/+80/+0D, FLAGS/STRLEN/E-LINE, OR HL/AND HL/LD HL, 13E7/13AE/13B7, PUSH HL/PUSH BC/POP AF, 0030/14D2/14C7); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'L-New$' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 13C8, LD A,+60, nome de DEST, XOR (HL) marca, cai em L-STRING 13CE, PUSH AF salva, STK-FETCH 13F8, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-l-new-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-l-new-section.wav` / `.cas` | `the-l-new-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-l-new-section-mono.wav` / `.cas` | `the-l-new-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-l-new-section-sg6.wav` / `.cas` | `the-l-new-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-l-new-section` | `$34D1` |
| `the-l-new-section-basic` | `$36AF` |
| `the-l-new-section-mono` | `$34F4` |
| `the-l-new-section-mono-basic` | `$36D2` |
| `the-l-new-section-sg6` | `$3675` |
| `the-l-new-section-sg6-basic` | `$3853` |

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
