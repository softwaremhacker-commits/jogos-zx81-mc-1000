# The 'NMI' Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 470 da frente ZX 81 - MC 1000.
A seção da rotina NMI da ROM do ZX81 vira
quiz: diante de uma pergunta sobre a
rotina, escolhe-se, entre quatro cartões,
a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Sandmen Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'NMI' Routine**, seção da listagem
  da **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan** (Melbourne
  House, **1982**; a Parte B é com Frank
  O'Hara): a rotina em 0066 é chamada na
  interrupção NM do modo SLOW; troca AF com
  AF', incrementa A, sinal negativo salta
  ao NMI-RET e zero salta ao NMI-CONT em
  006F;
- o sumário e o corpo da edição conferem:
  a Parte A cobre 0000H–0F54H da ROM de 8K
  do ZX81/TS1000, e a seção da rotina NMI
  fica entre "The 'Error-2' Routine" e "The
  Prepare for 'Slow' Display Routine". É
  material do ZX81/TS1000, não de Spectrum
  nem de ZX80.

Anti-duplicado: slug `the-nmi-routine`,
título e fonte livro+ano+seção foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 470 —
livres. Distinto das rotinas de teclado,
SAVE e LOAD já convertidas de outras
seções/fontes. Nenhum substituto foi
abandonado por colisão nesta tarefa. A
pasta reservada
`cogitado-sandmen-apprentice-rat/` foi
renomeada para `the-nmi-routine/` só após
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
  (a rotina NMI fica em 0066), **MODO** (é
  chamada na interrupção do modo SLOW),
  **PRIMEIRA** (a primeira instrução é a
  troca EX AF), **INC** (depois incrementa
  A), **NMI-RET** (sinal negativo salta ao
  retorno), **NMI-CONT** (zero salta ao
  NMI-CONT em 006F) e **ANO** (a Parte A da
  desmontagem é de 1982).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (0038/0056/006F,
  FAST/PAUSE/LOAD, PUSH HL/HALT/RET,
  B/HL/C, CONT/START/FAST, 006D/007E/0207,
  1981/1983/1980); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida, e
  a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de NMI-RET e
  NMI-CONT. **Cota:** 6 acertos (padrão) ou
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
  (0066, modo SLOW, EX AF, INC A, NMI-RET,
  NMI-CONT 006F, 1982).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-nmi-routine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-nmi-routine.wav` / `.cas` | `the-nmi-routine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-nmi-routine-mono.wav` / `.cas` | `the-nmi-routine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-nmi-routine-sg6.wav` / `.cas` | `the-nmi-routine-sg6-basic.wav` / `.cas` |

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
| `the-nmi-routine` | `$3579` |
| `the-nmi-routine-basic` | `$3757` |
| `the-nmi-routine-mono` | `$359C` |
| `the-nmi-routine-mono-basic` | `$377A` |
| `the-nmi-routine-sg6` | `$371D` |
| `the-nmi-routine-sg6-basic` | `$38FB` |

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
