# The 'Fetch Two Numbers' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 534 da frente ZX 81 - MC 1000.
A sub-rotina que tira dois números da pilha da calculadora e os põe nos registradores, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, quantos números busca, para onde HL e DE apontam, quem a chama, onde fica o sinal do resultado e quantos bytes tem cada número, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Umpquamen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Fetch Two Numbers' Subroutine**, seção da **Parte B (0F55H–1DFFH)**, **pp. 37–38**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **FETCH-TWO** em **16F7** é chamada por ADDITION, MULTIPLICATION e DIVISION para tirar dois números da pilha da calculadora e pô-los nos registradores, inclusive os de troca; **HL** aponta o primeiro byte do primeiro número e **DE** o primeiro byte do segundo; vindo de multiplicação ou divisão, o sinal do resultado fica guardado no segundo byte do primeiro número; cada número tem 5 bytes;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-fetch-two-numbers-subroutine`, título e fonte livro+ano+parte+página+seção (FETCH-TWO, início 16F7, Parte B, pp. 37–38) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`fetch-two`, `fetchtwo`, `fetch two`, `16f7` — zero ocorrências) e as pastas paralelas da sequência 534 — livres. Um primeiro substituto cogitado, a seção PREP-ADD (16D8), foi abandonado ao surgir pasta com o mesmo slug de um conversor paralelo da mesma sequência, e este substituto foi escolhido em seu lugar. A pasta reservada `cogitado-umpquamen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 16F7), **BUSCA NUMEROS?** (busca 2 números), **HL APONTA?** (HL aponta o número 1), **DE APONTA?** (DE aponta o número 2), **CHAMADA POR?** (chamada pela adição), **SINAL ONDE?** (o sinal fica no byte 2) e **CADA NUM BYTES?** (cada número tem 5 bytes).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (16D8/171A/16EC, 1/5/10, NUM 2/ULTIMO/TOPO, NUM 1/ULTIMO/BASE, PRINT/LEITURA/TECLADO, BYTE 1/BYTE 5/REG A, 2/4/8); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Fetch Two Numbers' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 16F7, busca 2 números, HL aponta o primeiro, DE aponta o segundo, chamada pela adição — também por multiplicação e divisão —, sinal do resultado no byte 2, cada número com 5 bytes, Parte B pp. 37–38). Nos cartões, primeiro/segundo número aparecem como NUM 1/NUM 2 por largura do cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-fetch-two-numbers-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-fetch-two-numbers-subroutine.wav` / `.cas` | `the-fetch-two-numbers-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-fetch-two-numbers-subroutine-mono.wav` / `.cas` | `the-fetch-two-numbers-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-fetch-two-numbers-subroutine-sg6.wav` / `.cas` | `the-fetch-two-numbers-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-fetch-two-numbers-subroutine` | `$34A6` |
| `the-fetch-two-numbers-subroutine-basic` | `$3684` |
| `the-fetch-two-numbers-subroutine-mono` | `$34C9` |
| `the-fetch-two-numbers-subroutine-mono-basic` | `$36A7` |
| `the-fetch-two-numbers-subroutine-sg6` | `$364A` |
| `the-fetch-two-numbers-subroutine-sg6-basic` | `$3828` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da seção, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
