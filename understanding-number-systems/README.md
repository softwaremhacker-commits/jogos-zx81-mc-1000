# Understanding Number Systems — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 539 da frente ZX 81 - MC 1000.
O artigo que explica os sistemas de numeração ao usuário do ZX81 vira quiz: diante de uma pergunta sobre as bases decimal, binária, octal e hexadecimal e o BCD, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Huntermen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Understanding Number Systems**, artigo de **James R. Avoli**, revista ***SYNC***, **vol. 3, n. 2**, **março/abril de 1983**, **pp. 50-52**: decimal base 10 (os dez dedos), binário base 2 (desligado/ligado), octal base 8 em grupos de 3 bits, hexadecimal base 16 em grupos de 4 bits com A valendo 10, o exemplo 4096 = 1000 em hexadecimal e o maior BCD de 16 bits, 9999;
- o corpo da edição confere: é matéria da SYNC, revista do ZX81/TS1000, sobre os sistemas de numeração do micro, não de Spectrum nem de ZX80.

Anti-duplicado: slug `understanding-number-systems`, título e fonte revista+edição+páginas (SYNC vol. 3 n. 2, pp. 50-52) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`understandingnumbersystems`, `number-systems` — nenhuma ocorrência como título convertido) e as pastas paralelas da sequência 539 — livres. Candidatos da mesma edição já convertidos e descartados: ZX Maze (SYNC v3 n2, pp. 76 e 78), Adding Feet and Inches (pp. 14 e 16) e Minotaur (p. 80). A pasta reservada `cogitado-huntermen-apprentice-rat/` foi renomeada para `understanding-number-systems/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre as bases: **DECIMAL?** (base dos dedos = 10), **BINARIO?** (ligado/desligado = base 2), **OCTAL?** (grupos de 3 bits = base 8), **HEXA?** (grupos de 4 bits = base 16), **LETRA A?** (A em hexa vale 10), **4096 HEX?** (4096 em hexa = 1000) e **BCD?** (maior BCD de 16 bits = 9999).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (as outras bases 2/8/10/16, 11/15/16 para a letra A, 4096/10000/FFFF para o 4096 em hexa, 65535/FFFF/4096 para o BCD); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo explicativo, sem programa; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas das bases, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema, o título e os fatos (decimal base 10 dos dedos; binário base 2 ligado/desligado; octal base 8 em grupos de 3 bits; hexa base 16 em grupos de 4 bits; A vale 10; 4096 é 1000 em hexa; maior BCD de 16 bits é 9999).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/understanding-number-systems.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `understanding-number-systems.wav` / `.cas` | `understanding-number-systems-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `understanding-number-systems-mono.wav` / `.cas` | `understanding-number-systems-mono-basic.wav` / `.cas` |
| SG6 em blocos | `understanding-number-systems-sg6.wav` / `.cas` | `understanding-number-systems-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `understanding-number-systems` | `$3489` |
| `understanding-number-systems-basic` | `$3667` |
| `understanding-number-systems-mono` | `$34AC` |
| `understanding-number-systems-mono-basic` | `$368A` |
| `understanding-number-systems-sg6` | `$362D` |
| `understanding-number-systems-sg6-basic` | `$380B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa das bases, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
