# Money Grabba — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 330 da frente ZX 81 - MC 1000. Você e o computador
se alternam pegando libras numa grade, andando só para a
direita e para baixo, sem refazer o caminho. O computador joga
às cegas, tem três tentativas e ainda ganha uma libra extra de
sorte quando acerta — você tem uma tentativa só.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bull and the
Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Money Grabba**, de **M Phillips**, type-in ZX81 16K da
  revista ***Sinclair Programs***, edição de **maio de
  1985**; a página não foi localizada no texto digitalizado
  do archive.org, mas título, autor, plataforma e descrição
  foram conferidos no corpo da edição: grade em que só se
  anda para a direita e para baixo, computador jogando às
  cegas com três vezes mais chances e uma libra extra de
  sorte a cada acerto.

Anti-duplicado: slug `money-grabba`, título e fonte
revista+edição foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres. **Moneygrabber**
(1984, comercial, apanhar dinheiro caindo das janelas do
banco), já convertido na sequência 102, é outro jogo, de
outra mecânica. Candidatos descartados nesta busca, todos já
convertidos ou fora do ZX81: Solomon's Mines, Join the Dots e
Snake Bytes (*Sinclair Programs*, março de 1985); Crocodile
Menace, Alien Egg Drop, Letter Krazy, Biorhythms, Lander e
Air Attack (abril de 1985); Planet Destroyer, Cassette File,
Air-Raid, Tee for One e Spider Domain (maio de 1985); Mini
Artist e Puzzled (junho de 1985). A pasta reservada
`cogitado-bull-lion/` foi renomeada para `money-grabba/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 libras), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A cada rodada uma libra aparece na grade 10×7. Antes de
  você, o computador faz as **três tentativas às cegas**
  dele, andando só para a direita e para baixo; o token azul
  fica onde ele parou e, se ele acertar a libra, ganha **2
  libras** (a dele mais a de sorte). A linha de informação
  mostra as libras do computador e as suas, e os passos
  usados/total.
- Você sai do canto superior esquerdo com **P** (direita) e
  **Z** (baixo) — joystick: direita/baixo. Não dá para
  voltar: esquerda/cima só avisam. Chegar na libra pega a
  rodada; **passar** dela (direita ou baixo demais), gastar
  o **orçamento de passos** ou o **tempo** custa uma vida.
- Três **libras falsas** (quadrados escuros) ficam na grade:
  pisar numa custa 20 pontos e ela some.
- **Níveis:** fácil, folga de 3 passos além da distância e
  20 s por rodada; normal, folga de 1 e 12 s; difícil, folga
  0 e 7 s.
- **Pontos:** libra vale 100 mais 10 por passo que sobrar,
  e mais 50 se o computador também tinha pegado a da rodada.
- **Cota:** 6 libras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, libras/cota e vidas.

## Adaptações declaradas

- Do original vêm o título, a grade só direita/baixo sem
  refazer o caminho, o computador às cegas com três
  tentativas e a libra extra de sorte. Nesta conversão as
  três tentativas do computador são resolvidas no início da
  rodada (token dele visível onde parou), e orçamento de
  passos, tempo por nível, libras falsas, vidas, pontos e
  bônus são recriação do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (P/Z, joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/money-grabba.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `money-grabba.wav` / `money-grabba.cas` | `money-grabba-basic.wav` / `money-grabba-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `money-grabba-mono.wav` / `money-grabba-mono.cas` | `money-grabba-mono-basic.wav` / `money-grabba-mono-basic.cas` |
| SG6 em blocos | `money-grabba-sg6.wav` / `money-grabba-sg6.cas` | `money-grabba-sg6-basic.wav` / `money-grabba-sg6-basic.cas` |

Na CG6, grade verde sobre azul, libra amarela e vermelha,
seu token vermelho, o do computador azul e textos vermelhos
e amarelos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só o token, as linhas de informação e
  o placar são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `money-grabba` | `$2CDB` |
| `money-grabba-basic` | `$2EB9` |
| `money-grabba-mono` | `$2CFB` |
| `money-grabba-mono-basic` | `$2ED9` |
| `money-grabba-sg6` | `$2DB9` |
| `money-grabba-sg6-basic` | `$2F97` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que anda
  direita/baixo até a libra, erra a direção de propósito,
  fecha a cota de 6 pelo teclado e uma rodada pelo joystick
  1, além de pausa, cota 10, níveis e derrota passando da
  libra:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
