# Using RAM Packs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 572 da frente ZX 81 - MC 1000.
O artigo da SYNC sobre fazer o TS1500 com o pack TS1016 de 16K (e o ZX81/TS1000 com 64K) enxergar a RAM extra vira quiz: diante de uma pergunta sobre o POKE que ativa a memória, os endereços da área extra, o teste da RAM e o código de máquina após o REM, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Centralpointmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Using RAM Packs**, artigo de **Edward Beeler**, revista **SYNC vol. 4 n. 2**, **março/abril de 1984**, **pp. 56–57**: no corpo da edição, o TS1500 com o pack **TS1016** de 16K é ativado com **POKE 16388,0**, **POKE 16389,192** e **NEW**, liberando os endereços **32768 a 49151** a cada ligamento; a listagem de teste grava **255** e depois **0** em cada endereço; não existe memória na faixa **8193–16383** (8K–16K); o código de máquina após um **REM** na primeira linha fica em **16514**; e, com pack de 64K, **POKE 16389,255** (com 16388,255) ativa os endereços até **65536**;
- o corpo da edição confere: é material do ZX81/TS1000/TS1500, não de Spectrum nem de ZX80.

Anti-duplicado: slug `using-ram-packs`, título e fonte revista+edição+páginas (SYNC vol. 4 n. 2, pp. 56–57) foram conferidos no catálogo, nos catálogos das faixas B e C, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`usingrampacks`, `ram-packs`, `using-ram-pack`) e as pastas paralelas da sequência 572 — livres (os demais títulos de RAM do catálogo, como The Great RAM Rescue, da mesma edição, pp. 64–67, são outros jogos). A pasta reservada `cogitado-centralpointmen-apprentice-rat/` foi renomeada para `using-ram-packs/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas do artigo: **POKE?** (POKE 16389,192 ativa o pack), **INICIO?** (a RAM extra começa em 32768), **FIM?** (termina em 49151), **TESTE?** (o teste grava 255), **VAZIO?** (sem memória na faixa 8K–16K), **REM?** (código após o REM em 16514) e **64K?** (com 64K, ativa até 65536).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio artigo (0/255/191, 16384/49151/8193, 32767/65535/16383, 0/128/64, 0K-8K/16K-32K/32K-48K, 16509/16513/16388, 49152/32768/16384); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de TESTE e REM. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original é material de referência sobre packs de RAM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do Using RAM Packs, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do artigo vêm o tema, o título e os fatos (POKE 16389,192, área 32768–49151, teste com 255, faixa vazia 8K–16K, REM em 16514, 64K até 65536).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/using-ram-packs.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `using-ram-packs.wav` / `.cas` | `using-ram-packs-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `using-ram-packs-mono.wav` / `.cas` | `using-ram-packs-mono-basic.wav` / `.cas` |
| SG6 em blocos | `using-ram-packs-sg6.wav` / `.cas` | `using-ram-packs-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `using-ram-packs` | `$34A5` |
| `using-ram-packs-basic` | `$3683` |
| `using-ram-packs-mono` | `$34C8` |
| `using-ram-packs-mono-basic` | `$36A6` |
| `using-ram-packs-sg6` | `$3649` |
| `using-ram-packs-sg6-basic` | `$3827` |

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
