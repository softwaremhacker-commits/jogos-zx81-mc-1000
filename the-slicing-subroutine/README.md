# The 'Slicing' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 525 da frente ZX 81 - MC 1000.
A rotina que fatia a string atual na Parte B da desmontagem da ROM do ZX81 vira quiz: diante de uma pergunta sobre o endereço de início, de que é a fatia, o salto da fatia vazia, o teste do token TO, o segundo parâmetro, a fatia negativa e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Melonmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Slicing' Subroutine**, rotina da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **SLICING** em **1263** fatia a string atual, cujos parâmetros vêm no topo da pilha da calculadora; a fatia vazia `( )` salta para **SL-STORE** (12BE); o token TO é testado com **CP DF**; o segundo parâmetro é avaliado em **SL-SECOND** (1292); fatia negativa vira string nula;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-slicing-subroutine`, título e fonte livro+ano+parte+rotina (SLICING, início 1263) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theslicingsubroutine`, `slicing`, `sl-second`, `sl-define`, `sl-store`) e as pastas paralelas da sequência 525 — livres (menções a SLICING em READMEs de outras rotinas são só referência cruzada, sem conversão da rotina). A pasta reservada `cogitado-melonmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da rotina: **INICIO?** (começa em 1263), **FATIA DE?** (a fatia é de STRING), **VAZIO ()?** (a fatia vazia salta para 12BE), **TO?** (o token TO é CP DF), **SEGUNDO?** (o segundo parâmetro é avaliado em 1292), **NEGATIVA?** (fatia negativa vira NULA) e **PARTE?** (a rotina é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria rotina (1259/12C3/11E9, NUMERO/MATRIZ/VETOR, 1263/1292/12A5, CP 11/CP 10/CP 1A, 12A5/12BE/128B, ERRO C/REPORT3/CHEIA, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A rotina original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da rotina The 'Slicing' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da rotina vêm o tema, o título e os fatos (início 1263, fatia de STRING, vazio salta 12BE, TO CP DF, segundo parâmetro 1292, negativa NULA, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-slicing-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-slicing-subroutine.wav` / `.cas` | `the-slicing-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-slicing-subroutine-mono.wav` / `.cas` | `the-slicing-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-slicing-subroutine-sg6.wav` / `.cas` | `the-slicing-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-slicing-subroutine` | `$3494` |
| `the-slicing-subroutine-basic` | `$3672` |
| `the-slicing-subroutine-mono` | `$34B7` |
| `the-slicing-subroutine-mono-basic` | `$3695` |
| `the-slicing-subroutine-sg6` | `$3638` |
| `the-slicing-subroutine-sg6-basic` | `$3816` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da rotina, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
