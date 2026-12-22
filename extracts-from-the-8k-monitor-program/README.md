# Extracts from the 8K Monitor Program — ZX81/TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 467 da frente ZX 81 - MC 1000.
O apêndice com trechos do monitor de 8K
do ZX81 vira quiz: diante de uma pergunta
sobre o que a rotina faz, escolhe-se,
entre quatro cartões, a rotina certa,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Lamplighters Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas — só conto/fábula clássica
e resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81/TS1000
confirmado ainda não convertido:

- **Extracts from the 8K Monitor Program**,
  apêndice i de **Understanding Your ZX81
  ROM**, de **Ian Logan** (Melbourne House,
  **1981**);
- o sumário e o corpo da edição conferem:
  o apêndice i é "Extracts from the 8K
  Monitor Program" e traz as rotinas SAVE,
  LOAD, de varredura do teclado e de
  decodificação do teclado do monitor de 8K.
  É material do ZX81, não de Spectrum.

Substituto abandonado por colisão:
**An Examination of the 8K Monitor Program**
(capítulo 6 do mesmo livro) foi descartado
porque outro conversor da sequência 467 já
havia criado essa pasta em paralelo.

Anti-duplicado: slug
`extracts-from-the-8k-monitor-program`,
título e fonte livro+ano+apêndice foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 467 —
livres. Distinto dos capítulos e apêndices
do livro já convertidos nas sequências
465 a 467. A pasta reservada
`cogitado-lamplighters-apprentice-rat/`
foi renomeada para
`extracts-from-the-8k-monitor-program/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 rotinas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre as rotinas do apêndice:
  **SAVE** grava o programa na fita; **LOAD**
  lê o programa da fita; **SCAN** varre o
  teclado; **DECODE** decifra a tecla premida;
  **NOME** vem na fita antes do programa;
  **PAUSA** é a espera de 5 s antes do SAVE;
  e **INVERSA** é a última letra do nome.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com as rotinas embaralhadas e
  distratores vizinhos no tema (RST, TELA,
  BASIC, SLOW, EDITOR, USR, ROM, RAM);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra a rotina certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de PAUSA e INVERSA.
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

- O apêndice original lista trechos das
  rotinas do monitor de 8K do ZX81; virou
  partida solo curta: quiz de 4 cartões sobre
  7 dessas rotinas e detalhes, com
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do
  apêndice vêm o tema, o título e as rotinas
  da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/extracts-from-the-8k-monitor-program.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `extracts-from-the-8k-monitor-program.wav` / `.cas` | `extracts-from-the-8k-monitor-program-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `extracts-from-the-8k-monitor-program-mono.wav` / `.cas` | `extracts-from-the-8k-monitor-program-mono-basic.wav` / `.cas` |
| SG6 em blocos | `extracts-from-the-8k-monitor-program-sg6.wav` / `.cas` | `extracts-from-the-8k-monitor-program-sg6-basic.wav` / `.cas` |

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
| `extracts-from-the-8k-monitor-program` | `$31FA` |
| `extracts-from-the-8k-monitor-program-basic` | `$33D8` |
| `extracts-from-the-8k-monitor-program-mono` | `$321D` |
| `extracts-from-the-8k-monitor-program-mono-basic` | `$33FB` |
| `extracts-from-the-8k-monitor-program-sg6` | `$339E` |
| `extracts-from-the-8k-monitor-program-sg6-basic` | `$357C` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula a
  rotina certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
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
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
