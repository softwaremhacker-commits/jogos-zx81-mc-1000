# The 'Print a Character' Restart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 468 da frente ZX 81 - MC 1000.
A seção do restart de impressão da ROM do
ZX81 vira quiz: diante de uma pergunta sobre
o restart, escolhe-se, entre quatro cartões,
a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Coalmen Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Print a Character' Restart**, seção
  da listagem (pp. 2–27) da **Parte A
  (0000H–0F54H)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de
  **Ian Logan** (Melbourne House, **1982**;
  a Parte B é com Frank O'Hara): o restart
  em 0010 imprime o caractere cujo código
  está no registrador A; código zero é
  espaço e salta para PRINT-SP (07F5),
  código não-zero salta para PRINT-CH
  (07F1), e o byte livre após os dois
  saltos vale FF;
- o sumário e o corpo da edição conferem:
  a Parte A cobre 0000H–0F54H da ROM de 8K
  do ZX81/TS1000, com a listagem nas
  pp. 2–27 e a seção do restart logo no
  início, após "The 'Start'" e "The 'Error'
  Restart". É material do ZX81/TS1000, não
  de Spectrum nem de ZX80.

Anti-duplicado: slug
`the-print-a-character-restart`, título e
fonte livro+ano+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen e as pastas criadas em paralelo
na sequência 468 — livres. Distinto de
**Print At**, **The Print Statement** e
**Printing Things to the Screen**, já
convertidos de outras fontes/páginas.
Nenhum substituto foi abandonado por
colisão nesta tarefa. A pasta reservada
`cogitado-coalmen-apprentice-rat/` foi
renomeada para
`the-print-a-character-restart/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas da seção: **ENDERECO**
  (o restart PRINT-A fica em 0010),
  **REGISTR.** (o código do caractere vai no
  registrador A), **ZERO E** (código zero
  significa espaço), **PRINT-CH** (não-zero
  salta para 07F1), **PRINT-SP** (zero salta
  para 07F5), **LIVRE** (o byte livre após os
  saltos vale FF) e **ANO** (a Parte A da
  desmontagem é de 1982).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (0008/0018/0028,
  B/HL/F, ENTER/TOKEN/ERRO, 07BD, 1981/
  1983/1980); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida, e
  a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de PRINT-CH e
  PRINT-SP. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é comentário impresso de
  desmontagem da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as
  7 perguntas da seção, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (0010, registrador A, zero = espaço,
  PRINT-CH 07F1, PRINT-SP 07F5, byte FF,
  1982).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-print-a-character-restart.c`) gera
três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-print-a-character-restart.wav` / `.cas` | `the-print-a-character-restart-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-print-a-character-restart-mono.wav` / `.cas` | `the-print-a-character-restart-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-print-a-character-restart-sg6.wav` / `.cas` | `the-print-a-character-restart-sg6-basic.wav` / `.cas` |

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
| `the-print-a-character-restart` | `$3570` |
| `the-print-a-character-restart-basic` | `$374E` |
| `the-print-a-character-restart-mono` | `$3593` |
| `the-print-a-character-restart-mono-basic` | `$3771` |
| `the-print-a-character-restart-sg6` | `$3714` |
| `the-print-a-character-restart-sg6-basic` | `$38F2` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da seção,
  cartões distintos e resposta única, move
  o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além
  de Q inerte, pausa, cota 10 e derrota por
  erros:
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
