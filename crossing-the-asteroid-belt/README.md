# Crossing the Asteroid Belt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 586 da frente ZX 81 - MC 1000. Você pilota a balsa
espacial que vai e volta pelo cinturão de asteroides, desviando
das rochas entre uma estação e outra.

## Origem e troca declarada

O cogitado reservado da sequência era **“Culvermen Apprentice
Rat”**. Não foi localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não convertido:

- **Crossing the Asteroid Belt**, type-in para **ZX81 1K**;
- publicado na revista ***SYNC***, vol. **2**, nº **4**,
  **julho/agosto de 1982**, **p. 63**, reimpresso com permissão
  de *The Ultimate Magazine* (autor não consta na página);
- o corpo da edição confere a mecânica: o piloto de uma balsa
  espacial vai e volta pelo cinturão de asteroides; no tanque
  de navegação os asteroides são os “O” e a balsa é o asterisco;
  o movimento é controlado pelas teclas de seta 5 e 8; se a
  balsa colidir com um asteroide, é preciso outra nave; o
  placar é o número de travessias de ida e volta pelo cinturão.

Anti-duplicado: slug `crossing-the-asteroid-belt`, título,
variantes com e sem hífen e fonte+edição+página foram conferidos
nos três catálogos da frente, em `repo/` e em todas as pastas
`sequencia-*/` — livres. O **Asteroid Belt** da Usborne
(*Computer Spacegames*, 1982) já convertido é outro título, de
outra fonte e outra mecânica (atirar na rocha pelo número de
estrelas). Candidatos descartados no caminho por o corpo da
edição provar outra máquina: Cannonade, Tioga Toads, Motorcycle
Race e House of Horrors (SYNC, marcados ZX80) e Space Warp
(ZX80 ROM 4K; a adaptação ZX81 Warp 81 já foi convertida). A
pasta reservada `cogitado-culvermen-apprentice-rat/` foi
renomeada para `crossing-the-asteroid-belt/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 travessias), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A **balsa** avança sozinha rumo à estação do outro lado do
  cinturão. **A/Z** desvia de faixa, **O/P** freia (segura a
  balsa esperando a brecha) ou acelera no turbo, e **M** (ou
  fogo) dispara o **pulso**, que quebra o asteroide logo à
  frente na mesma faixa — são 3 pulsos por travessia. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Os **asteroides** derivam de faixa em faixa dentro do
  cinturão. Colidir com um deles — ou deixar o **combustível**
  acabar — custa uma vida e a balsa volta à estação de partida.
  A **estrela** no cinturão vale 25 pontos e repõe combustível.
- Chegar à outra estação conta uma **travessia**, vale
  **100 + 2 por segundo de combustível restante** (mais 1 ponto
  por coluna avançada e 25 por rocha quebrada) e inverte o
  rumo: a próxima travessia é de volta.
- **Nível fácil:** 5 asteroides lentos, 30 s de combustível.
  **Normal:** 7 asteroides, 25 s. **Difícil:** 9 asteroides
  rápidos, com deriva lateral, 20 s.
- **Cota:** 6 travessias (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, travessias/cota e vidas, o nível do
  cinturão, o combustível com as travessias (`GAS 27 BALSA 0`),
  o rumo e os pulsos restantes.

## Adaptações declaradas

- Do original vêm a balsa indo e voltando pelo cinturão, os
  asteroides no tanque de navegação, a colisão que custa a nave
  e o placar de travessias. As estações nas bordas, o avanço
  automático com desvio de faixa, freio/turbo, o pulso que
  quebra rocha, a estrela de combustível, o relógio de
  combustível, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1) no lugar das
  setas 5/8 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/crossing-the-asteroid-belt.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `crossing-the-asteroid-belt.wav` / `crossing-the-asteroid-belt.cas` | `crossing-the-asteroid-belt-basic.wav` / `crossing-the-asteroid-belt-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `crossing-the-asteroid-belt-mono.wav` / `crossing-the-asteroid-belt-mono.cas` | `crossing-the-asteroid-belt-mono-basic.wav` / `crossing-the-asteroid-belt-mono-basic.cas` |
| SG6 em blocos | `crossing-the-asteroid-belt-sg6.wav` / `crossing-the-asteroid-belt-sg6.cas` | `crossing-the-asteroid-belt-sg6-basic.wav` / `crossing-the-asteroid-belt-sg6-basic.cas` |

Na CG6, céu azul, balsa e estrela amarelas, asteroides
vermelhos, estações verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `crossing-the-asteroid-belt` | `$3538` |
| `crossing-the-asteroid-belt-basic` | `$3716` |
| `crossing-the-asteroid-belt-mono` | `$34C7` |
| `crossing-the-asteroid-belt-mono-basic` | `$36A5` |
| `crossing-the-asteroid-belt-sg6` | `$343F` |
| `crossing-the-asteroid-belt-sg6-basic` | `$361D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e desvia das rochas (freando para esperar a brecha e
  usando o pulso), fecha a cota de 6 travessias de ida e volta
  pelo teclado, colide de propósito, deixa o combustível
  esgotar segurando o freio, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
