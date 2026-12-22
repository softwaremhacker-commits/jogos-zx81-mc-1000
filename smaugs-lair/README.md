# Smaug's Lair — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da sequência 572 (fila A; placar nominal
2.284/2.282 após a 571 fechada, a 572 fecha em 2.288/2.286):
ladrão rouba gemas do tesouro sob o dragão Smaug adormecido no
topo da caverna e as leva, uma de cada vez, à saída embaixo,
sem fazer ruído demais perto dele. Três versões do mesmo fonte
C: CG6 colorida, RG6 fiel preto sobre branco (`-DMONO`) e SG6
em blocos (`-DSG6`), cada uma em fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas (WAV/CAS).

## Origem e troca declarada

O cogitado da sequência era **“Helixmen Apprentice Rat”**. As
buscas feitas não encontraram edição ZX81/TS1000 confirmada
desse título, então vale a troca declarada: foi convertido um
type-in ZX81 confirmado ainda não convertido, **Smaug's Lair**,
de **Norman Brooks**, publicado na revista ***ZX Computing***,
edição de **dezembro de 1983/janeiro de 1984**, **p. 26**. O
índice de type-ins da ZX Computing registra o item como
`Smaug's Lair / Norman Brooks / Dec/Jan'84 p.026 [G/1/B]`
(jogo, ZX81, BASIC), e relato público de preservação confirma
“Smaug's Lair for the ZX81 in ZX Computing”, distinto do
*Smaug* da Sinclair Programs. Não foi localizada descrição
legível do original — por isso a mecânica foi recriada a
partir do título, sem inventar descrição do original.

Anti-duplicado conferido por título, slug, variantes com/sem
hífen e fonte+edição+página nos três catálogos, no `repo/` e
em todas as pastas `sequencia-*/` das três faixas: o slug
`smaugs-lair` estava livre. Existe **Smaug** já convertido, mas
é outro título, autor e fonte (Cathryn M Corns, Sinclair
Programs, maio/junho de 1982, p. 37); o Smaug's Lair de Norman
Brooks é distinto por título, autor, fonte, edição e página,
e a mecânica aqui é outra (furtividade e medidor de despertar,
sem perseguição). A pasta reservada
`cogitado-helixmen-apprentice-rat/` foi renomeada para
`smaugs-lair/` só depois de confirmar o destino livre.

Nenhuma ROM, código, arte ou listagem do original foi copiado;
a mecânica é recriação própria a partir do título, com as
adaptações declaradas abaixo. A mesma troca está declarada no
cabeçalho de `src/smaugs-lair.c`.

## Como jogar

- Título: **A** nível (fácil/normal/difícil), **B** cota (6 ou
  10 gemas), **H** ajuda, **ENTER** joga no teclado. Quem
  começa escolhe o controle, sem misturar: teclado
  (ENTER/M/ESPAÇO) ou joystick 1 (fogo/direções).
- Mover: **O/P/A/Z** (esquerda/direita/cima/baixo) ou joystick
  1. **Q** é inerte no teclado, por ser o “baixo” do joystick 1.
- Pise na gema para pegá-la (10 pontos) e leve-a à porta de
  saída embaixo: cada entrega fecha uma gema (100 pontos + o
  sono restante do dragão). **M**/fogo fica quieto e acalma o
  dragão (com espera entre usos).
- Andar perto do dragão, no topo da caverna, faz ruído e enche
  o medidor de despertar (DESP no placar; carregar gema faz
  mais ruído). O medidor baixa com o tempo; metade do despertar
  sobra para a gema seguinte. Medidor cheio: Smaug acorda,
  sopra fogo e custa uma vida. São 3 vidas; cumprir metade da
  cota dá vida extra. Fechar a cota dá bônus de 300 pontos +
  100 por vida restante.
- Nível: fácil = limite de despertar 120 e sensibilidade 4;
  normal = 100 e 6; difícil = 80 e 9.
- Pausa: **ESPAÇO**; na pausa, **ENTER** volta, **R** recomeça
  e **T** volta ao título. Textos em pt-BR sem acentos.

## Adaptações declaradas

- Caverna em grade 20×10 (dragão adormecido no topo, rochas,
  brilhos de ouro, parede e porta de saída embaixo), gema que
  surge em posição sorteada a cada rodada, medidor de
  despertar por proximidade/ruído, ação de ficar quieto e cota
  de 6/10 gemas: tudo recriação a partir do título “Smaug's
  Lair”, já que do original não há descrição legível localizada.
- Estrutura padrão das conversões: A nível / B cota / H ajuda,
  pausa com ESPAÇO (ENTER/R/T), 3 vidas, vida extra na metade
  da cota, bônus 300 + 100/vida, placar e recorde na tela final.

## Versões e fitas

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `smaugs-lair.wav` / `.cas` | `smaugs-lair-basic.wav` / `.cas` |
| RG6 preto/branco | `smaugs-lair-mono.wav` / `.cas` | `smaugs-lair-mono-basic.wav` / `.cas` |
| SG6 blocos | `smaugs-lair-sg6.wav` / `.cas` | `smaugs-lair-sg6-basic.wav` / `.cas` |

CG6: caverna azul, textos e ladrão em amarelo, dragão e rochas
em vermelho, saída verde. RG6: fiel preto sobre branco. SG6:
tela cheia em blocos, placar também em blocos, sem misturar
texto e blocos célula a célula. Cada build também tem
executável sem extensão, `.bin` e `.map`.

## Técnica

z88dk `+mc1000` local, `-Cz--audio -Cz--fast`, gaming mode
(`-subtype=gaming`) nas fitas principais, IRQ própria, matriz
de teclado direta via AY-3-8910 com registrador 7 reescrito,
desenho incremental (só células alteradas). `BSS_END < $4000`
conferido no `build.sh` nos 6 builds:

| Build | BSS_END |
|---|---|
| `smaugs-lair` | `$3169` |
| `smaugs-lair-basic` | `$3347` |
| `smaugs-lair-mono` | `$3109` |
| `smaugs-lair-mono-basic` | `$32E7` |
| `smaugs-lair-sg6` | `$30C5` |
| `smaugs-lair-sg6-basic` | `$32A3` |

## Previews e testes

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py` sem pokes (piloto lê jogador, gema,
despertar e estado pelos símbolos/`pat`/`inv`/`grid` e joga de
verdade: título, A/B/H, início no teclado, Q inerte, pegar a
gema, ficar quieto acalmando o dragão, 6 entregas com vida
extra na metade, cota cumprida, pausa/R/T, cota 10, início e
entrega pelo joystick incluindo o baixo, derrota com vidas
zeradas pelo sopro ao acordar o dragão, BSS e AY sem violação):

- CG6: **91/91**
- RG6: **92/92** (checagem extra preto sobre branco)
- SG6: **91/91**

## Ressalvas

- O smoke prova a lógica no simulador Z80; não prova fita, som
  nem hardware real.
- SG6 é tela cheia em blocos; o EMU1000 não renderiza SG6 —
  usar MAME/MAME4droid para essa versão.
- As fitas usam `-Cz--fast`; se algum aparelho/emulador não
  carregar, recompilar sem esse flag pelo `build.sh`.
- Pasta final com 40 itens, sem `__pycache__`.
