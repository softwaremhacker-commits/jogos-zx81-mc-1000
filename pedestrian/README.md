# Pedestrian — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 359 da frente ZX 81 - MC 1000. Atravesse a rua de
seis faixas desviando dos carros, apanhe a moeda no asfalto
e use o sinal para parar o trânsito na hora certa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farmer and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Pedestrian**, type-in **ZX81 1K**, de **Martin
  Bradburn**;
- revista ***ZX Computing***, edição de **dezembro de
  1983/janeiro de 1984**, página **50**, na seção **The 1K
  Corral**;
- o corpo da edição confere: a seção é apresentada como
  programas para o ZX81 de 1K sem expansão (“1K ZX81
  PROGRAMS”), ou seja, é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `pedestrian`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado pelo corpo da edição: **Pot Shot** (*ZX
Computing*, outubro/novembro de 1984, p. 56), que uma lista
de type-ins registra como ZX81, mas o sumário da própria
edição anuncia como jogo **Spectrum**. A pasta reservada
`cogitado-farmer-dog/` foi renomeada para `pedestrian/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da seção da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 travessias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- O pedestre sai da calçada de baixo e precisa chegar à de
  cima, cruzando **6 faixas** de carros de duas células que
  andam em sentidos alternados por faixa e reaparecem do
  outro lado. **O/P** anda para os lados, **A/Z** sobe e
  desce; no joystick 1, as direções fazem o mesmo.
- **M** (ou fogo) aciona o **sinal**: o trânsito para por
  3 segundos. São **3 sinais por travessia** — carro parado
  continua ocupando a célula, então não pise nele.
- A **moeda** no asfalto vale **50 pontos** e renasce em
  outro ponto da rua. Chegar à calçada de cima vale **100
  mais 2 por segundo restante** do prazo, com **+25** se
  chegar pela faixa de pedestres central.
- Ser **atropelado** ou estourar o prazo custa uma vida e
  recomeça a travessia. O prazo é de **60/50/40 segundos**
  conforme o nível, que também muda o número de carros
  (6/8/10) e a velocidade do trânsito.
- **Cota:** 6 travessias (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, travessias/cota e vidas; as linhas
  de informação mostram a travessia, o prazo, as moedas e os
  sinais restantes.

## Adaptações declaradas

- Do original só se aproveitam o título e a ideia de
  pedestre atravessando a rua, no espírito de um programa de
  1K. A conversão acrescenta o jogo completo do padrão da
  frente para partida solo curta: 6 faixas com sentidos
  alternados, moeda de 50, faixa de pedestres com bônus,
  sinal que para o trânsito, cota de 6/10 travessias, prazo
  e trânsito por nível, vidas, pontos e bônus.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/pedestrian.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pedestrian.wav` / `pedestrian.cas` | `pedestrian-basic.wav` / `pedestrian-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pedestrian-mono.wav` / `pedestrian-mono.cas` | `pedestrian-mono-basic.wav` / `pedestrian-mono-basic.cas` |
| SG6 em blocos | `pedestrian-sg6.wav` / `pedestrian-sg6.cas` | `pedestrian-sg6-basic.wav` / `pedestrian-sg6-basic.cas` |

Na CG6, rua azul, calçadas verdes, pedestre, moeda, faixa e
textos amarelos, carros e informações vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×8
  (pedestre, carros, moeda) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `pedestrian` | `$3142` |
| `pedestrian-basic` | `$3320` |
| `pedestrian-mono` | `$3101` |
| `pedestrian-mono-basic` | `$32DF` |
| `pedestrian-sg6` | `$3161` |
| `pedestrian-sg6-basic` | `$333F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  aciona o sinal, escolhe uma coluna livre do trânsito
  parado e atravessa — apanha a moeda na primeira travessia,
  fecha a cota de 6 pelo teclado e atravessa pelo joystick
  1, além de pausa, cota 10 e derrota por atropelamento:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
