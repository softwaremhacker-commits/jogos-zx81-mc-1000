# Knowing Your Strengths — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 543 da frente ZX 81 - MC 1000. A oficina vai
dimensionar uma viga: dado o material, a seção e o vão,
escolha entre os 4 cartões a carga máxima certa, em
quilogramas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Tillamookmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ainda não convertido:

- **Knowing Your Strengths**, de **Philip Crossman**,
  type-in **ZX81** da revista ***SYNC***, vol. 3, nº 2,
  **março/abril de 1983**, **pp. 42-47**;
- o corpo da edição confere a mecânica: um utilitário de
  engenharia em que o usuário escolhe a seção (forma) e
  suas dimensões, o material (módulo de elasticidade e
  resistência à tração) e o modelo de carga com carga e
  comprimento, e o programa diz se a peça aguenta.

Anti-duplicado: slug `knowing-your-strengths`, título e
variantes foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres, assim como a
fonte revista+edição+página. Candidatos descartados por
colisão ou plataforma: **Tourist Trap** e **Shift** (ZX
Computing nº 1, verão de 1982) e **Ol' Faithful**
(Sinclair Programs, julho/agosto de 1982, p. 41) são
ZX80 no corpo da edição; **Paintpad**, **Clearance** e
**Amaze** (Sinclair Programs, setembro/outubro de 1982)
são Spectrum; **Horserace**, **Multiplication Train**,
**Tiddlywinks**, **Planets** e **ZX81 Micro Bowls** já
foram convertidos. A pasta reservada
`cogitado-tillamookmen-apprentice-rat/` foi renomeada para
`knowing-your-strengths/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 vigas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra o **VAO M**, as chances restantes, a
  linha do material (exemplo: `ACO TUBO B480 L4` — aço,
  tubo, base 480, vão de 4 m), o tempo restante e os erros
  (E0/3 a E2/3), com a viga sobre dois apoios e o bloco de
  carga no centro. Os 4 cartões de carga ficam em grade
  2x2, com moldura vermelha no cartão escolhido. **O/P**
  muda a coluna, **A/Z** muda a fileira e **M** (ou fogo)
  confirma o cartão. No joystick 1, as direções e o fogo
  fazem o mesmo.
- A conta da oficina: **KG = B / L**, arredondado ao
  quilograma. B vem da tabela material+seção — aço: viga
  600, tubo 480, barra 360; alumínio: viga 420, tubo 300,
  barra 180 — e L é o vão, de 2 a 6 m. Exemplo da ajuda:
  aço viga, B600, vão de 4 m → 600/4 = **150 KG**. Vão
  maior pede carga menor; alumínio aguenta menos que aço
  na mesma seção.
- Os cartões errados são contas plausíveis: seção vizinha,
  material trocado, vão vizinho, metade da carga, ou dez
  por cento a mais ou a menos.
- **Níveis:** fácil, só aço viga/tubo e vão de 2 a 3 m,
  com 45 segundos; normal, viga/tubo dos dois materiais e
  vão de 2 a 5 m, com 60 segundos; difícil, entra também
  a barra e vão até 6 m, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma viga. Na **terceira errada**, ou
  quando o **tempo esgota**, a carga certa é revelada no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 vigas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, vigas/cota e vidas.

## Adaptações declaradas

- Do original vêm os dados da conta: seção, material e
  modelo de carga com comprimento. A fórmula foi
  simplificada para a oficina do jogo (KG = B / L, com B
  tabelado por material+seção), em vez das equações
  completas de resistência dos materiais com momento de
  inércia, módulo de elasticidade e tensão admissível.
- A forma de jogo — o computador sorteia material, seção
  e vão em vez de o projetista digitá-los, resposta
  escolhida entre 4 cartões com contas erradas plausíveis,
  cartão errado marcado, tempo por viga, níveis, vidas,
  pontos e bônus — é acréscimo do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/knowing-your-strengths.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `knowing-your-strengths.wav` / `knowing-your-strengths.cas` | `knowing-your-strengths-basic.wav` / `knowing-your-strengths-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `knowing-your-strengths-mono.wav` / `knowing-your-strengths-mono.cas` | `knowing-your-strengths-mono-basic.wav` / `knowing-your-strengths-mono-basic.cas` |
| SG6 em blocos | `knowing-your-strengths-sg6.wav` / `knowing-your-strengths-sg6.cas` | `knowing-your-strengths-sg6-basic.wav` / `knowing-your-strengths-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, viga
amarela sobre apoios vermelhos com bloco de carga
vermelho, cartões amarelos de moldura verde (vermelha no
escolhido) e textos vermelhos e amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `knowing-your-strengths` | `$34D0` |
| `knowing-your-strengths-basic` | `$36AE` |
| `knowing-your-strengths-mono` | `$34E9` |
| `knowing-your-strengths-mono-basic` | `$36C7` |
| `knowing-your-strengths-sg6` | `$35AB` |
| `knowing-your-strengths-sg6-basic` | `$3789` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere vão, combo, base B, seção e L, recalcula a
  carga certa, erra cartões de propósito, acerta pelo
  único cartão do kg, fecha a cota de 6 pelo teclado, joga
  uma rodada pelo joystick 1, acerta no difícil e perde as
  vidas errando cartões, além de cartão marcado, pausa,
  cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
