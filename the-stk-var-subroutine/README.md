# The 'Stk-Var' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 489 da frente ZX 81 - MC 1000.
A subrotina STK-VAR da ROM do
ZX81 vira quiz: diante de
uma pergunta sobre a rotina,
escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Bookingmen Apprentice and the Rat"**
(série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **The 'Stk-Var' Subroutine**,
  seção da **Parte B (0F55H–1DFFH)** de
  **The Complete Timex TS1000/Sinclair
  ZX81 ROM Disassembly**, de **Ian
  Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): **STK-VAR** fica em
  **11A7**; acha os parâmetros de uma
  string simples na área de variáveis
  ou o endereço-base de um elemento de
  matriz numérica, e chamada de **DIM**
  só confere a sintaxe. A string
  simples passa os parâmetros via
  **STK-STORE** (**12C3**), a fatia
  (slice) é avaliada por **SLICING**
  (**1263**), subscrito fora da faixa
  cai em **REPORT-3** (**1231**), cada
  elemento numérico tem **5 bytes** e o
  contador de elementos multiplica em
  **HL=HL\*DE** (**1305**);
- o sumário e o corpo da edição
  conferem: a Parte B traz THE
  'STK-VAR' SUBROUTINE entre as
  rotinas de avaliação de expressão, e
  o corpo traz a rotina em 11A7 com os
  fatos acima.
  É material do ZX81/TS1000, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug
`the-stk-var-subroutine`, título e
fonte livro+ano+parte foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 489 —
livres. A pasta reservada
`cogitado-bookingmen-apprentice-rat/` foi
renomeada para
`the-stk-var-subroutine/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem
foi copiada: a mecânica foi recriada a
partir do título e da descrição
pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível
  (fácil/normal/difícil), **B** alterna
  a cota (6 ou 10 acertos), **H** abre
  a ajuda com as 7 perguntas e
  **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7
  perguntas**, em ciclo, tiradas da
  rotina: **ONDE?** (STK-VAR em 11A7),
  **BYTES?** (elemento numérico tem 5
  bytes), **PILHA?** (string simples
  chama em 12C3, STK-STORE), **FATIA?**
  (fatia avaliada em 1263, SLICING),
  **ERRO?** (subscrito fora: REPORT-3
  em 1231), **MULT?** (HL=HL\*DE em
  1305) e **DIM?** (de DIM só confere
  a sintaxe).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos da própria rotina
  (11BF/1263/12C3, 3/2/6,
  1263/11A7/1305, 125A/1259/11A7,
  1223/1233/128B, 12FF/12DD/1233,
  VALOR/PILHA/FATIA);
  **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de BYTES e MULT. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta,
  **R** recomeça, **T** volta ao
  título. **Q** é inerte no teclado,
  pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota
  e vidas; a linha de informação mostra
  rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de
  referência da desmontagem da ROM;
  virou partida solo curta: quiz de 4
  cartões sobre as 7 perguntas da
  rotina, com distratores vizinhos,
  níveis, tempo, vidas, cota, pontos e
  bônus do padrão da frente. Da seção
  vêm o tema, o título e os fatos
  (11A7, 5 bytes por elemento,
  STK-STORE em 12C3, SLICING em 1263,
  REPORT-3 em 1231, HL=HL\*DE em 1305
  e DIM só conferindo a sintaxe).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-stk-var-subroutine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-stk-var-subroutine.wav` / `.cas` | `the-stk-var-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-stk-var-subroutine-mono.wav` / `.cas` | `the-stk-var-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-stk-var-subroutine-sg6.wav` / `.cas` | `the-stk-var-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos
e destaques vermelhos. Na RG6,
desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto
  Freeway, `-Cz--audio -Cz--fast`;
  modo de jogo (gaming mode) e IRQ
  própria.
- Matriz de teclado direta via
  AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas
  alteradas (pergunta, cartões,
  placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido
  no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-stk-var-subroutine` | `$34C2` |
| `the-stk-var-subroutine-basic` | `$36A0` |
| `the-stk-var-subroutine-mono` | `$34E5` |
| `the-stk-var-subroutine-mono-basic` | `$36C3` |
| `the-stk-var-subroutine-sg6` | `$3666` |
| `the-stk-var-subroutine-sg6-basic` | `$3844` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`,
  `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem
  pokes, com piloto que lê a pergunta
  da memória, confere a resposta certa
  da rotina, cartões distintos e
  resposta única, move o cursor 2×2
  nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra
    preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e
  desenho em simulação Z80; não prova
  carga de fita, som, teclado/joystick
  físicos nem temporização em hardware
  real.
- A SG6 é tela cheia em blocos: não
  mistura texto e blocos célula a
  célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa
  versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em
  hardware real pode ser necessário
  recompilar sem essa opção.
- Pasta completa com 40 itens.
