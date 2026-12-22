# The 'Loc.-Addr' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 477 da frente ZX 81 - MC 1000.
A seção da rotina que localiza o endereço
da posição no display file vira quiz:
diante de uma pergunta sobre a rotina,
escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"Potmen"** (série Apprentice Rat). Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de
troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **The 'Loc.-Addr' Subroutine**, seção da
  **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan** e **Frank
  O'Hara** (Melbourne House, **1982**): a
  rotina começa em **0918** (LOC.-ADDR),
  guarda BC em **S-POSN**, ajusta **DF-CC**
  para a posição pedida no display file,
  procura as linhas voltando a partir de
  **VARS** pelo byte **76H** de fim de
  linha e, se a linha está colapsada,
  expande chamando **MAKE-ROOM** (**099E**);
  vem após **PRINT AT** (08F5) e antes de
  **EXPAND TOKENS** (094B);
- o sumário e o corpo da edição conferem:
  a Parte A lista THE 'LOC.-ADDR'
  SUBROUTINE depois de THE 'PRINT AT'
  SUBROUTINE e antes de THE 'EXPAND
  TOKENS' SUBROUTINE, com os endereços
  acima. É material do ZX81/TS1000, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug
`the-loc-addr-subroutine`, título e fonte
livro+ano+parte foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen — livres. Distinto de PRINT AT e
EXPAND TOKENS e das rotinas já
convertidas. Nenhum substituto foi
abandonado por colisão nesta tarefa. A
pasta reservada
`cogitado-potmen-apprentice-rat/` foi
renomeada para `the-loc-addr-subroutine/`
só após confirmar que o destino não
existia.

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
  em ciclo, tiradas da seção: **INICIO?**
  (começa em 0918), **GUARDA?** (guarda BC
  em S-POSN), **AJUSTA?** (ajusta DF-CC),
  **PROCURA?** (procura as linhas voltando
  desde VARS), **FIM?** (byte 76 de fim de
  linha), **EXPANDE?** (linha colapsada
  expande chamando 099E) e **DEPOIS?**
  (vem depois de PRINT AT, 08F5).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (08F5/094B/099E,
  DF-CC/VARS/CH-ADD, S-POSN/E-LINE/D-FILE,
  D-FILE/E-LINE/PROGRM, 7F/00/FF,
  0918/094B/08F5, 094B/099B/0A2A);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de INICIO e PROCURA.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da
  desmontagem da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as 7
  perguntas da rotina, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (início 0918, S-POSN, DF-CC, procura
  desde VARS, byte 76, expansão por 099E,
  depois de 08F5).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-loc-addr-subroutine.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-loc-addr-subroutine.wav` / `.cas` | `the-loc-addr-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-loc-addr-subroutine-mono.wav` / `.cas` | `the-loc-addr-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-loc-addr-subroutine-sg6.wav` / `.cas` | `the-loc-addr-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques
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
| `the-loc-addr-subroutine` | `$3508` |
| `the-loc-addr-subroutine-basic` | `$36E6` |
| `the-loc-addr-subroutine-mono` | `$352B` |
| `the-loc-addr-subroutine-mono-basic` | `$3709` |
| `the-loc-addr-subroutine-sg6` | `$36AC` |
| `the-loc-addr-subroutine-sg6-basic` | `$388A` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da rotina,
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
