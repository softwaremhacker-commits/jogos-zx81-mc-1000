# Line Print Utility — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 540 da frente ZX 81 - MC 1000.
A sub-rotina de quebra de linha do ZX81 vira quiz: diante de uma pergunta sobre as 32 colunas da tela, a busca para trás do espaço, o código do espaço, o passo do R, a palavra inteira no fim da linha, o limite de 31 letras e a margem reta, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Portorfordmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Line Print Utility**, type-in ZX81/TS1000 de **Albrecht**, revista ***SYNC***, **vol. 2, nº 6**, edição de **novembro/dezembro de 1982**, **p. 62**;
- o corpo da edição confere: é sub-rotina BASIC de quebra de linha para a tela de 32 colunas do ZX81/TS1000 (imprime o texto com a margem esquerda reta e cada linha terminando em palavra inteira, procurando para trás o espaço `CHR$ 0`), não de Spectrum nem de ZX80.

Anti-duplicado: slug `line-print-utility`, título e fonte revista+edição+página (SYNC, vol. 2, nº 6, novembro/dezembro de 1982, p. 62) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes e as pastas paralelas da sequência 540 — livres. Candidatos descartados na varredura da mesma edição da SYNC: A Keyboard Learning Game (já convertido como Keygame, mesma edição, p. 114), Curve Graphics (já convertido como Curve-plotting Graphics), Renumbering Basic Statements (variante já convertida Renumber) e Warp 81 (pasta paralela da própria sequência 540). A pasta reservada `cogitado-portorfordmen-apprentice-rat/` foi renomeada para `line-print-utility/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre a quebra de linha: **COLUNAS?** (a tela do ZX81 tem 32 colunas), **BUSCA?** (procura para trás o espaço), **CODIGO?** (espaço é `CHR$ 0`), **PASSO?** (R avança `STEP 32`), **CORTE?** (a linha acaba com palavra inteira), **LIMITE?** (palavra de mais de 31 letras quebra a rotina) e **MARGEM?** (a margem reta é a da esquerda).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (40/64/80 colunas, vogal/ponto/letra, CHR 32/128/11, STEP 16/24/40, cortada/hífen/metade, 15/32/63 letras, direita/centro/ambas); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de impressão de texto; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da quebra de linha, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os da rotina (32 colunas; busca para trás do espaço; espaço `CHR$ 0`; `STEP 32`; palavra inteira; limite de 31 letras; margem esquerda reta).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/line-print-utility.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `line-print-utility.wav` / `.cas` | `line-print-utility-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `line-print-utility-mono.wav` / `.cas` | `line-print-utility-mono-basic.wav` / `.cas` |
| SG6 em blocos | `line-print-utility-sg6.wav` / `.cas` | `line-print-utility-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `line-print-utility` | `$3541` |
| `line-print-utility-basic` | `$371F` |
| `line-print-utility-mono` | `$3564` |
| `line-print-utility-mono-basic` | `$3742` |
| `line-print-utility-sg6` | `$36E5` |
| `line-print-utility-sg6-basic` | `$38C3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da quebra de linha, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
