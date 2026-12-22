# Sports Day — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 352 da frente ZX 81 - MC 1000. Um dia inteiro de
atletismo em cinco provas: 100 metros, salto em distância,
400 metros, natação e lançamento de disco. Alterne as teclas
para correr e nadar, salte na tábua e lance o disco na força
certa — perder uma prova custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cock and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Sports Day**, type-in **ZX81 16K**, de **Simon Padden**,
  de Barnstaple, Devon;
- revista ***Sinclair Programs***, edição de
  **setembro de 1985**, página **48**;
- o corpo da edição confere a mecânica: simulação de
  esportes com cinco provas (100 metros, salto em distância,
  400 metros, natação e disco), correr alternando duas
  teclas, saltar com N/L e lançar o disco com a tecla 1
  quando ele está inverso; perder uma prova custa uma vida.

Anti-duplicado: slug `sports-day`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado: Hellhole, da mesma edição de setembro de 1985,
já convertido na sequência 256. A pasta reservada
`cogitado-cock-dog/` foi renomeada para `sports-day/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 dias), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** alternando (ou esquerda/direita do joystick 1)
  corre, nada e dá o impulso do salto: cada troca de tecla
  avança um passo; segurar uma só não avança.
- **100 metros (40 passos), 400 metros (70) e natação (50):**
  chegue à bandeira antes do rival vermelho, que avança
  sozinho — mais rápido conforme o nível.
- **Salto:** alterne para ganhar impulso e aperte **M** (ou
  fogo) para saltar antes da tábua, já passado da marca
  (20/23/26 conforme o nível). Saltar antes da marca ou
  passar da tábua sem saltar queima o salto.
- **Disco:** a barra de força oscila sozinha; aperte **M**
  (ou fogo) com a força na marca ou acima dela
  (22/25/27 conforme o nível).
- Vencer uma prova vale 100 pontos mais 5 por passo/força de
  margem; fechar as cinco provas completa um **dia**
  (+500). Perder uma prova custa uma vida e repete a prova.
- **Cota:** 2 dias (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, dias/cota e vidas; as linhas de
  informação mostram a prova e o dia (`100 METROS DIA1`) e
  a instrução da prova. Os marcadores na pista mostram as
  provas do dia: estrela é a atual, caixa cheia é vencida.

## Adaptações declaradas

- As cinco provas do original viraram um ciclo que fecha um
  **dia**, com cota de 2/3 dias, níveis, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida solo
  curta. Do original vêm as cinco provas, correr alternando
  duas teclas, o salto com tecla própria, o disco lançado
  no momento certo e a vida perdida ao perder a prova.
- O salto com N/L virou impulso alternando O/P e salto com
  M/fogo; o disco “quando inverso” virou barra de força
  oscilante com marca. As corridas e a natação são contra
  um rival do computador com velocidade por nível.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sports-day.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sports-day.wav` / `sports-day.cas` | `sports-day-basic.wav` / `sports-day-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sports-day-mono.wav` / `sports-day-mono.cas` | `sports-day-mono-basic.wav` / `sports-day-mono-basic.cas` |
| SG6 em blocos | `sports-day-sg6.wav` / `sports-day-sg6.cas` | `sports-day-sg6-basic.wav` / `sports-day-sg6-basic.cas` |

Na CG6, estádio azul, arquibancada e pista vermelhas,
atleta, bandeiras e textos amarelos, rival vermelho. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sports-day` | `$32A1` |
| `sports-day-basic` | `$347F` |
| `sports-day-mono` | `$322D` |
| `sports-day-mono-basic` | `$340B` |
| `sports-day-sg6` | `$32AC` |
| `sports-day-sg6-basic` | `$348A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  alterna O/P (ou esquerda/direita do joystick 1) nas
  corridas e na natação, salta passado da marca e lança o
  disco na força certa — fecha a cota de 2 dias pelo teclado
  e um dia pelo joystick 1, além de Q inerte, pausa, cota 3
  e derrota queimando o salto até zerar as vidas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
