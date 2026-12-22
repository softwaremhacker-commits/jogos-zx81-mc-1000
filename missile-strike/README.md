# Missile Strike — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 570 da frente ZX 81 - MC 1000. Seis bases de
mísseis, um estoque de ogivas e naves alienígenas com
escudo descendo um passo por turno: programe base, ângulo,
atraso e potência — e não exploda a nave de suprimento.

## Origem e troca declarada

O cogitado reservado da sequência era **“Senecamen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Missile Strike**, de **David Lawrence**, type-in para
  **ZX81 16K**;
- publicado na ***Popular Computing Weekly*** vol. 1
  nº **32**, **25 de novembro de 1982**, p. **8**;
- o corpo da edição confere a máquina e a mecânica: seis
  bases com estoque limitado de ogivas contra naves
  alienígenas cada vez mais numerosas, de escudo **0–9**;
  comandos de base, ângulo (0–9, dobrado, para leste),
  atraso (casas até explodir) e potência em potências de
  dois (1, 2, 4, 8, 16…); impacto direto causa o **dobro**
  da potência, explosão próxima perde **metade do dano por
  casa** de distância, e dano exatamente igual ao escudo
  deixa um **casco** sem força que bloqueia tiros; nave que
  pousa rouba ogivas iguais ao escudo restante; a nave de
  suprimento sem escudo (asterisco) pousa e entrega **100
  ogivas**, mas some com qualquer explosão; sem comando a
  tempo, “DEFAULT” e os alienígenas descem sem tiro. Não é
  Spectrum nem ZX80.

Anti-duplicado: slug `missile-strike`, título, autor e
fonte+edição+página foram conferidos nos 3 catálogos, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Missile,
Missile Command e Missile Launcher, já convertidos, são
outros jogos, de outras fontes). Candidatos descartados
por colisão de título/variante na busca: Alphabet
Invaders, ZX Maze, Bat-and-Ball, Space Shuttle e Chase já
convertidos; Anagrams, Chomp e 3-Dimensional Cubes com
variantes já convertidas; Micromouse, Money Grabber,
Pinball e Power Boat idem. Island of Secrets e Mystery of
Silver Mountain foram descartados por não terem versão
ZX81 confirmada — as conversões dos livros são para
Spectrum 48K. A pasta reservada
`cogitado-senecamen-apprentice-rat/` foi renomeada para
`missile-strike/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 naves), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada turno, programe o míssil no painel: **BASE** 1–6,
  **ANG** 0–9 (deriva para leste, como no original),
  **ATRASO** 1–9 casas até explodir e **POT** 1/2/4/8/16
  ogivas. **O/P** ajusta o campo, **A/Z** escolhe o campo e
  **M** (ou fogo) lança. No joystick 1, as direções e o
  fogo fazem o mesmo.
- O míssil sobe da base escolhida e explode no atraso, ao
  bater numa nave ou na borda. Dano direto é o **dobro da
  potência**; por casa de distância da explosão, **metade**.
  Dano maior que o escudo destrói a nave (o número no disco
  é o escudo, 0–9); dano igual deixa um **casco** que
  bloqueia tiros; dano menor só reduz o escudo.
- Depois do tiro, as naves descem um passo e novas surgem
  no topo. Nave que pousa rouba ogivas iguais ao escudo.
  A **nave de suprimento** (amarela, sem número) surge a
  cada 8 turnos: se pousar, entrega **100 ogivas**; se a
  explosão a pegar, ela se perde.
- **Nível fácil:** 45 s por turno e 160 ogivas.
  **Normal:** 25 s e 96. **Difícil:** 10 s e 48, já com
  duas naves. Sem lançar a tempo, **DEFAULT**: descem sem
  tiro, como no original.
- Destruir vale **20 + 10 por ponto de escudo + 10 por
  nível**; suprimento que pousa vale 50. Ficar sem ogivas
  custa uma vida e chegam 32 de emergência.
- **Cota:** 12 naves (padrão) ou 20. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, destruídas/cota e vidas, além de
  ogivas e tempo (`OGI 151 T 42`).

## Adaptações declaradas

- Do original vêm as seis bases, os quatro comandos, o
  escudo 0–9, o dano dobrado/metade por casa, o casco, o
  pouso que rouba ogivas, o suprimento de 100 ogivas e o
  DEFAULT por tempo. O campo é 20×9, com atraso máximo 9
  (o original tinha 18 de altura), e o suprimento surge a
  cada 8 turnos a partir do turno 2.
- Os quatro comandos vão num painel simultâneo (O/P ajusta,
  A/Z escolhe, M lança) em vez dos prompts em sequência do
  original; o ângulo continua só para leste, 0–9.
- Níveis com tempo/ogivas, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/missile-strike.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `missile-strike.wav` / `missile-strike.cas` | `missile-strike-basic.wav` / `missile-strike-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `missile-strike-mono.wav` / `missile-strike-mono.cas` | `missile-strike-mono-basic.wav` / `missile-strike-mono-basic.cas` |
| SG6 em blocos | `missile-strike-sg6.wav` / `missile-strike-sg6.cas` | `missile-strike-sg6-basic.wav` / `missile-strike-sg6-basic.cas` |

Na CG6, céu azul, naves verdes/vermelhas com o escudo
escrito no disco, suprimento e bases amarelos (base
escolhida vermelha), solo verde. Na RG6, desenho preto
sobre fundo branco, com o escudo em branco no disco preto.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos; o escudo vira cor (verde
fraco, vermelho forte, amarelo suprimento/casco), sem o
número.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `missile-strike` | `$3BAF` |
| `missile-strike-basic` | `$3D8D` |
| `missile-strike-mono` | `$3B3E` |
| `missile-strike-mono-basic` | `$3D1C` |
| `missile-strike-sg6` | `$394E` |
| `missile-strike-sg6-basic` | `$3B2C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  naves/escudos, calcula o melhor tiro (base/ângulo/atraso/
  potência) sem explodir o suprimento, fecha a cota de 12
  pelo teclado com o suprimento pousando, além de DEFAULT
  por tempo no difícil, pausa, cota 20, destruição pelo
  joystick 1 e derrota desperdiçando ogivas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, o placar vai em blocos e o escudo da nave
  é só cor, sem número. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
