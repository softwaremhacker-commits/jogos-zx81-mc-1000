# Tower Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 343 da frente ZX 81 - MC 1000. Mire a catapulta
fileira a fileira e demula a torre de 21 tijolos com as
pedras contadas, fugindo das flechas dos defensores.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Tower Attack**, type-in **ZX81** de **Gregory Briggs**;
- revista ***ZX Computing***, edição de **dezembro de
  1983/janeiro de 1984**, página **50**, na seção **The 1K
  Corral**;
- o índice de type-ins da revista marca o programa como
  jogo para ZX81 em BASIC (`[G/1/B]`), e a seção é de
  programas de 1K para o ZX81 — corpo conferido, não é
  Spectrum nem ZX80.

Anti-duplicado: slug `tower-attack`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Tourist Trap e Shift (ZX Computing nº 1, mas
ZX80 no corpo/índice) e Sheepdog Trial, On Target e Number
Tumbler (já convertidos). A pasta reservada
`cogitado-dog-fox/` foi renomeada para `tower-attack/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública (ataque à torre), com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 torres), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **A/Z** (ou **O/P**) sobe e desce a catapulta entre as
  fileiras da torre e **M** (ou fogo) lança a pedra, que
  voa em linha reta até o primeiro tijolo da fileira. No
  joystick 1, as direções e o fogo fazem o mesmo.
- A torre tem **21 tijolos** (3 colunas × 7 fileiras).
  Tijolo comum cai com 1 pedra (+20 pontos); o **tijolo
  reforçado** (verde na CG6, azul na SG6) aguenta 2 — a
  primeira pedra só racha (+5). Reforçados: nenhum no
  fácil, 3 no normal, 6 no difícil.
- **Pedras contadas:** 32 no fácil, 28 no normal, 30 no
  difícil. Acabar as pedras sem demolir a torre custa uma
  vida e levanta uma torre nova.
- Os defensores lançam **flechas** para a esquerda, em
  fileira sorteada, cada vez mais frequentes e rápidas nos
  níveis altos. Flecha que acerta a catapulta custa uma
  vida (a torre fica como está); **pedra que encontra a
  flecha cancela as duas** (+5 pontos). Sair da fileira da
  flecha é a defesa básica.
- Demolir a torre vale **500 pontos mais 10 por pedra que
  sobrou**. **Cota:** 2 torres (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, torres/cota e vidas; as linhas
  de informação mostram a torre e os tijolos restantes
  (`TORRE 1 TIJ 20`) e as pedras (`PEDRAS 30/32`).

## Adaptações declaradas

- Do original vêm o título e o tema do ataque à torre; a
  catapulta que mira por fileiras, os 21 tijolos com
  reforçados, as pedras contadas por nível, as flechas dos
  defensores com interceptação, a cota de 2/3 torres,
  níveis, vidas, pontos e bônus são acréscimos do padrão
  da frente para partida solo curta.
- Controles do MC-1000 (A/Z ou O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/tower-attack.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tower-attack.wav` / `tower-attack.cas` | `tower-attack-basic.wav` / `tower-attack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tower-attack-mono.wav` / `tower-attack-mono.cas` | `tower-attack-mono-basic.wav` / `tower-attack-mono-basic.cas` |
| SG6 em blocos | `tower-attack-sg6.wav` / `tower-attack-sg6.cas` | `tower-attack-sg6-basic.wav` / `tower-attack-sg6-basic.cas` |

Na CG6, céu azul, torre e bandeira vermelhas, catapulta,
pedra, flecha, nuvens e textos amarelos, chão e tijolos
reforçados verdes. Na RG6, desenhos pretos sobre fundo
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
| `tower-attack` | `$342A` |
| `tower-attack-basic` | `$3608` |
| `tower-attack-mono` | `$3403` |
| `tower-attack-mono-basic` | `$35E1` |
| `tower-attack-sg6` | `$33E7` |
| `tower-attack-sg6-basic` | `$35C5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade da torre, mira a fileira com tijolo, desvia das
  flechas e demole a cota de 2 torres pelo teclado e uma
  torre pelo joystick 1, além de mira, lançamento, tijolo
  reforçado, pausa, cota 3 e derrota desperdiçando as
  pedras na fileira já limpa:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
