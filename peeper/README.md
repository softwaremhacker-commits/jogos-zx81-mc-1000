# Peeper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 379 da frente ZX 81 - MC 1000. Alguém está olhando
você: um rosto aparece numa janela do prédio de quatro andares
e some logo depois — fique embaixo da janela, mire o andar
certo e atire antes que ele desapareça.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mason and the
Rat”** (fábula clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Peeper**, de **David Wilkins**, type-in para **ZX81 16K**;
- publicado na ***ZX Computing***, **agosto/setembro de
  1983**, **p. 128**;
- o corpo da edição confirma que é ZX81 (“ZX81 GAME”,
  “In this game for your 16K ZX81”) e a mecânica: prédio de
  quatro andares com cinco janelas por andar, um rosto que
  aparece numa janela aleatória e some; o jogador se posiciona
  diretamente embaixo da janela e atira no andar certo;
  acerto vale 200 pontos, o tiro custa 10 pontos no primeiro
  andar, 25 no segundo, 50 no terceiro e 100 no quarto;
  começa-se com 1.000 pontos e a partida original termina após
  30 rostos ou ao ficar sem pontos.

Anti-duplicado: slug `peeper`, título, variantes de grafia e
fonte+edição+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/` — livres. O **Peeker** da
mesma edição (p. 16) é utilitário de Spectrum, outro título e
outra mecânica. Candidatos descartados por colisão de variante
ou de página: Three-Dimensional Cubes (já convertido),
Biorhythms, VAT, Lissajous Sketchpad (mesma página do
Auto-Lissajous já convertido) e Lining Up Numbers (mesma
página do Spy Time já convertido). A pasta reservada
`cogitado-mason-rat/` foi renomeada para `peeper/` só após
confirmar que o destino não existia e que nenhum irmão da
sequência 379 reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (10 ou 15 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O rosto aparece numa das **20 janelas** (4 andares × 5) e
  some quando o tempo acaba. **O/P** move o atirador pela
  calçada, **A/Z** mira o andar (a moldura marca a janela
  mirada e a tabela embaixo mostra o custo de cada andar) e
  **M** (ou fogo) atira. No joystick 1, esquerda/direita movem,
  cima/baixo miram o andar e o fogo atira.
- **Nível fácil:** o rosto fica 8 s. **Normal:** 5 s.
  **Difícil:** 3 s.
- Cada tiro custa **10/25/50/100** pontos pelo andar mirado
  (1º ao 4º); acertar o rosto vale **200**. Começa-se com
  **1.000** pontos; ficar sem pontos encerra a partida.
- Errar o andar ou a coluna só custa os pontos do tiro — o
  rosto continua lá até sumir. Se ele **sumir** sem ser
  atingido, custa uma vida.
- O **gato** cruza o telhado de tempos em tempos (aviso “GATO
  VEM!”); se atravessar antes do seu tiro, rouba **1 s** do
  tempo do rosto. A lua anda pelo telhado.
- **Cota:** 10 acertos (padrão) ou 15. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tempo do
  rosto e o andar mirado (`TEMPO 5 ANDAR 2`).

## Adaptações declaradas

- Do original vêm o prédio de 4 andares × 5 janelas, o rosto
  que aparece e some, ficar embaixo da janela, atirar no
  andar certo, acerto de 200, custo do tiro por andar
  (10/25/50/100) e os 1.000 pontos iniciais.
- A cota de 10/15 acertos substitui os 30 rostos da partida
  original; vidas, vida extra na metade, bônus, gato que rouba
  tempo e lua no telhado são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1), em vez das
  teclas 5/8 e 1–4 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/peeper.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `peeper.wav` / `peeper.cas` | `peeper-basic.wav` / `peeper-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `peeper-mono.wav` / `peeper-mono.cas` | `peeper-mono-basic.wav` / `peeper-mono-basic.cas` |
| SG6 em blocos | `peeper-sg6.wav` / `peeper-sg6.cas` | `peeper-sg6-basic.wav` / `peeper-sg6-basic.cas` |

Na CG6, céu azul, parede do prédio amarela e vermelha por
andar, janelas azuis, rosto amarelo, telhado vermelho e chão
verde. Na RG6, prédio preto sobre fundo branco, com rosto,
mira e atirador em branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `peeper` | `$3480` |
| `peeper-basic` | `$365E` |
| `peeper-mono` | `$3440` |
| `peeper-mono-basic` | `$361E` |
| `peeper-sg6` | `$32C0` |
| `peeper-sg6-basic` | `$349E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  janela do rosto, espera o gato cruzar e roubar tempo, acerta
  e erra o andar de propósito, fecha a cota de 10 acertos pelo
  teclado, deixa o rosto sumir, além de pausa, cota 15, nível
  difícil e derrota pelo joystick 1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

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
