# How to Disassemble the ROM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 459 da frente ZX 81 - MC 1000.
Desmontar a ROM do ZX81 passo a passo:
diante da descrição de um passo, o jogador
escolhe, entre quatro cartões, o número
certo dele na sequência, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Hostlers Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Hostler's" — só
conto/fábula clássica e resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **How to Disassemble the ROM**, capítulo
  **16**, página **143**, de **Mastering
  Machine Code on Your ZX81 or ZX80**, de
  **Toni Baker** (**1981**);
- o corpo da edição confere: o sumário traz
  o capítulo 16, "How to Disassemble the
  ROM", p. 143, entre "Draughts Part Three"
  e "The Arithmetic Subroutines". É material
  do ZX81 (e ZX80), não de Spectrum.

Anti-duplicado: slug `how-to-disassemble-the-rom`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. Distinto de **1K
Disassembler** (ZX Computing, 1982, já
convertido de outra fonte). A pasta reservada
`cogitado-hostlers-apprentice-rat/` foi
renomeada para `how-to-disassemble-the-rom/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com a lista dos
  7 passos e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, descrevendo um passo: ler o byte
  (**1**); achar o opcode (**2**); ver os
  operandos (**3**); traduzir para mnemônico
  (**4**); calcular o endereço alvo (**5**);
  anotar tudo (**6**); e seguir o fluxo (**7**).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e
  distratores vizinhos na sequência; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o número certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nos passos 5 (endereço) e 7 (fluxo).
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

- O capítulo original é texto técnico do
  livro; virou partida solo curta: quiz de
  4 cartões sobre os 7 passos de desmontar a
  ROM e a ordem deles, com distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Do capítulo vêm o tema
  e o título; os 7 passos são a decomposição
  declarada do trabalho de desmontagem.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/how-to-disassemble-the-rom.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `how-to-disassemble-the-rom.wav` / `.cas` | `how-to-disassemble-the-rom-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `how-to-disassemble-the-rom-mono.wav` / `.cas` | `how-to-disassemble-the-rom-mono-basic.wav` / `.cas` |
| SG6 em blocos | `how-to-disassemble-the-rom-sg6.wav` / `.cas` | `how-to-disassemble-the-rom-sg6-basic.wav` / `.cas` |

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
| `how-to-disassemble-the-rom` | `$3252` |
| `how-to-disassemble-the-rom-basic` | `$3430` |
| `how-to-disassemble-the-rom-mono` | `$3275` |
| `how-to-disassemble-the-rom-mono-basic` | `$3453` |
| `how-to-disassemble-the-rom-sg6` | `$33F6` |
| `how-to-disassemble-the-rom-sg6-basic` | `$35D4` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o número
  certo do passo, confere distratores distintos
  e na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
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
