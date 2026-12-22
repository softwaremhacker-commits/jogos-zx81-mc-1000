# House of Horror — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 576 da frente ZX 81 - MC 1000. Você foi
transportado para uma mansão deserta cheia de tesouro
escondido — mas o antigo dono deixou os monstros de
estimação guardando a fortuna, e um ceifeiro errante
ronda os salões atrás da sua cabeça. Explore, junte
2.500 moedas e fuja do ceifeiro.

## Origem e troca declarada

O cogitado reservado da sequência era **“Myrtlecreekmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **House of Horror**, de **Chris Cox** (Truro), type-in
  **ZX81 16K**;
- revista ***ZX Computing***, **agosto/setembro de
  1983**, páginas **135–136**;
- o corpo da edição confere a mecânica: mansão deserta
  com tesouro escondido, monstros de estimação do
  antigo dono guardando a fortuna e um ceifeiro errante
  que gosta de cabeças; o jogador se move por salões e
  escadas sorteados, achando tesouro, chaves para portas
  trancadas e monstros; quanto mais moedas encontra,
  menos frequentes ficam os achados grandes, e com
  menos moedas surgem mais chaves e encontros; o jogo
  acaba com mais de **2.500 moedas**, ao ficar sem força
  contra os monstros ou ao perder a cabeça para o
  ceifeiro. A versão Spectrum posterior, *Warlock*
  (Hugh Walker, ZX Computing, abril/maio de 1984), é
  outro programa.

Anti-duplicado: slug `house-of-horror`, título, variantes
com e sem hífen e no plural (`house-of-horrors`, que na
SYNC é um programa ZX80 distinto) e fonte+edição+página
foram conferidos nos 3 catálogos (principal, faixa B e
faixa C), em `repo/` e em todas as pastas `sequencia-*/`
das três faixas, incluindo as paralelas das sequências
575 e 576 — livres. Candidatos descartados no caminho:
Earth Attack e Warlock (Spectrum no corpo da edição),
Tourist Trap (ZX80 na edição de verão de 1982; Spectrum
na de agosto/setembro de 1983) e os type-ins já
convertidos das Sinclair Programs conferidas. A pasta
reservada `cogitado-myrtlecreekmen-apprentice-rat/` foi
renomeada para `house-of-horror/` logo ao decidir o
substituto, e as pastas paralelas foram reconferidas
antes de finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 casas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move para esquerda/direita, **A/Z** para
  cima/baixo pelos salões da mansão (10×5 por andar,
  3 andares); **M** (ou fogo) explora o salão — ou usa a
  escada, quando você está nela. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Explorar um salão pode achar **moedas**, uma **chave**,
  **comida** (força +20) ou um **monstro** de estimação,
  que tira força. Com poucas moedas surgem mais chaves e
  encontros; com muitas, os achados grandes de moedas
  ficam raros, como no original.
- **Portas trancadas** (8 por andar) consomem uma chave
  ao entrar; sem chave, não passa. Começa-se com 1 chave.
- A **escada** muda de andar (térreo, 1º, 2º e de volta),
  sorteia salões novos e devolve um pouco de força.
- O **ceifeiro** ronda o andar e persegue você em tempo
  real: se ele alcançar o seu salão — ou você entrar no
  dele —, perde uma vida. A mensagem avisa quando ele
  está perto. Ficar sem força contra os monstros também
  custa uma vida.
- **Meta:** juntar **2.500 moedas** fecha uma casa
  (+500 mais 10 por ponto de força restante). O nível
  muda a força inicial (100/85/70), o dano dos monstros
  e a velocidade do ceifeiro.
- **Cota:** 2 casas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, casas/cota e vidas; as linhas
  de informação mostram andar e força e moedas/chaves.

## Adaptações declaradas

- Os salões e escadas textuais sorteados do original
  viraram uma grade visual de 10×5 salões em 3 andares,
  com portas trancadas, baús, escada, herói e ceifeiro
  desenhados; o ceifeiro, que no original era um encontro
  sorteado, persegue em tempo real.
- Comida que devolve força, cota de 2/3 casas, níveis,
  vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm a
  mansão, o tesouro de 2.500 moedas, as chaves para
  portas trancadas, os monstros que tiram força, o
  ceifeiro, os salões/escadas sorteados e a regra de
  achados grandes rarearem com muitas moedas e de
  chaves/encontros surgirem mais com poucas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/house-of-horror.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `house-of-horror.wav` / `house-of-horror.cas` | `house-of-horror-basic.wav` / `house-of-horror-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `house-of-horror-mono.wav` / `house-of-horror-mono.cas` | `house-of-horror-mono-basic.wav` / `house-of-horror-mono-basic.cas` |
| SG6 em blocos | `house-of-horror-sg6.wav` / `house-of-horror-sg6.cas` | `house-of-horror-sg6-basic.wav` / `house-of-horror-sg6-basic.cas` |

Na CG6, noite azul, parede e ceifeiro vermelhos, herói,
baús, escada, lua e textos amarelos, portas e piso
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `house-of-horror` | `$3BC9` |
| `house-of-horror-basic` | `$3DA7` |
| `house-of-horror-mono` | `$3B66` |
| `house-of-horror-mono-basic` | `$3D44` |
| `house-of-horror-sg6` | `$3B5B` |
| `house-of-horror-sg6-basic` | `$3D39` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê herói/ceifeiro/moedas/chaves/força e os salões,
  explora em busca do tesouro evitando o ceifeiro e as
  portas sem chave — fecha a cota de 2 casas pelo teclado
  e uma casa pelo joystick 1, além de movimento,
  exploração, pausa, cota 3 e derrota pelo ceifeiro:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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
