# Tea for One — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 456 da frente ZX 81 - MC 1000.
Servir chá para um na casa de chá: cada
pedido traz os preços em centavos e o
jogador soma tudo e escolhe o cartão com
o total certo, em libras.centavos (por
exemplo `0.90`), antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Threshers Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Thresher's". Pela
regra de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda não
convertido:

- **Tea for One**, type-in ZX81 em **Sinclair
  Programs**, edição de **maio de 1985**,
  página **40**;
- consta na lista de type-ins ZX80/81 da
  revista; em 1985 já não saíam listagens de
  ZX80 (encerradas em 1983) e não é da coluna
  Spectrum — é programa do ZX81.

Anti-duplicado: slug `tea-for-one`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por um dos **7 pedidos**, em
  ciclo: chá com leite e açúcar; bule e bolo;
  chá com limão e mel; torrada e geleia; chá
  gelado; chá de ervas e biscoito; e o pedido
  da casa, com gorjeta. Os preços vão em
  centavos, alguns por unidade (açúcar, torrada,
  gelo, biscoito).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os totais embaralhados e
  distratores vizinhos; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida, e a
  mensagem mostra o total certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nos pedidos de chá gelado e da casa.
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

- Do título original vem o tema — chá para um;
  a partida solo curta é adaptação da frente:
  quiz de 4 cartões sobre sete pedidos, com
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/tea-for-one.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tea-for-one.wav` / `.cas` | `tea-for-one-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tea-for-one-mono.wav` / `.cas` | `tea-for-one-mono-basic.wav` / `.cas` |
| SG6 em blocos | `tea-for-one-sg6.wav` / `.cas` | `tea-for-one-sg6-basic.wav` / `.cas` |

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
| `tea-for-one` | `$336F` |
| `tea-for-one-basic` | `$354D` |
| `tea-for-one-mono` | `$3392` |
| `tea-for-one-mono-basic` | `$3570` |
| `tea-for-one-sg6` | `$3513` |
| `tea-for-one-sg6-basic` | `$36F1` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê o pedido, confere o total certo
  e distratores distintos e na faixa, move o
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
