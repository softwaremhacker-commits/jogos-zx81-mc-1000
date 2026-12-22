# Quick Tape — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 567 da frente ZX 81 - MC 1000 (placar 2.264 conversões / 2.262 títulos únicos ao abrir a sequência).
A fita rápida do ZX81 vira quiz: diante de uma pergunta sobre a taxa em baud, o tempo para salvar 16K, o que se digita primeiro, a tecla que fecha o hex, para onde vai o código e os endereços de salvar e carregar, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Covemen Apprentice Rat"**. Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Quick Tape**, type-in ZX81 de **K S Beddoe**, revista **Sinclair Programs**, **janeiro/fevereiro de 1983**, **p. 16**: no corpo da edição, é uma rotina em código de máquina que salva e carrega programas de 16K no ZX-81 em menos de um minuto, elevando a taxa da fita para **1500 baud**; para entrar com ela, digita-se primeiro o **hex loader** e o código linha a linha, e a tecla **S** transfere o código para o **REM da linha 1**; apaga-se o loader, o segundo programa começa na linha 10, salva a si mesmo e dá NEW, e a rotina fica acima do RAMTOP; salvar com **RAND USR 32512** e carregar com **RAND USR 32525**;
- o corpo da edição confere: é material do ZX81, não de Spectrum nem de ZX80 (candidatos vizinhos da mesma edição conferidos no corpo e descartados: Rabbit Run é Spectrum 16K; Defenders e Tiddlywink, ZX81, já convertidos).

Anti-duplicado: slug `quick-tape`, título e fonte revista+edição+página (Sinclair Programs, jan/fev 1983, p. 16) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`quicktape` — nenhuma ocorrência como título convertido) e as pastas paralelas da sequência 567 — livres. A pasta reservada `cogitado-covemen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas do artigo: **BAUD?** (1500), **TEMPO?** (16K em menos de 1 MIN), **PRIMEIRO?** (HEXLOAD), **TECLA?** (S fecha o hex), **DESTINO?** (código vai para o REM 1), **SALVAR?** (RAND USR 32512) e **CARREGAR?** (RAND USR 32525).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio artigo (300/600/2400, 2/5/10 MIN, BASIC/REM 1/SAVE, Q/NEW/RUN, RAMTOP/TELA/FITA, 32525/16388/32768, 32512/16389/31744); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original é um utilitário de fita rápida; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas de Quick Tape, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do artigo vêm o tema, o título e os fatos (1500 baud, 16K em menos de um minuto, hex loader primeiro, tecla S, código no REM da linha 1, rotina acima do RAMTOP, salvar 32512, carregar 32525, Sinclair Programs jan/fev 1983, p. 16).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/quick-tape.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `quick-tape.wav` / `.cas` | `quick-tape-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `quick-tape-mono.wav` / `.cas` | `quick-tape-mono-basic.wav` / `.cas` |
| SG6 em blocos | `quick-tape-sg6.wav` / `.cas` | `quick-tape-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `quick-tape` | `$34D3` |
| `quick-tape-basic` | `$36B1` |
| `quick-tape-mono` | `$34F6` |
| `quick-tape-mono-basic` | `$36D4` |
| `quick-tape-sg6` | `$3677` |
| `quick-tape-sg6-basic` | `$3855` |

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
