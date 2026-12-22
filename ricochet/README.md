# Ricochet — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 574 da frente ZX 81 - MC 1000. A bola
ricocheteia na arena: mova a raquete, rebata a bola
e acerte os 6 alvos de cada rodada.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Cavejunctionmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse título
nas buscas. Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Ricochet**, de **James John Hollandsworth**,
  coluna *Just for Fun*, revista **SYNC**, vol. 3,
  n. 2, março/abril de 1983, pp. 84, 86, 89-90
  (páginas da coluna);
- o corpo da edição foi conferido: é um programa
  curto em SLOW mode em que um ponto plotado anda com
  passo sorteado e ricocheteia nas bordas da tela,
  invertendo o passo ao tocar cada lado, para o
  leitor observar o resultado — é ZX81/TS1000, não
  Spectrum nem ZX80. A coluna é a mesma de *Blastoff*
  (sequência 570) e de outros programas já convertidos
  dela, mas o Ricochet é um programa distinto, de
  outro autor da coluna.

Anti-duplicado: slug `ricochet`, título e variantes
foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas das
sequências 573 e 574 — livres (a palavra só aparece
em descrições de mecânica de outros jogos, nenhum
título Ricochet). É distinto de *Mouse Trap* e de
*Micro-Mouse*, já convertidos. Candidatos descartados
na busca: *Tourist Trap*, *Mars Landing* e *House of
Horrors* são ZX80; *African Seeds* e *Snakes Alive in
Outer Space* são Spectrum; *Micromouse* já foi
convertido como *Micro-Mouse*. A pasta reservada
`cogitado-cavejunctionmen-apprentice-rat/` foi
renomeada para `ricochet/` logo ao decidir o
substituto, como reserva imediata.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o ritmo da bola), **B** alterna a
  cota (3 ou 5 rodadas), **H** abre a ajuda com um
  exemplo, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A bola começa sobre a raquete: **M** (ou o fogo do
  joystick 1) **solta a bola**, que ricocheteia nas
  paredes laterais e no teto da arena. **O/P** (ou
  esquerda/direita do joystick 1) move a raquete para
  rebater a bola; rebater na ponta da raquete muda a
  direção horizontal.
- Cada rodada tem **6 alvos**: bola que acerta um alvo
  vale **+25** e ricocheteia de volta. Acertar os 6
  fecha a rodada, **+100**; fechar **sem perder bola**
  dá **+50** de rodada perfeita. Bola que cai no chão
  fora da raquete custa uma das **3 vidas** e volta ao
  saque, com os alvos restantes mantidos.
- Na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
  Perder as 3 vidas encerra a partida.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; a
  barra mostra os alvos já acertados e a linha de
  informação mostra os alvos restantes e a altura da
  bola.

## Adaptações declaradas

- Do original vêm a bola que anda e ricocheteia nas
  bordas invertendo o passo a cada toque. A raquete
  controlada pelo jogador, os 6 alvos por rodada, o
  saque com M/fogo, os pontos por alvo/rodada/perfeita
  e as vidas são acréscimos para dar objetivo e
  partida solo curta ao programa de observação.
- Níveis, cota 3/5, vida extra na metade e bônus de
  cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/ricochet.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ricochet.wav` / `ricochet.cas` | `ricochet-basic.wav` / `ricochet-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ricochet-mono.wav` / `ricochet-mono.cas` | `ricochet-mono-basic.wav` / `ricochet-mono-basic.cas` |
| SG6 em blocos | `ricochet-sg6.wav` / `ricochet-sg6.cas` | `ricochet-sg6-basic.wav` / `ricochet-sg6-basic.cas` |

Na CG6, arena azul, bola amarela, raquete vermelha,
alvos verdes, paredes amarelas e textos amarelos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só bola, raquete, alvos
  acertados, barra e linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ricochet` | `$2D3A` |
| `ricochet-basic` | `$2F18` |
| `ricochet-mono` | `$2D5D` |
| `ricochet-mono-basic` | `$2F3B` |
| `ricochet-sg6` | `$2ED6` |
| `ricochet-sg6-basic` | `$30B4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere o
  saque, solta a bola com M, move a raquete com O/P
  seguindo a bola, cumpre a cota de 3 rodadas (com vida
  extra na metade), testa pausa/R/T, cota 5 e Q inerte,
  e pelo joystick 1 solta, guia e completa uma rodada,
  depois foge da bola e perde as 3 vidas:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
