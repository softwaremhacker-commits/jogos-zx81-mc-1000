# The 'S-String' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 520 da frente ZX 81 - MC 1000.
A seção que fecha um resultado string dentro de SCANNING, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o tipo do resultado, o bit resetado de FLAGS, a rotina que empilha os parâmetros, o próximo caractere, o salto seguinte e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Vinemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'S-String' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro de **SCANNING**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, em **0FED** um resultado **string** já foi identificado (INKEY$ ou string entre aspas); o **bit 6 de FLAGS** é resetado (resultado string); se a linha está executando (bit 7), **STK-STORE** em **12C3** empilha os parâmetros na pilha da calculadora como "último valor"; depois **NEXT-CH** (**0020**) move para o próximo caractere e o fluxo salta para **S-CONT-3** em **1088**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-s-string-section`, título e fonte livro+ano+parte+seção (S-STRING, início 0FED, dentro de SCANNING) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thesstringsection`, `s-string`, `sstring`) e as pastas paralelas da sequência 520 — livres (The 'S-Inkey$' Section e The 'S-Alphnum' Section, já convertidas, são as seções vizinhas de SCANNING; nas paralelas da 520, S-Decimal e S-Quote são outros trechos — o candidato inicial S-Decimal foi abandonado por colisão com pasta paralela). A pasta reservada `cogitado-vinemen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 0FED), **TIPO?** (o resultado é STRING), **BIT?** (reseta o bit 6 de FLAGS), **CHAMA?** (chama STK-STORE em 12C3), **PROXIMO?** (NEXT-CH é 0020), **SALTA?** (depois salta para 1088) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0FD6/0FF8/1025, NUMERO/FUNCAO/LETRA, BIT 7/BIT 5/BIT 0, 11A7/19F6/14D9, 0018/0049/0028, 0FF8/1020/0F59, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'S-String' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 0FED, resultado string, reseta o bit 6 de FLAGS, chama STK-STORE em 12C3, próximo caractere 0020, salto para 1088, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-s-string-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-s-string-section.wav` / `.cas` | `the-s-string-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-s-string-section-mono.wav` / `.cas` | `the-s-string-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-s-string-section-sg6.wav` / `.cas` | `the-s-string-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-s-string-section` | `$34B9` |
| `the-s-string-section-basic` | `$3697` |
| `the-s-string-section-mono` | `$34DC` |
| `the-s-string-section-mono-basic` | `$36BA` |
| `the-s-string-section-sg6` | `$365D` |
| `the-s-string-section-sg6-basic` | `$383B` |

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
