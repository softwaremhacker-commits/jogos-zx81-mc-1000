# Blaster — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 337 da frente ZX 81 - MC 1000. Um muro de sete
fileiras de sinais de igual, um blaster em fogo contínuo
que avança sozinho para a direita e tiros contados para
limpar o muro: segure a esquerda para voltar, solte para
seguir em frente.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Blaster**, de **M. Hampson**, type-in **ZX81 1K**
  (sem RAM pack) na coluna **Just for Fun**;
- revista ***SYNC***, volume 2, número 5, edição de
  **setembro/outubro de 1982**, página **20**;
- o corpo da edição confere a mecânica: a tela mostra um
  campo com um muro de **7 fileiras de sinais de igual**;
  o blaster, indicado por um asterisco, está em **fogo
  contínuo**; o jogador tem **200 tiros** para limpar o
  muro; o movimento do blaster é automaticamente para a
  direita e, para ir à esquerda, aperta-se a tecla **1**;
  o placar, com o total de acertos, aparece no fim.

Anti-duplicado: slug `blaster`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres.
Blaster-Mind, Timeblasters e Starblasters são outros
jogos, já convertidos. Candidato descartado: House of
Horrors, da mesma edição da SYNC — o corpo da edição
prova que é programa de ZX80 (ROM de 4K), não de ZX81.
A pasta reservada `cogitado-ass-fox/` foi renomeada para
`blaster/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 muros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O blaster **avança sozinho para a direita**, dando a
  volta nas bordas, e atira para cima sem parar. Segurar
  **O** (ou a esquerda do joystick 1) faz ele ir para a
  **esquerda**; soltar volta a andar para a direita. É
  assim que se mira: oscilar sobre a coluna do tijolo.
- O muro tem **7 fileiras por 12 colunas** (84 tijolos).
  Tijolo comum vale **10**, tijolo **duro** (verde) vale
  **20** e precisa de **2 tiros** — o primeiro racha — e
  o tijolo **dourado** de cada muro vale **50**. Limpar o
  muro rende ainda **2 pontos por tiro restante**.
- Os tiros por muro são limitados conforme o nível:
  **170** no fácil, **140** no normal e **115** no
  difícil; o nível também muda a velocidade do blaster e
  a quantidade de tijolos duros. Acabar os tiros com
  tijolo de pé custa uma vida e levanta um muro novo.
- **Cota:** 2 muros (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, muros/cota e vidas; as linhas
  de informação mostram muro e tijolos restantes
  (`MURO 1 TIJ 84`) e tiros e acertos (`TIROS 169 AC 0`).

## Adaptações declaradas

- O muro de sinais de igual virou **7 fileiras por 12
  colunas** de tijolos com o desenho de igual; os 200
  tiros do original viraram **170/140/115 por nível**,
  proporcionais ao muro menor e com margem para o tiro
  contínuo enquanto se mira.
- A tecla **1** do original, que fazia o blaster ir à
  esquerda, virou **O segurado** no teclado (esquerda do
  joystick 1 no outro controle), com o avanço automático
  para a direita e o fogo contínuo mantidos.
- Tijolos duros e dourado, pontos por tijolo e por tiro
  restante, níveis, vidas, cota de muros e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm o muro de 7 fileiras, o blaster em fogo
  contínuo, o avanço automático para a direita com a
  esquerda por tecla, os tiros contados e o placar de
  acertos.
- Controles do MC-1000 (O ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/blaster.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `blaster.wav` / `blaster.cas` | `blaster-basic.wav` / `blaster-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `blaster-mono.wav` / `blaster-mono.cas` | `blaster-mono-basic.wav` / `blaster-mono-basic.cas` |
| SG6 em blocos | `blaster-sg6.wav` / `blaster-sg6.cas` | `blaster-sg6-basic.wav` / `blaster-sg6-basic.cas` |

Na CG6, céu azul, muro vermelho com tijolos duros verdes
e dourado amarelo, blaster e textos amarelos, chão verde.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `blaster` | `$316A` |
| `blaster-basic` | `$3348` |
| `blaster-mono` | `$30ED` |
| `blaster-mono-basic` | `$32CB` |
| `blaster-sg6` | `$3185` |
| `blaster-sg6-basic` | `$3363` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a grade e oscila sobre pares de colunas com tijolo
  para mirar, limpa os 2 muros da cota pelo teclado,
  desperdiça tiros fora do muro para perder vida e até
  zerar as vidas pelo joystick 1, além de avanço
  automático, O para a esquerda, fogo contínuo, pausa,
  cota 3 e nível difícil:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
