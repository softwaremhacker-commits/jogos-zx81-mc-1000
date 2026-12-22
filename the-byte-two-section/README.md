# The 'Byte-Two' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 545 da frente ZX 81 - MC 1000.
O trecho que imprime o dígito da unidade do
expoente no formato E, dentro de E-NEEDED e
de PRINT-FP, na Parte B da desmontagem da ROM
do ZX81, vira quiz: diante de uma pergunta
sobre o endereço de início, com que rotina
imprime, que dígito sai, como o carrega, o
que vem depois, quando pula a dezena e de
onde vem, escolhe-se, entre quatro cartões,
a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"Pacificcitymen Apprentice Rat"** (série
Apprentice Rat). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — sem jogo ZX81 localizado com esse
título. Pela regra de troca da frente, ele
foi substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Byte-Two' Section**, rótulo
  **BYTE-TWO** em **16AD**, dentro de
  **E-NEEDED** (1682) e de **PRINT-FP**
  (início 15DB), **p. 35** da **Parte B
  (0F55H–1DFFH)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de
  **Ian Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): no corpo da edição, após
  OUT-SIGN (169A) imprimir o sinal do
  expoente, o laço TEN-MORE (169E) separa
  dezena e unidade; se a dezena é zero,
  salta-se com JR Z para BYTE-TWO, que faz
  **LD A,C** e **CALL 07EB,OUT-CODE** para
  imprimir o dígito da unidade, e **RET**;
- o corpo da edição confere: é material do
  ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-byte-two-section`,
título e fonte livro+ano+parte+página+seção
(BYTE-TWO, início 16AD, Parte B,
E-NEEDED/PRINT-FP p. 35) foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen (`byte-two`, `bytetwo` — nenhuma
ocorrência como título convertido; só menção
como fato dentro das seções E-NEEDED e
PLUS-SIGN já convertidas) e as pastas
paralelas da sequência 545 — livres. O
primeiro substituto cogitado, OUT-SIGN,
colidiu com pasta de conversor paralelo da
mesma sequência e foi abandonado, conforme a
regra. A pasta reservada
`cogitado-pacificcitymen-apprentice-rat/` foi
renomeada para o slug final só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil), **B** alterna a cota (6 ou
  10 acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas da seção: **INICIO?**
  (começa em 16AD), **IMPRIME?** (com OUTCODE),
  **DIGITO?** (a UNIDADE), **CARREGA?**
  (LD A,C), **DEPOIS?** (RET), **PULA?** (pula
  a dezena se ZERO) e **ANTES?** (vem de
  TENMORE).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** em
  2×2, com a resposta embaralhada e distratores
  vizinhos da própria seção (169A/169E/16C2,
  RST0010/OUTNEXT/PRINTA, DEZENA/SINAL/PONTO,
  LD C,A/LD A,B/LD B,A, JR/JP/CALL, UM/DEZ/
  SINAL, OUTSIGN/PRINTFP/ENEEDED); **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante e 10 por acerto da sequência.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é
  inerte no teclado, pois é o "baixo" do
  joystick 1.
- O placar mostra pontos, acertos/cota e
  vidas; a linha de informação mostra rodada,
  tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da
  desmontagem da ROM; virou partida solo curta:
  quiz de 4 cartões sobre as 7 perguntas da
  seção The 'Byte-Two' Section, com distratores
  vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o
  tema, o título e os fatos (início 16AD,
  CALL 07EB,OUT-CODE, dígito da unidade,
  LD A,C, RET, pulo da dezena zero, vinda de
  TEN-MORE, Parte B, p. 35). Nos cartões,
  OUT-CODE, TEN-MORE, OUT-SIGN, PRINT-FP e
  E-NEEDED aparecem como OUTCODE, TENMORE,
  OUTSIGN, PRINTFP e ENEEDED por largura do
  cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-byte-two-section.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-byte-two-section.wav` / `.cas` | `the-byte-two-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-byte-two-section-mono.wav` / `.cas` | `the-byte-two-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-byte-two-section-sg6.wav` / `.cas` | `the-byte-two-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e
destaques vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com
  o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `the-byte-two-section` | `$34F2` |
| `the-byte-two-section-basic` | `$36D0` |
| `the-byte-two-section-mono` | `$3515` |
| `the-byte-two-section-mono-basic` | `$36F3` |
| `the-byte-two-section-sg6` | `$3696` |
| `the-byte-two-section-sg6-basic` | `$3874` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória, confere
  a resposta certa da seção, cartões distintos
  e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar
  vai em blocos. O EMU1000 não renderiza SG6;
  para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
