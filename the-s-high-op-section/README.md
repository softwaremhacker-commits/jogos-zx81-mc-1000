# The 'S-HIGH-OP' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 589 da frente ZX 81 - MC 1000.
O trecho da rotina SCANNING da ROM do ZX81 que ajusta os
códigos dos operadores altos vira quiz: diante de uma
pergunta sobre o endereço de início, de onde se vem, como
a faixa 16–18 é remapeada, para onde se salta se menor
que 3, o que se subtrai depois, como a faixa C2–C7 é
remapeada e em que parte do livro a seção fica,
escolhe-se, entre quatro cartões, a resposta certa, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Loranemen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **The 'S-HIGH-OP' Section**, rótulo **S-HIGH-OP** em
  **10A7**, dentro da rotina **SCANNING**, **Parte B
  (0F55H–1DFFH)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan**
  e **Frank O'Hara** (Melbourne House, **1982**): no corpo
  da edição, S-OPERTR (1098) subtrai 16 do código do
  operador e salta com o carry limpo para S-HIGH-OP;
  `CP +03` deixa a faixa original 16–18 como 00–02 e
  salta para S-END-OP; senão `SUB +C2`, testa fora da
  faixa saltando para S-LOOP, `CP +06` testa o limite
  superior e `ADD +03` deixa a faixa original C2–C7 como
  03–08, antes de S-END-OP somar o deslocamento C3;
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-s-high-op-section`, título e
fonte livro+ano+parte+seção (S-HIGH-OP, início 10A7,
Parte B, rotina SCANNING) foram conferidos nos
3 catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`s-high-op`, `shighop`, `the-s-high-op` — nenhuma
ocorrência) e as pastas paralelas das sequências 589 e
590 — livres. A pasta reservada
`cogitado-loranemen-apprentice-rat/` foi renomeada
para o slug final logo ao decidir o substituto, como
reserva imediata, e as pastas de `sequencia-589/` e
`sequencia-590/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  com as 7 perguntas e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo,
  tiradas da seção: **INICIO?** (começa em 10A7),
  **VEM DE QUAL?** (vem de S-OPERTR, cartão `S-OPERT`),
  **FAIXA 16-18 VIRA?** (vira 00-02), **SE MENOR 3 SALTA
  P/?** (salta para S-END-OP, cartão `S-ENDOP`),
  **DEPOIS SUBTRAI?** (subtrai C2), **FAIXA C2-C7 VIRA?**
  (vira 03-08) e **NO LIVRO PARTE?** (Parte B, cartão
  `PT-B`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (1098/10BC/1088, S-LOOP/S-CONT-3/S-RND, 03-08/09-0C/
  C3-CF, S-LOOP/S-TIGHTER/GET-CH, 16/03/C3, 00-02/09-0C/
  C3-CF, Parte A/apêndice/índice); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida, e a mensagem
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas SALTA e
  C2-C7). **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T17 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem
  da ROM; virou partida solo curta: quiz de 4 cartões sobre
  as 7 perguntas da seção The 'S-HIGH-OP' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 10A7, vinda de S-OPERTR, 16–18 virando
  00–02, salto para S-END-OP se menor que 3, subtração de
  C2, C2–C7 virando 03–08, Parte B do livro). Os cartões
  abreviam S-OPERTR, S-CONT-3, S-END-OP, S-TIGHTER e
  Parte A/B, para caberem na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-s-high-op-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-s-high-op-section.wav` / `.cas` | `the-s-high-op-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-s-high-op-section-mono.wav` / `.cas` | `the-s-high-op-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-s-high-op-section-sg6.wav` / `.cas` | `the-s-high-op-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-s-high-op-section` | `$34F5` |
| `the-s-high-op-section-basic` | `$36D3` |
| `the-s-high-op-section-mono` | `$3518` |
| `the-s-high-op-section-mono-basic` | `$36F6` |
| `the-s-high-op-section-sg6` | `$3699` |
| `the-s-high-op-section-sg6-basic` | `$3877` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa da seção,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
