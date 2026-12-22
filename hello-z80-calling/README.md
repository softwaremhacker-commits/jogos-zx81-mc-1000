# Hello, Z80 Calling... — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 570 da frente ZX 81 - MC 1000.
As chamadas da ROM do ZX81 viram quiz: diante de uma pergunta sobre os endereços das rotinas de PRINT, teclado, SCROLL e PLOT, a ordem de saída da pilha e o que o CALL guarda, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Harpermen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **"Hello, Z80 Calling..."**, type-in/artigo ZX81/TS1000 de **Harry Doakes**, revista ***SYNC***, **vol. 3, nº 6**, edição de **novembro/dezembro de 1983**, **pp. 64-70** (parte 5 da série de código de máquina: as "ROM calls");
- o corpo da edição confere: o artigo pede ROM de 8K e 1K de RAM e trata das sub-rotinas da ROM do ZX81/TS1000 (PRINT em 16, varredura do teclado em 699, achar o caractere em 1981, SCROLL em 3086, PLOT/UNPLOT em 2994, pilha PUSH/POP e CALL/RET), não de Spectrum nem de ZX80.

Anti-duplicado: slug `hello-z80-calling`, título, variantes (`hello`, `z80-calling`, `rom-calls`) e fonte revista+edição+página (SYNC, vol. 3, nº 6, novembro/dezembro de 1983, pp. 64-70) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas paralelas da sequência 570 — livres. A pasta reservada `cogitado-harpermen-apprentice-rat/` foi renomeada para `hello-z80-calling/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre as ROM calls: **PRINT?** (imprimir 1 caractere é CALL 16), **TECLA?** (varrer o teclado é CALL 699), **LETRA?** (HL vira BC e CALL 1981 acha a letra), **SCROLL?** (CALL 3086), **PLOT?** (PLOT/UNPLOT usam CALL 2994), **PILHA?** (PUSH HL, DE, BC sai POP BC, DE, HL — cartão `BCDEHL`) e **CALL?** (CALL tem 3 bytes e guarda o PC na pilha).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (os outros endereços do artigo, ordens trocadas da pilha, SP/HL/AF); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo de código de máquina com listagens de exemplo; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas das ROM calls, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do artigo (PRINT CALL 16; teclado CALL 699; letra CALL 1981; SCROLL CALL 3086; PLOT/UNPLOT CALL 2994; POP na ordem inversa do PUSH; CALL de 3 bytes guarda o PC).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hello-z80-calling.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hello-z80-calling.wav` / `.cas` | `hello-z80-calling-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hello-z80-calling-mono.wav` / `.cas` | `hello-z80-calling-mono-basic.wav` / `.cas` |
| SG6 em blocos | `hello-z80-calling-sg6.wav` / `.cas` | `hello-z80-calling-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hello-z80-calling` | `$3503` |
| `hello-z80-calling-basic` | `$36E1` |
| `hello-z80-calling-mono` | `$3526` |
| `hello-z80-calling-mono-basic` | `$3704` |
| `hello-z80-calling-sg6` | `$36A7` |
| `hello-z80-calling-sg6-basic` | `$3885` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa das ROM calls, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
