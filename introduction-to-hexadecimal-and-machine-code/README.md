# Introduction to Hexadecimal and Machine Code — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 462 da frente ZX 81 - MC 1000.
O capítulo que ensina a contar em
dezesseis vira quiz: diante de uma
pergunta sobre hexadecimal e código de
máquina, o jogador escolhe, entre quatro
cartões, o termo certo, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Wharfingers Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas, nem com a grafia
"Wharfinger's" — só conto/fábula clássica
e resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Introduction to Hexadecimal and
  Machine Code**, capítulo 2, p. 11, de
  **Mastering Machine Code on Your ZX81
  or ZX80**, de **Toni Baker** (**1981**);
- o sumário da edição confirma o capítulo
  na p. 11 ("Computers count in sixteens,
  not tens"), logo após "An Introduction"
  (p. 9) e antes de "Simple Arithmetic"
  (p. 17). É material do ZX81, não
  de Spectrum.

Anti-duplicado: slug
`introduction-to-hexadecimal-and-machine-code`,
título e fonte livro+ano+capítulo+página
foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen — livres.
Candidatos descartados: **Graphics Games**
(capítulo 14 do mesmo livro — outro
conversor da sequência 462 ocupou o slug
primeiro, e o substituto foi abandonado),
**The Arithmetic Subroutines** (capítulo 17
— também ocupado na sequência 462),
**Peeking and Poking** (título já
convertido, de outra fonte) e os capítulos
do mesmo livro já convertidos. A pasta
reservada
`cogitado-wharfingers-apprentice-rat/`
foi renomeada para
`introduction-to-hexadecimal-and-machine-code/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com os
  7 termos e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre hexadecimal e código de
  máquina: a base dezesseis (**HEXA**);
  oito bits formam um (**BYTE**); a menor
  unidade de dado (**BIT**); quatro bits
  formam um (**NIBBLE**); o código da
  instrução (**OPCODE**); o código que o
  processador executa (**MAQUINA**); e a
  base dos dígitos A–F (**BASE16**).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com os termos embaralhados e
  distratores vizinhos no tema; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o termo certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de OPCODE e BASE16.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original introduz o
  hexadecimal e o código de máquina;
  virou partida solo curta: quiz de
  4 cartões sobre os 7 termos do tema,
  com distratores, níveis, tempo, vidas,
  cota, pontos e bônus do padrão da frente.
  Do capítulo vêm o tema, o título e os
  termos da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/introduction-to-hexadecimal-and-machine-code.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `introduction-to-hexadecimal-and-machine-code.wav` / `.cas` | `introduction-to-hexadecimal-and-machine-code-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `introduction-to-hexadecimal-and-machine-code-mono.wav` / `.cas` | `introduction-to-hexadecimal-and-machine-code-mono-basic.wav` / `.cas` |
| SG6 em blocos | `introduction-to-hexadecimal-and-machine-code-sg6.wav` / `.cas` | `introduction-to-hexadecimal-and-machine-code-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `introduction-to-hexadecimal-and-machine-code` | `$31FC` |
| `introduction-to-hexadecimal-and-machine-code-basic` | `$33DA` |
| `introduction-to-hexadecimal-and-machine-code-mono` | `$321F` |
| `introduction-to-hexadecimal-and-machine-code-mono-basic` | `$33FD` |
| `introduction-to-hexadecimal-and-machine-code-sg6` | `$33A0` |
| `introduction-to-hexadecimal-and-machine-code-sg6-basic` | `$357E` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o termo
  certo, confere distratores distintos e na
  faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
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
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
