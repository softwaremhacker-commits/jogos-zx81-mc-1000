# Smugglers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da sequência 570 (fila A, faixa 557–656; placar
nominal 2.276/2.274): contrabandista numa praia noturna recolhe
barris de contrabando, um de cada vez, e os leva até a caverna no
topo da praia, fugindo dos guardas de patrulha e do prazo de cada
carga. Três versões do mesmo fonte C: CG6 colorida, RG6 fiel preto
sobre branco (`-DMONO`) e SG6 em blocos (`-DSG6`), cada uma em fita
gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
(WAV/CAS).

## Origem e troca declarada

O cogitado da sequência era **“Valeviewmen Apprentice Rat”**. As
buscas feitas não encontraram edição ZX81/TS1000 confirmada desse
título, então vale a troca declarada: foi convertido um type-in ZX81
confirmado ainda não convertido, **Smugglers**, de **Damian Swift**,
publicado na revista ***ZX Computing***, edição de
**fevereiro/março de 1984**, **p. 105**, na seção **The 1K Corral**
(jogos de 1K para o ZX81). O índice de type-ins da ZX Computing
registra o item como `Smugglers / Damian Swift / Feb/Mar'84 p.105
[G/1/B]` (jogo, ZX81, BASIC), e o corpo da edição confirma que a
seção é de jogos 1K para o ZX81; o OCR da edição é muito degradado e
não mostrou legivelmente o título/autor na página, nem foi localizada
descrição legível do original — por isso a mecânica foi recriada a
partir do título, sem inventar descrição do original.

Anti-duplicado conferido por título, slug, variantes com/sem hífen,
singular/plural, grafias alternativas e fonte+edição+página/seção nos
três catálogos, no `repo/` e em todas as pastas `sequencia-*/`: o
slug `smugglers` estava livre. Existe **Smugglers Bold** já
convertido, mas é outro título e outra fonte (livro *49 Explosive
Games for the ZX81*, ed. Tim Hartnell, Interface, 1981, pp. 62–67);
o Smugglers de Damian Swift é distinto por título, autor, fonte,
edição e página. A pasta reservada
`cogitado-valeviewmen-apprentice-rat/` foi renomeada para
`smugglers/` só depois de confirmar o destino livre.

Nenhuma ROM, código, arte ou listagem do original foi copiado; a
mecânica é recriação própria a partir do título, com as adaptações
declaradas abaixo. A mesma troca está declarada no cabeçalho de
`src/smugglers.c`.

## Como jogar

- Título: **A** nível (fácil/normal/difícil), **B** cota (6 ou 10
  cargas), **H** ajuda, **ENTER** joga no teclado. Quem começa
  escolhe o controle, sem misturar: teclado (ENTER/M/ESPAÇO) ou
  joystick 1 (fogo/direções).
- Mover: **O/P/A/Z** (esquerda/direita/cima/baixo) ou joystick 1.
  **Q** é inerte no teclado, por ser o “baixo” do joystick 1.
- Pise no barril para pegá-lo (10 pontos) e leve-o até a caverna no
  topo da praia: cada entrega fecha uma carga (100 pontos + o prazo
  restante). **M**/fogo larga o barril onde você está; pisar nele
  pega de novo.
- Guardas patrulham a praia na horizontal: encostar num guarda, ou
  deixar o prazo da carga estourar, custa uma vida. São 3 vidas;
  cumprir metade da cota dá vida extra. Fechar a cota dá bônus de
  300 pontos + 100 por vida restante.
- Nível: fácil = 1 guarda lento e 75 s por carga; normal = 2 guardas
  e 60 s; difícil = 2 guardas rápidos e 45 s.
- Pausa: **ESPAÇO**; na pausa, **ENTER** volta, **R** recomeça e
  **T** volta ao título. Textos em pt-BR sem acentos.

## Adaptações declaradas

- Praia noturna em grade 20×10 (mar e barco embaixo, rochas, estrelas
  e caverna no topo), barril que surge em posição sorteada a cada
  carga, guardas de patrulha horizontal, prazo por carga e cota de
  6/10 cargas: tudo recriação a partir do título “Smugglers”, já que
  do original de 1K não há descrição legível localizada.
- Estrutura padrão das conversões: A nível / B cota / H ajuda, pausa
  com ESPAÇO (ENTER/R/T), 3 vidas, vida extra na metade da cota,
  bônus 300 + 100/vida, placar e recorde na tela final.

## Versões e fitas

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `smugglers.wav` / `.cas` | `smugglers-basic.wav` / `.cas` |
| RG6 preto/branco | `smugglers-mono.wav` / `.cas` | `smugglers-mono-basic.wav` / `.cas` |
| SG6 blocos | `smugglers-sg6.wav` / `.cas` | `smugglers-sg6-basic.wav` / `.cas` |

CG6: noite azul, textos e areia em amarelo, guardas e rochas em
vermelho, caverna verde. RG6: fiel preto sobre branco. SG6: tela
cheia em blocos, placar também em blocos, sem misturar texto e
blocos célula a célula. Cada build também tem executável sem
extensão, `.bin` e `.map`.

## Técnica

z88dk `+mc1000` local, `-Cz--audio -Cz--fast`, gaming mode
(`-subtype=gaming`) nas fitas principais, IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7 reescrito, desenho
incremental (só células alteradas). `BSS_END < $4000` conferido no
`build.sh` nos 6 builds:

| Build | BSS_END |
|---|---|
| `smugglers` | `$325C` |
| `smugglers-basic` | `$343A` |
| `smugglers-mono` | `$31FC` |
| `smugglers-mono-basic` | `$33DA` |
| `smugglers-sg6` | `$31C6` |
| `smugglers-sg6-basic` | `$33A4` |

## Previews e testes

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py` sem pokes (piloto lê jogador, barril,
guardas e estado pelos símbolos/`pat`/`inv`/`grid` e joga de
verdade: título, A/B/H, início no teclado, Q inerte, pegar/largar/
pegar o barril, 6 entregas com vida extra na metade, cota cumprida,
pausa/R/T, cota 10, início e entrega pelo joystick incluindo o
baixo, derrota com vidas zeradas pelos guardas, BSS e AY sem
violação):

- CG6: **93/93**
- RG6: **94/94** (checagem extra preto sobre branco)
- SG6: **93/93**

## Ressalvas

- O smoke prova a lógica no simulador Z80; não prova fita, som nem
  hardware real.
- SG6 é tela cheia em blocos; o EMU1000 não renderiza SG6 — usar
  MAME/MAME4droid para essa versão.
- As fitas usam `-Cz--fast`; se algum aparelho/emulador não carregar,
  recompilar sem esse flag pelo `build.sh`.
- Pasta final com 40 itens, sem `__pycache__`.
