# A Mystery Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 581 da frente ZX 81 - MC 1000.
Um programa misterioso roda e só mostra pistas da saída: diante de cada pista, escolhe-se, entre quatro cartões, o que o programa faz, antes que o tempo acabe — descobrir o que ele faz e como funciona, como pedia o original.

## Origem e troca declarada

O cogitado reservado da sequência era **"Hammondmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **A Mystery Program**, type-in publicado primeiro na revista britânica **Your Computer**, **fevereiro de 1982** (autor ilegível na republicação), republicado com pequena variação na **Timelinez** por **Bob Orrfelt** para TS1000/ZX81: "o mistério é descobrir o que ele faz e como funciona; digite e rode antes de ler adiante";
- o corpo da edição confere: é material do TS1000/ZX81, não de Spectrum nem de ZX80.

Anti-duplicado: slug `a-mystery-program`, título e fonte revista+edição (Your Computer, fevereiro de 1982, A Mystery Program) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`mystery-program`, `mysteryprogram`, `mystery` — nenhuma ocorrência como título/slug) e as pastas paralelas das sequências 581 e 582 — livres. A pasta reservada `cogitado-hammondmen-apprentice-rat/` foi renomeada para o slug final logo ao decidir o substituto, como reserva imediata, e as pastas de 581/582 foram reconferidas antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 pistas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 pistas**, em ciclo: **PARES?** (saída 2 4 6 8), **QUADRAD?** (saída 1 4 9 16), **ESPIRAL?** (a tela mostra uma espiral), **ELEVA?** (entra 5, sai 25), **ORDENA?** (entra 3 1 2, sai 1 2 3), **CONTA?** (conta 10 9 8 e depois 7 6 5) e **LETRAS?** (saída A B C D e depois E F G).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria pista (IMPARES/PRIMOS/CUBOS, CIRCULO/QUADRAD/TRIANGU, DOBRO/TRIPLO/METADE e as saídas vizinhas); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa original é um mistério único para rodar e decifrar; virou partida solo curta: quiz de 4 cartões sobre 7 pistas de saída de programas misteriosos, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema, o título e a ideia (descobrir o que o programa faz a partir do que ele mostra). Nos cartões, quadrados e triângulo aparecem como QUADRAD e TRIANGU, por largura do cartão e da fonte.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-mystery-program.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-mystery-program.wav` / `.cas` | `a-mystery-program-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-mystery-program-mono.wav` / `.cas` | `a-mystery-program-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-mystery-program-sg6.wav` / `.cas` | `a-mystery-program-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pista, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-mystery-program` | `$3552` |
| `a-mystery-program-basic` | `$3730` |
| `a-mystery-program-mono` | `$3575` |
| `a-mystery-program-mono-basic` | `$3753` |
| `a-mystery-program-sg6` | `$36F6` |
| `a-mystery-program-sg6-basic` | `$38D4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pista da memória, confere a resposta certa, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
