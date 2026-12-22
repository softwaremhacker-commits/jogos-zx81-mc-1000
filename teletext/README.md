# Teletext — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 539 da frente ZX 81 - MC 1000.
O programinha de 1K de teletexto no ZX81 vira quiz: diante de uma pergunta sobre a página do índice, as emissoras do Ceefax e do Oracle, o tamanho da tela, as cores do Fastext e o ano de estreia, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Euchremen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Teletext**, type-in ZX81 de **D. Wishart**, seção **The 1K Corral**, revista ***ZX Computing***, edição de **abril/maio de 1984**, **p. 91**;
- o corpo da edição confere: é programa de 1K para o ZX81 (a coluna The 1K Corral é de programas ZX81 de 1K; o sumário de type-ins da revista o classifica como utilitário ZX81 em BASIC), não de Spectrum nem de ZX80.

Anti-duplicado: slug `teletext`, título e fonte revista+edição+página (ZX Computing, abril/maio de 1984, p. 91) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes e as pastas paralelas da sequência 539 — livres. Candidatos descartados na varredura do sumário de type-ins da ZX Computing: Currency Conversion, Four in a Row e Fireman (variantes já convertidas Currency Converter, Connect Four e The Fireman), Chomp (já convertido como Dodgem Chomp, mesma fonte/página), The Ings of Threek, Quadratic Formulae, Capitals of the World, Maths Maze, Micromouse, Money Grabber, Orbit, Othello, Pattern, Pig Latin, Pinball, Pit with Monsters, Pontoons e Power Boat (já convertidos em variantes como Math Maze, Micro Mouse, Money Grabba/Moneygrabber, Orbit ZX81, Othello ZX81, Pattern I/II, Pig Latin Generator, Pinball ZX81, Monster Pit, Pontoon e Powerboat). A pasta reservada `cogitado-euchremen-apprentice-rat/` foi renomeada para `teletext/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre o teletexto: **PAGINA?** (índice do Ceefax na página 100), **CANAL?** (Ceefax é da BBC), **ORACLE?** (Oracle é da ITV), **LARGURA?** (tela de 40 colunas), **ALTURA?** (24 linhas), **CORES?** (Fastext tem 4 cores) e **ANO?** (Ceefax estreou em 1974).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (200/300/400, ITV/CH4/SKY, BBC/CH4/SKY, 32/64/80 colunas, 16/32/25 linhas, 2/3/6 cores, 1972/1976/1980); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de teletexto em 1K; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do teletexto, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do teletexto (índice na página 100; Ceefax da BBC; Oracle da ITV; tela de 40×24; Fastext de 4 cores; Ceefax desde 1974).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/teletext.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `teletext.wav` / `.cas` | `teletext-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `teletext-mono.wav` / `.cas` | `teletext-mono-basic.wav` / `.cas` |
| SG6 em blocos | `teletext-sg6.wav` / `.cas` | `teletext-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `teletext` | `$34D2` |
| `teletext-basic` | `$36B0` |
| `teletext-mono` | `$34F5` |
| `teletext-mono-basic` | `$36D3` |
| `teletext-sg6` | `$3676` |
| `teletext-sg6-basic` | `$3854` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa do teletexto, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
