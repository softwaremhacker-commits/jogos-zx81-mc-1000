# The ZX81 for those that understand BASIC — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 455 da frente ZX 81 - MC 1000.
O apêndice para quem já sabe BASIC do manual
do ZX81: diante de uma listagem curta, o
jogador escolhe o valor que o ZX81 daria —
com as diferenças dele — entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Ploughmen Apprentice and the Rat”** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The ZX81 for those that understand
  BASIC**, apêndice **C**, página **191**, de
  **ZX81 BASIC Programming**, de **Steven
  Vickers** (Sinclair Research, 2ª edição,
  **1981**);
- é o apêndice para quem já sabe BASIC: as
  diferenças do ZX81 — `DIM A(5)` tem 5
  elementos (começa em 1), `**` é potência,
  `LEN` conta o texto, `CODE "A"` vale 38 no
  conjunto próprio, `ABS` tira o sinal e
  `NOT 0` vale 1 — não type-in só de Spectrum
  nem de ZX80.
- Um primeiro substituto, Report codes
  (apêndice B, p. 189), foi abandonado: outro
  conversor da mesma sequência 455
  reivindicou o slug `the-zx81-for-those-that-understand-basic` antes.

Anti-duplicado: slug `the-zx81-for-those-that-understand-basic`, título e fonte
livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com o enunciado no quadro (linhas
  10–40), no estilo de listagem BASIC:
  `DIM A(5)` quantos elementos (5);
  `PRINT 2**3` (8); `LEN "ZX81"` (4);
  `CODE "A"` (38); `ABS -7` (7); `NOT 0` (1);
  `LEN ""` (0).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os valores embaralhados e
  distratores vizinhos (valor certo, +1, +2
  e +3); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de `NOT` e `LEN` vazio.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O apêndice original é texto de referência;
  virou partida solo curta: quiz de 4 cartões
  sobre sete diferenças do ZX81, com
  distratores vizinhos, níveis, tempo, vidas,
  cota, pontos e bônus do padrão da frente.
  Do apêndice vêm o tema e as diferenças.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-zx81-for-those-that-understand-basic.c`) gera
três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-zx81-for-those-that-understand-basic.wav` / `.cas` | `the-zx81-for-those-that-understand-basic-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-zx81-for-those-that-understand-basic-mono.wav` / `.cas` | `the-zx81-for-those-that-understand-basic-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-zx81-for-those-that-understand-basic-sg6.wav` / `.cas` | `the-zx81-for-those-that-understand-basic-sg6-basic.wav` / `.cas` |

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
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `the-zx81-for-those-that-understand-basic` | `$2F85` |
| `the-zx81-for-those-that-understand-basic-basic` | `$3163` |
| `the-zx81-for-those-that-understand-basic-mono` | `$2FA8` |
| `the-zx81-for-those-that-understand-basic-mono-basic` | `$3186` |
| `the-zx81-for-those-that-understand-basic-sg6` | `$3129` |
| `the-zx81-for-those-that-understand-basic-sg6-basic` | `$3307` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e o valor, recalcula
  a resposta certa das diferenças do apêndice
  C, confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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
