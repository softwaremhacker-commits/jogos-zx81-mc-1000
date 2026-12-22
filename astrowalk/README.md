# Astrowalk — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 553 da frente ZX 81 - MC 1000. O astronauta
ficou à deriva: atravesse o espaço e volte à doca da
nave-mãe antes que o oxigênio acabe, pegando tanques
de O2 pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“Gervaismen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente,
ele foi substituído por um clássico ainda não convertido:

- **Astrowalk**, jogo da fita **2K Games Pack**, da
  **Softsync**, **1982**, para **TS1000 sem expansão**
  (2K) — seis jogos pequenos numa fita só, todos com
  gráficos de bloco;
- a descrição pública do acervo Timex/Sinclair resume a
  mecânica: voltar à nave-mãe (*get back to the
  mothership*). Da mesma fita, Copter Patrol e Killer
  Whale já foram convertidos nesta frente; Monster
  Masher, Dragon Slayer e Star Blaster seguem livres.

Anti-duplicado: slug `astrowalk`, título e variantes
(`astro-walk`, `astro walk`) foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`
— livres; a única menção anterior era no README do
Killer Whale, citando-o como livre e não usado. A pasta
reservada `cogitado-gervaismen-apprentice-rat/` foi
renomeada para `astrowalk/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 voltas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move para os lados, **A/Z** sobe e desce, e
  **M** (ou fogo) dá o jet de 2 casas no sentido em que
  o astronauta olha. No joystick 1, as direções e o fogo
  fazem o mesmo.
- A **nave-mãe** fica à direita, com a **doca** nas
  fileiras do meio: entrar nela fecha uma volta, vale
  **100 pontos mais o O2 restante** e recomeça a
  travessia da esquerda, com o tanque cheio.
- O **oxigênio** (40) drena o tempo todo — mais rápido
  nos níveis altos. **Tanques de O2** à deriva para a
  esquerda repõem 15 de O2 e valem 25 pontos; um tanque
  novo surge a cada um pego. Ficar sem O2 custa uma vida.
- No **difícil**, um **alienígena** persegue o
  astronauta; encostar nele também custa uma vida.
- **Cota:** 6 voltas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, voltas/cota e vidas; as linhas
  de informação mostram voltas e O2/quedas.

## Adaptações declaradas

- Da descrição pública vêm o astronauta à deriva e a
  volta à nave-mãe. Arena 20×10, doca nas fileiras do
  meio, O2 que drena, tanques à deriva, jet de 2 casas,
  alienígena só no difícil, cota de 6/10 voltas, níveis,
  vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/astrowalk.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `astrowalk.wav` / `astrowalk.cas` | `astrowalk-basic.wav` / `astrowalk-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `astrowalk-mono.wav` / `astrowalk-mono.cas` | `astrowalk-mono-basic.wav` / `astrowalk-mono-basic.cas` |
| SG6 em blocos | `astrowalk-sg6.wav` / `astrowalk-sg6.cas` | `astrowalk-sg6-basic.wav` / `astrowalk-sg6-basic.cas` |

Na CG6, espaço azul com estrelas, astronauta e doca
amarelos, nave-mãe e mochila vermelhas, tanques verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a arena e as linhas alteradas
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `astrowalk` | `$2F91` |
| `astrowalk-basic` | `$316F` |
| `astrowalk-mono` | `$2FB4` |
| `astrowalk-mono-basic` | `$3192` |
| `astrowalk-sg6` | `$2FA3` |
| `astrowalk-sg6-basic` | `$3181` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  pega tanque quando o O2 baixa e atravessa até a doca —
  fecha a cota de 6 voltas pelo teclado e uma volta pelo
  joystick 1, além de jet, pausa, cota 10 e derrota por
  falta de O2:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
