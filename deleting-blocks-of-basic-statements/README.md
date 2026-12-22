# Deleting Blocks of Basic Statements — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 544 da frente ZX 81 - MC 1000.
A rotina simples para apagar um bloco inteiro de linhas BASIC de uma vez, em vez de linha a linha, vira quiz: diante de uma pergunta sobre a variável usada, seu endereço, o bloco do exemplo, o comando de partida, a parada, a limpeza final e o cálculo de S, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Manzanitamen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Deleting Blocks of Basic Statements**, de **Don Kraska**, revista **SYNC vol. 3 n. 2**, **março/abril de 1983**, **p. 72**, type-in para **ZX81/TS1000**: usando a variável **NXTLIN** em **16425**, o comprimento do bloco é gravado num REM e apagar esse REM apaga o bloco todo; no exemplo apagam-se as linhas **200 a 5000** com **GOTO 5001**, para-se com **9/199** e apagam-se as linhas **191, 192 e 5002**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `deleting-blocks-of-basic-statements`, título e fonte revista+edição+página (SYNC vol. 3 n. 2, p. 72) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`deletingblocks`, `delete-blocks`, `blocks-of-basic`, `kraska` — nenhuma ocorrência) e as pastas paralelas da sequência 544 — livres. A pasta reservada `cogitado-manzanitamen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas do artigo: **VARIAVEL?** (NXTLIN), **ENDERECO?** (16425), **APAGA ATE?** (5000, no exemplo 200-5000), **GOTO?** (5001), **PARA COM?** (9/199), **APAGA TAMBEM?** (5002, além de 191 e 192) e **S = NXTLIN MAIS?** (+3).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio artigo (STKEND/RAMTOP/E-LINE, 16424/16426/16396, 5001/5010/9990, 191/199/5002, 9/191, 0/199 e 9/5001, 5001/5010/199, +1/+5/-1); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original é uma rotina utilitária de edição de programa; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do artigo Deleting Blocks of Basic Statements, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do artigo vêm o tema, o título e os fatos (NXTLIN em 16425, bloco 200-5000 do exemplo, GOTO 5001, parada 9/199, limpeza de 191/192/5002, S = NXTLIN +3, SYNC vol. 3 n. 2, p. 72).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/deleting-blocks-of-basic-statements.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `deleting-blocks-of-basic-statements.wav` / `.cas` | `deleting-blocks-of-basic-statements-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `deleting-blocks-of-basic-statements-mono.wav` / `.cas` | `deleting-blocks-of-basic-statements-mono-basic.wav` / `.cas` |
| SG6 em blocos | `deleting-blocks-of-basic-statements-sg6.wav` / `.cas` | `deleting-blocks-of-basic-statements-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `deleting-blocks-of-basic-statements` | `$34E1` |
| `deleting-blocks-of-basic-statements-basic` | `$36BF` |
| `deleting-blocks-of-basic-statements-mono` | `$3504` |
| `deleting-blocks-of-basic-statements-mono-basic` | `$36E2` |
| `deleting-blocks-of-basic-statements-sg6` | `$3685` |
| `deleting-blocks-of-basic-statements-sg6-basic` | `$3863` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa do artigo, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
