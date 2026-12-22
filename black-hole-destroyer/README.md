# Black Hole Destroyer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 578 da frente ZX 81 - MC 1000. Você é o
piloto restante da frota de defesa da Terra: buracos
negros derivam pelo espaço puxando a sua nave com a
gravidade. Destrua-os com cargas de antimateria antes
que cresçam demais.

## Origem e troca declarada

O cogitado reservado da sequência era **“Depoebaymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Black Hole Destroyer**, type-in **ZX81**;
- revista ***Sinclair Programs***, **julho de 1983**,
  página **14**;
- o sumário da edição lista o programa na seção
  **ZX-81** (p. 14, entre Lace Maker e Black Hole
  Destroyer/Bowling), e o corpo da edição traz a
  premissa do piloto restante da frota de defesa da
  Terra defendendo o planeta do ataque. O OCR do corpo
  está entrelaçado com anúncios, então a mecânica foi
  recriada do título e dessa descrição pública, com as
  adaptações declaradas abaixo. *Black Holes* (JRS
  Software) é outro jogo, já convertido.

Anti-duplicado: slug `black-hole-destroyer`, título e
variantes com e sem hífen foram conferidos nos
3 catálogos (principal, faixa B e faixa C), em `repo/` e
em todas as pastas `sequencia-*/` das três faixas,
incluindo as paralelas das sequências 577 e 578 —
livres. Candidatos descartados no caminho: Tourist Trap
(ZX80 na edição de verão de 1982 da ZX Computing;
Spectrum na de agosto/setembro de 1983), Moon Rescue
(Spectrum, ZX Computing agosto/setembro de 1983),
Errors and Mishaps (coluna de erratas da Sinclair
Programs, não programa) e os type-ins já convertidos
das Sinclair Programs de maio, julho e setembro de
1983 conferidas. A pasta reservada
`cogitado-depoebaymen-apprentice-rat/` foi renomeada
para `black-hole-destroyer/` logo ao decidir o
substituto, e as pastas paralelas foram reconferidas
antes de finalizar, sem colisão de slug.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 buracos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move para esquerda/direita, **A/Z** para
  cima/baixo na faixa inferior do espaço; **M** (ou fogo)
  atira uma carga de antimateria para cima. No joystick
  1, as direções e o fogo fazem o mesmo.
- Há sempre **4 buracos negros** derivando e descendo
  devagar. Cada um aguenta 2/3/4 cargas conforme o nível;
  com 1 de vida o núcleo muda de cor. Buraco destruído
  vale 100 pontos e outro surge no topo. Se um buraco
  descer demais, ele **cresce**: escudo −15 e ele renasce
  no topo.
- A **gravidade** puxa a nave um passo em direção ao
  buraco mais perto, de tempos em tempos, quando ele está
  a distância média — a mensagem avisa. Encostar num
  buraco custa uma vida.
- **Destroços** caem do topo: bater num deles tira 25 de
  escudo (a carga também os limpa, por 10 pontos). Sem
  escudo, perde uma vida.
- **Células de energia** surgem de tempos em tempos na
  faixa da nave: pegá-las dá +6 cargas, +20 de escudo e
  25 pontos. Começa-se com 12 cargas; sem cargas, só a
  célula salva.
- **Cota:** 6 buracos destruídos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante. O nível muda a vida dos buracos, a deriva, a
  queda dos destroços, a frequência da gravidade e o
  escudo inicial (100/85/70).
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, destruídos/cota e vidas; as
  linhas de informação mostram escudo e cargas/alvo.

## Adaptações declaradas

- Do original vêm o título, a premissa do piloto da frota
  de defesa da Terra e o tema dos buracos negros. A cena
  visual (nave na faixa inferior, 4 buracos derivando com
  núcleo, gravidade que puxa a nave, destroços que caem,
  células de energia, escudo e cargas) é recriação para
  partida solo curta no padrão da frente, assim como
  cota, níveis, vidas, pontos e bônus.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/black-hole-destroyer.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `black-hole-destroyer.wav` / `black-hole-destroyer.cas` | `black-hole-destroyer-basic.wav` / `black-hole-destroyer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `black-hole-destroyer-mono.wav` / `black-hole-destroyer-mono.cas` | `black-hole-destroyer-mono-basic.wav` / `black-hole-destroyer-mono-basic.cas` |
| SG6 em blocos | `black-hole-destroyer-sg6.wav` / `black-hole-destroyer-sg6.cas` | `black-hole-destroyer-sg6-basic.wav` / `black-hole-destroyer-sg6-basic.cas` |

Na CG6, espaço azul, buracos vermelhos com núcleo verde
quando fracos, nave, cargas, destroços, estrelas e
textos amarelos, células verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

Para carregar: copie o WAV para a pasta `roms` ao lado de
`mc1000.zip`, inicie a máquina até o prompt do BASIC,
monte e rebobine a fita no gerenciador de arquivos,
digite `TLOAD` e aperte Play no controle da fita. A
reserva BASIC usa `LOAD`, Play e depois `RUN`.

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
| `black-hole-destroyer` | `$38F4` |
| `black-hole-destroyer-basic` | `$3AD2` |
| `black-hole-destroyer-mono` | `$38B0` |
| `black-hole-destroyer-mono-basic` | `$3A8E` |
| `black-hole-destroyer-sg6` | `$396F` |
| `black-hole-destroyer-sg6-basic` | `$3B4D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê nave/buracos/cargas/célula, alinha a coluna, atira
  até fechar a cota de 6 buracos pelo teclado e destruir
  1 pelo joystick 1, além de movimento nos 4 sentidos,
  tiro, pausa, cota 10 e derrota voando até um buraco:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
