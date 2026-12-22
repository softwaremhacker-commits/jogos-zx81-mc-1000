# Rabid France — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 564 da frente ZX 81 - MC 1000. Você sai de
Toulouse rumo a Paris, ao norte, atravessando o campo
entre animais que podem estar com raiva — sem saber
quais. Vacina salva da mordida; bala resolve de longe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Irrigonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Rabid France**, de **Nicholas Rust**;
- type-in para **ZX81** em ***Home Computing Weekly***
  nº **100**, **19 a 25 de fevereiro de 1985**, pp.
  **37–39**, seção ZX81 Program;
- o corpo da edição confere a mecânica: o jogador está
  em Toulouse e precisa viajar ao norte até Paris; os
  animais encontrados podem ter a doença mortal, a
  raiva, sem que se saiba quais são perigosos; começa-se
  com vacinas e uma arma, decidindo nos encontros
  (fugir, atirar ou usar vacina, conforme a descrição e
  a listagem pública da revista).

Anti-duplicado: slug `rabid-france`, título, autor e
fonte+edição+páginas foram conferidos nos três
catálogos da frente, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen —
livres. Candidatos descartados por colisão: **Tennis
for Two** e **Link Four** (*Sinclair User* nº 8,
novembro de 1982) colidem com **Tennis** e **Connect
Four**/**Link 4** já convertidos; **Smash and Grab**
(*Sinclair User* nº 8, p. 44) e **Hyperdrive** (*Home
Computing Weekly* nº 47, pp. 42–43) já estavam
convertidos. A pasta reservada
`cogitado-irrigonmen-apprentice-rat/` foi renomeada
para `rabid-france/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 chegadas a Paris), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- O mapa tem 20×10 casas: **Toulouse** embaixo, **Paris**
  no topo com um portão de duas casas, um **rio** com
  ponte no meio, árvores e pedras espalhadas. **O/P** e
  **A/Z** movem o viajante; no joystick 1, as direções
  fazem o mesmo.
- Os **animais** vagam e perseguem você. A raiva é
  **oculta**: encostar num animal são rende **25 pontos**
  e ele foge; encostar num raivoso consome uma **vacina**
  e rende **75**, ou, sem vacina, custa uma vida.
- Você começa com **2 vacinas e 1 bala**. **M** (ou fogo)
  atira na direção olhada, até 3 casas: animal abatido
  vale **50**. Vacinas e balas novas aparecem no campo
  e valem 10 pontos ao coletar.
- Chegar ao portão de Paris vale **150 + 25 por nível +
  segundos restantes**. O relógio da viagem é de 60 s
  (fácil), 50 s (normal) ou 40 s (difícil); esgotar
  custa uma vida.
- **Nível fácil:** 3 animais, 35% de chance de raiva.
  **Normal:** 4 animais, 50%. **Difícil:** 5 animais,
  65%, e os animais se movem mais rápido.
- **Cota:** 3 chegadas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, chegadas/cota e vidas; abaixo
  do mapa, vacinas, balas, chegadas e animais vivos.

## Adaptações declaradas

- Do original vêm a viagem Toulouse→Paris ao norte, os
  animais com raiva oculta, começar com vacinas e uma
  arma e decidir nos encontros. O mapa em tempo real
  20×10, o rio com ponte, árvores/pedras, os animais
  perseguindo, o tiro de 3 casas na direção olhada, as
  coletas de vacina/bala, o relógio por viagem, pontos,
  vidas, níveis e cota 3/5 são adaptações e acréscimos
  do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/rabid-france.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rabid-france.wav` / `rabid-france.cas` | `rabid-france-basic.wav` / `rabid-france-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rabid-france-mono.wav` / `rabid-france-mono.cas` | `rabid-france-mono-basic.wav` / `rabid-france-mono-basic.cas` |
| SG6 em blocos | `rabid-france-sg6.wav` / `rabid-france-sg6.cas` | `rabid-france-sg6-basic.wav` / `rabid-france-sg6-basic.cas` |

Na CG6, campo azul, Paris e viajante amarelos, animais e
Toulouse vermelhos, rio e árvores verdes. Na RG6, tudo
preto sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `rabid-france` | `$3983` |
| `rabid-france-basic` | `$3B61` |
| `rabid-france-mono` | `$3912` |
| `rabid-france-mono-basic` | `$3AF0` |
| `rabid-france-sg6` | `$38F4` |
| `rabid-france-sg6-basic` | `$3AD2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  atira, atravessa o mapa até Paris três vezes pelo
  teclado fechando a cota (com vida extra na metade),
  deixa o tempo esgotar, além de pausa, cota 5, nível
  difícil e chegada seguida de derrota pelo joystick 1:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
