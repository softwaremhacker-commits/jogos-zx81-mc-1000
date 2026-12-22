# A Program to Help You Debug — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 461 da frente ZX 81 - MC 1000.
O capítulo do programa que ajuda a depurar
código de máquina no ZX81 vira quiz: diante
de uma pergunta sobre caçar erros, o
jogador escolhe, entre quatro cartões, o
termo certo, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Draymen Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Draymen's" — só
conto/fábula clássica e resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **A Program to Help You Debug**, capítulo 9,
  p. 75, de **Mastering Machine Code on
  Your ZX81 or ZX80**, de **Toni Baker**
  (**1981**);
- o corpo da edição confere a mecânica: o
  capítulo apresenta um programa para ajudar
  a depurar código de máquina. É material do
  ZX81, não de Spectrum.

Anti-duplicado: slug `a-program-to-help-you-debug`,
título e fonte livro+ano+capítulo+página
foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen — livres.
Distinto de **Debugging Your Programs**,
**Debugging Your Adventure** e **Micro Mouse
Goes Debugging**, já convertidos, e dos
capítulos já convertidos do mesmo livro
(Stacking and Jumping, Printing Things to
the Screen, A Dictionary of Machine Code,
Scanning the Keyboard, A Touch of Culture,
How to Disassemble the ROM; **Simple
Arithmetic** e **More Places to Store
Machine Code** saíram nesta mesma sequência
461, de outros conversores — o primeiro foi
o substituto inicialmente cogitado aqui e
foi abandonado ao surgir a pasta homônima).
A pasta reservada
`cogitado-draymen-apprentice-rat/` foi
renomeada para `a-program-to-help-you-debug/`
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
  em ciclo, sobre depurar programas: erro
  escondido no programa é um (**BUG**); caçar
  e corrigir os erros é (**DEBUG**); rodar
  para conferir se funciona é (**TESTE**);
  executar uma instrução de cada vez é o
  (**PASSO**); quando algo sai errado houve um
  (**ERRO**); ver o programa escrito na tela é
  a (**LISTA**); e o ponto onde o programa
  para pra olhar é a (**PARADA**).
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
  extras nas perguntas de ERRO e PARADA.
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

- O capítulo original apresenta um programa
  de depuração em código de máquina; virou
  partida solo curta: quiz de 4 cartões sobre
  os 7 termos de depurar programas, com
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do
  capítulo vêm o tema, o título e os termos
  da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-program-to-help-you-debug.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-program-to-help-you-debug.wav` / `.cas` | `a-program-to-help-you-debug-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-program-to-help-you-debug-mono.wav` / `.cas` | `a-program-to-help-you-debug-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-program-to-help-you-debug-sg6.wav` / `.cas` | `a-program-to-help-you-debug-sg6-basic.wav` / `.cas` |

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
| `a-program-to-help-you-debug` | `$3235` |
| `a-program-to-help-you-debug-basic` | `$3413` |
| `a-program-to-help-you-debug-mono` | `$3258` |
| `a-program-to-help-you-debug-mono-basic` | `$3436` |
| `a-program-to-help-you-debug-sg6` | `$33D9` |
| `a-program-to-help-you-debug-sg6-basic` | `$35B7` |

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
