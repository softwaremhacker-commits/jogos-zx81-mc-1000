# Perceptions: Syncsums — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 594 da frente ZX 81 - MC 1000.
O checksum por XOR da revista SYNC vira quiz: diante de uma pergunta sobre o início do programa, a operação, os bytes reservados, a chance de acerto, o endereço da chamada em 16K, o ponteiro D-FILE e a ordem dos programas de apoio, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Pocatellomen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Perceptions: Syncsums**, type-in/artigo ZX81/TS1000 da revista **SYNC**, **Special Issue 1982**, pp. **12-13**: no corpo da edição, o SYNCSUM confere a digitação de um programa combinando por **XOR** os bytes do programa, que começa em **16509** (407D), com o ponteiro do display file (D-FILE) em **16396**; o resultado é menor que 256 e, se igual ao SYNCSUM original, há cerca de **90%** de chance de a digitação estar certa. A rotina fica residente: o programa **RSV** reserva **27** bytes, o **LDR** carrega a rotina nesse espaço e ela é chamada com **PRINT USR(x)**, com x = **32741** em 16K (17381 em 1K, 18405 em 2K);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `perceptions-syncsums`, título e fonte revista+edição+páginas (SYNC Special Issue 1982, pp. 12-13) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`syncsum`, `syncsums`, `perceptions` — só `extra-sensory-perception`, outro título) e as pastas paralelas das sequências 593/594 — livres. A pasta reservada `cogitado-pocatellomen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas do artigo: **INICIO?** (o programa começa em 16509), **OPERA?** (combina os bytes com XOR), **RESERVA?** (RSV reserva 27 bytes), **CHANCE?** (se igual, 90% de chance), **USR16K?** (PRINT USR(32741) em 16K), **D-FILE?** (ponteiro em 16396) e **ORDEM?** (primeiro RSV, depois LDR).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio artigo (16396/16388/16514, SOMA/AND/OR, 25/32/16, 50/75/100, 17381/18405/32714, 16388/16509/16389, LDR>RSV/NEW>RSV/RSV>NEW); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original é material de referência/utilitário; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do Perceptions: Syncsums, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do artigo vêm o tema, o título e os fatos (início 16509, XOR, reserva de 27 bytes, chance de 90%, USR 32741 em 16K, D-FILE em 16396, ordem RSV>LDR). Nos cartões, a chance aparece só como número (90), sem o sinal de porcentagem, por não haver glifo na fonte.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/perceptions-syncsums.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `perceptions-syncsums.wav` / `.cas` | `perceptions-syncsums-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `perceptions-syncsums-mono.wav` / `.cas` | `perceptions-syncsums-mono-basic.wav` / `.cas` |
| SG6 em blocos | `perceptions-syncsums-sg6.wav` / `.cas` | `perceptions-syncsums-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `perceptions-syncsums` | `$34B9` |
| `perceptions-syncsums-basic` | `$3697` |
| `perceptions-syncsums-mono` | `$34DC` |
| `perceptions-syncsums-mono-basic` | `$36BA` |
| `perceptions-syncsums-sg6` | `$365D` |
| `perceptions-syncsums-sg6-basic` | `$383B` |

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
