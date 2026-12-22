# Races — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 566 da frente ZX 81 - MC 1000. Corrida de
cavalos: aposte num dos seis cavalos, largue e
chicoteie na hora certa, sem gastar todo o fôlego.

## Origem e troca declarada

O cogitado reservado da sequência era **“Longcreekmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Races**, type-in ZX81 de **Guy Jones**, seção
  *The 1K Corral*, revista **ZX Computing**, dezembro
  de 1983/janeiro de 1984, **p. 50** (índice de
  type-ins da ZX Computing: jogo, ZX81, BASIC);
- o corpo foi conferido no índice: é ZX81, não
  Spectrum nem ZX80.

Anti-duplicado: slug `races`, título, variantes com e
sem hífen e fonte+edição+página foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as paralelas da sequência 566 — livres. É distinto de
*Greyhound Races* e de *Camptown Races* (cogitado já
substituído), já convertidos. A pasta reservada
`cogitado-longcreekmen-apprentice-rat/` foi renomeada
só após confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o ritmo das passadas), **B** alterna
  a cota (3 ou 5 vitórias), **H** abre a ajuda com um
  exemplo, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Seis cavalos em seis raias. **A** sobe e **Z** desce
  para escolher o cavalo da aposta (marcado em vermelho
  à esquerda; ou cima/baixo do joystick 1). **M** (ou o
  fogo do joystick 1) **larga** a corrida.
- Durante a corrida, **segurar M** (ou o fogo)
  chicoteia e acelera o seu cavalo, mas gasta o
  **fôlego** mostrado na linha de informação; **soltar**
  recupera o fôlego. Sem chicotear, o cavalo fica para
  trás.
- Vitória vale **100** pontos mais **5** por corpo de
  margem; segundo lugar vale **40**; fora do pódio tira
  uma das **3 vidas**. Na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, vitórias/cota e vidas; a
  linha de informação mostra o cavalo escolhido e o
  fôlego.

## Adaptações declaradas

- Do original vêm a corrida de cavalos em 1K. A aposta
  com escolha de raia, o chicote com fôlego, a forma do
  dia de cada cavalo, os pontos por margem e o segundo
  lugar são acréscimos para dar objetivo e partida solo
  curta.
- Níveis, cota 3/5, vidas, vida extra na metade e bônus
  de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/races.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `races.wav` / `races.cas` | `races-basic.wav` / `races-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `races-mono.wav` / `races-mono.cas` | `races-mono-basic.wav` / `races-mono-basic.cas` |
| SG6 em blocos | `races-sg6.wav` / `races-sg6.cas` | `races-sg6-basic.wav` / `races-sg6-basic.cas` |

Na CG6, pista verde, raias amarelas, cavalo escolhido
vermelho com jóquei amarelo e textos amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só cavalos que mudaram de
  posição, marcador e linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `races` | `$2DC2` |
| `races-basic` | `$2FA0` |
| `races-mono` | `$2DAC` |
| `races-mono-basic` | `$2F8A` |
| `races-sg6` | `$2F1D` |
| `races-sg6-basic` | `$30FB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  posição pública do líder e do cavalo escolhido, joga
  pelo teclado escolhendo o cavalo, largando e
  chicoteando em rajadas conforme o fôlego até cumprir
  a cota de 3 (com vida extra na metade), testa
  pausa/R/T, cota 5, Q inerte e a escolha A/Z, e pelo
  joystick 1 escolhe o cavalo e depois larga sem
  chicotear, perdendo as vidas:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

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
