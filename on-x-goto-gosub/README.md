# On X Goto/Gosub — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 567 da frente ZX 81 - MC 1000.
O utilitário que acrescenta o desvio calculado ON X GOTO/GOSUB ao BASIC do ZX81 vira jogo de leitura de listagem: a tela mostra o comando, o valor de X e a lista de quatro linhas de destino; escolhe-se, entre quatro cartões, a linha para onde o programa vai, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Elginmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **On X Goto/Gosub**, utilitário ZX81 de **Mark Wenham**, matéria **Toolbox Trio**, revista ***ZX Computing***, edição de **agosto/setembro de 1984**, **p. 16**;
- o corpo da edição confere: seção **ZX81 Utilities**, com a chamada de que Mark Wenham mostra como acrescentar o constructo ON GOTO e de que os três utilitários da matéria são para o ZX81 ("all three for the ZX81"); o exemplo é `ON A GOTO` com linhas 200/300 e `RETURN` — não é de Spectrum nem de ZX80. O sumário de type-ins da revista também o classifica como utilitário ZX81 em código de máquina.

Anti-duplicado: slug `on-x-goto-gosub`, título, variantes e fonte revista+edição+página (ZX Computing, agosto/setembro de 1984, p. 16) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/` (inclusive as outras faixas e as paralelas da sequência 567) — livres. Goto, Gosub and Return, as rotinas GOTO/GOSUB da ROM e os tokens GOTO/GOSUB já convertidos são outros títulos e outras fontes. Candidatos descartados na varredura do sumário de type-ins da ZX Computing: Currency Conversion, Four in a Row, House Name File, Lissajous Sketchpad, Micromouse, Money Grabber, Pit with Monsters e Pontoons (já convertidos em variantes como Currency Converter, Connect Four, House Names, Auto-Lissajous, Micro Mouse, Money Grabba/Moneygrabber, Monster Pit e Pontoon, vários na mesma fonte/página). A pasta reservada `cogitado-elginmen-apprentice-rat/` foi renomeada para `on-x-goto-gosub/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 listas**, em ciclo: **GOTO?** (100, 200, 300, 400), **GOSUB?** (200, 300, 400, 500), **GOTO MIL?** (1000, 1500, 2000, 2500), **GOSUB 50?** (50, 100, 150, 200), duas **LISTA?** irregulares (120, 340, 560, 900 e 210, 430, 700, 990) e **EXEMPLO?** (`ON A GOTO`, como no exemplo da matéria). O valor de **X** (1 a 4, sorteado a cada rodada) escolhe a linha: X=1 é a primeira da lista, X=2 a segunda, e assim por diante.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com as quatro linhas da lista embaralhadas; **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra a linha certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário em código de máquina que acrescenta o ON X GOTO/GOSUB ao ZX81; virou partida solo curta: ler o comando, o X e a lista e acertar a linha de destino entre 4 cartões, com 7 listas, X sorteado, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o constructo, a distinção GOTO (não volta) × GOSUB (volta pelo RETURN, lembrada na ajuda) e o exemplo `ON A GOTO`.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/on-x-goto-gosub.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `on-x-goto-gosub.wav` / `.cas` | `on-x-goto-gosub-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `on-x-goto-gosub-mono.wav` / `.cas` | `on-x-goto-gosub-mono-basic.wav` / `.cas` |
| SG6 em blocos | `on-x-goto-gosub-sg6.wav` / `.cas` | `on-x-goto-gosub-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (comando, lista, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `on-x-goto-gosub` | `$32E2` |
| `on-x-goto-gosub-basic` | `$34C0` |
| `on-x-goto-gosub-mono` | `$3305` |
| `on-x-goto-gosub-mono-basic` | `$34E3` |
| `on-x-goto-gosub-sg6` | `$3486` |
| `on-x-goto-gosub-sg6-basic` | `$3664` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a lista e o X da memória, recalcula o destino esperado (lista[X-1]), confere cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
