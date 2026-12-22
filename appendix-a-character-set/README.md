# Appendix A - The Character Set — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 456 da frente ZX 81 - MC 1000.
A tabela completa dos caracteres do manual
do ZX81: diante de um programinha, o jogador
prevê o código do caractere na tabela do
ZX81 (a de `CODE` e `CHR$`, que não é ASCII)
e escolhe o cartão certo entre quatro, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Sowers Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Sower's". Pela
regra de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda não
convertido:

- **Appendix A - The character set**, página
  **181**, de **ZX81 BASIC Programming**, de
  **Steven Vickers** (Sinclair Research, 2ª
  edição, **1981**);
- é a tabela dos 256 códigos do ZX81 —
  espaço 0, dígitos 28–37, letras 38–63,
  palavras como `RND` a partir de 64 e
  inversos somando 128 — não type-in só de
  Spectrum nem de ZX80.

Anti-duplicado: slug `appendix-a-character-set`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (`character-set`, de
outro livro, e o capítulo 11 "The character
set", p. 75, do mesmo manual, são outros
títulos/fontes).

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
- Cada rodada gira por uma das **7 situações**,
  em ciclo, com o programinha no quadro (linhas
  10–40): código da letra **A** (38); do dígito
  **0** (28); do **espaço** (0); da letra **A
  inversa** (38+128=166); da letra **Z** (63);
  da palavra **RND** (64); e do **espaço
  inverso**, o bloco preto (0+128=128).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os códigos embaralhados e
  distratores como o código ASCII equivalente
  (A=65, 0=48, espaço=32, Z=90); **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o código
  certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas situações da letra Z e do bloco
  preto. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O apêndice original é uma tabela de consulta;
  virou partida solo curta: quiz de 4 cartões
  sobre sete situações da tabela, com
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do
  apêndice vêm o tema, os códigos e a regra do
  inverso somando 128.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/appendix-a-character-set.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `appendix-a-character-set.wav` / `.cas` | `appendix-a-character-set-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `appendix-a-character-set-mono.wav` / `.cas` | `appendix-a-character-set-mono-basic.wav` / `.cas` |
| SG6 em blocos | `appendix-a-character-set-sg6.wav` / `.cas` | `appendix-a-character-set-sg6-basic.wav` / `.cas` |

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
| `appendix-a-character-set` | `$313A` |
| `appendix-a-character-set-basic` | `$3318` |
| `appendix-a-character-set-mono` | `$315D` |
| `appendix-a-character-set-mono-basic` | `$333B` |
| `appendix-a-character-set-sg6` | `$32DE` |
| `appendix-a-character-set-sg6-basic` | `$34BC` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a situação, recalcula o código
  certo da tabela, confere distratores distintos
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
