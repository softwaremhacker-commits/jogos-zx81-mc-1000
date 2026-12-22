# A Cheap and Simple EPROM Programmer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 543 da frente ZX 81 - MC 1000.
O gravador de EPROM barato e simples para o ZX81/TS1000, que deixa rotinas próprias fixas e instantâneas numa EPROM de 4K, sem LOAD de fita nem gasto de RAM, vira quiz: diante de uma pergunta sobre o tamanho da EPROM, como ficam as rotinas, sem LOAD de quê, um exemplo de rotina, com qual módulo conflita, onde estão os pinos do conector e o poder de qual processador liberta, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Wheelermen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **A Cheap and Simple EPROM Programmer**, de **Daniel Schaaf**, revista **SYNC**, **vol. 3, n. 1, janeiro/fevereiro de 1983, pp. 76–85**: no corpo da edição, o acessório permite ter rotinas próprias (como as que remedeiam faltas do BASIC, ex. SCROLL) permanentemente e instantaneamente disponíveis numa **EPROM de 4K**, sem LOAD da fita e sem desperdício de RAM, "libertando o poder inerente ao Z80"; os pinos do conector de borda são os do manual do ZX81. Correção do autor na SYNC vol. 3, n. 2: como projetado, não funciona com módulos de **64K**, que geram os próprios sinais ROM C/S, em conflito com os do gravador;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `a-cheap-and-simple-eprom-programmer`, título e fonte revista+edição+páginas (SYNC vol. 3 n. 1, pp. 76–85) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`eprom-programmer`, `cheap-and-simple-eprom`) e as pastas paralelas da sequência 543 — livres. A pasta reservada `cogitado-wheelermen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas do artigo: **TAMANHO?** (EPROM de 4K), **ROTINAS?** (ficam FIXAS), **SEM O QUE?** (sem LOAD de FITA), **EXEMPLO?** (SCROLL), **CONFLITO?** (módulo de 64K), **PINOS?** (no MANUAL do ZX81) e **LIBERTA?** (o poder do Z80).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (2K/8K/16K, NA RAM/NA FITA/SOMEM, RAM/TELA/TECLA, GOTO/LET/FOR, 16K/32K/2K, REVISTA/CARTAO/CABO, 6502/6809/8080); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original é projeto de hardware de referência; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do artigo A Cheap and Simple EPROM Programmer, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do artigo vêm o tema, o título e os fatos (EPROM de 4K, rotinas fixas, sem LOAD de fita, SCROLL, conflito com 64K, pinos no manual, Z80, SYNC vol. 3 n. 1, pp. 76–85).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-cheap-and-simple-eprom-programmer.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-cheap-and-simple-eprom-programmer.wav` / `.cas` | `a-cheap-and-simple-eprom-programmer-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-cheap-and-simple-eprom-programmer-mono.wav` / `.cas` | `a-cheap-and-simple-eprom-programmer-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-cheap-and-simple-eprom-programmer-sg6.wav` / `.cas` | `a-cheap-and-simple-eprom-programmer-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-cheap-and-simple-eprom-programmer` | `$34E5` |
| `a-cheap-and-simple-eprom-programmer-basic` | `$36C3` |
| `a-cheap-and-simple-eprom-programmer-mono` | `$3508` |
| `a-cheap-and-simple-eprom-programmer-mono-basic` | `$36E6` |
| `a-cheap-and-simple-eprom-programmer-sg6` | `$3689` |
| `a-cheap-and-simple-eprom-programmer-sg6-basic` | `$3867` |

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
