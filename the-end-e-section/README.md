# The 'End-E' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 532 da frente ZX 81 - MC 1000.
A saída da sub-rotina que converte xEm em x*10**m, dentro de E Format To Floating-Point na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o que se apaga, o código do delete, o que sobra na pilha, com o que se fecha a calculadora, como se sai e de onde se vem, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Olallieberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'End-E' Section**, seção da **Parte B (0F55H–1DFFH)**, **p. 30**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **END-E** em **1587**, saída da sub-rotina **E Format To Floating-Point** (e-to-fp, 155A, offset 38) — vindo de **E-YET** (1560) pelo jump-true quando p-1 fica negativo (p esgotado), o **delete** (**+02**) apaga o p-1 e sobra **x*10**m** como "last value", o **end-calc** (**+34**) fecha a calculadora e o **RET** sai da sub-rotina;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-end-e-section`, título e fonte livro+ano+parte+página+seção (END-E, início 1587, Parte B p. 30) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theendesection`, `end-e`, `ende` — só defensores/Defender, outro jogo) e as pastas paralelas da sequência 532 — livres. O endereço 1587 só aparecia citado como ponto final dentro da conversão vizinha da sequência 531 (The 'E Format To Floating-Point' Subroutine), sem título próprio. A pasta reservada `cogitado-olallieberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1587), **APAGA?** (apaga com delete), **CODIGO?** (o delete é +02), **SOBRA?** (sobra x*10**m na pilha), **FECHA?** (fecha com end-calc), **SAI?** (sai com RET) e **VEM DE?** (vem de E-YET).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1560/157D/158A, EXCHANG/DUPLICA/GET-MEM, +01/+34/+27, X,M/P-1/X+P, DELETE/JUMP/ABS, JR/CALL/RST 28, E-ONE/E-DIV/E-EXC); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'End-E' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1587, delete +02 apaga o p-1, sobra x*10**m, end-calc +34 fecha, RET sai, vem de E-YET 1560, Parte B p. 30).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-end-e-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-end-e-section.wav` / `.cas` | `the-end-e-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-end-e-section-mono.wav` / `.cas` | `the-end-e-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-end-e-section-sg6.wav` / `.cas` | `the-end-e-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-end-e-section` | `$34C3` |
| `the-end-e-section-basic` | `$36A1` |
| `the-end-e-section-mono` | `$34E6` |
| `the-end-e-section-mono-basic` | `$36C4` |
| `the-end-e-section-sg6` | `$3667` |
| `the-end-e-section-sg6-basic` | `$3845` |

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
