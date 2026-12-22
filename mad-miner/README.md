# Mad Miner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 541 da frente ZX 81 - MC 1000. Trabalhe numa mina
de plutônio: colete os números espalhados pelos três níveis,
pegue os sinais de mais para recarregar a energia, fuja da
chuva ácida que pinga das estalactites e não deixe a massa
crítica dos pontos perdidos encher a barra.

## Origem e troca declarada

O cogitado reservado da sequência era **“Florencemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Mad Miner**, de **J Dave Rogers e Colin Hogg**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1984**, página **20**;
- o corpo da edição confere a mecânica: o mineiro coleta
  plutônio que aparece como números espalhados pela mina,
  abrindo caminho com o laser e evitando a chuva ácida que
  pinga das estalactites; estalactite longa pode partir e
  virar bloco em queda; gotas e blocos atravessam pisos
  danificados (cinzentos) até o piso inteiro (preto), com
  reparo automático e manual; números dão pontos, sinais de
  mais dão 50 de energia (passar de 200 é sobrecarga, −20),
  bater em qualquer outra coisa custa 50 de energia e
  devolve o mineiro ao poço do elevador, o laser alcança
  três casas na direção do olhar e custa 20; a barra no topo
  soma os pontos que apareceram, não foram coletados e foram
  destruídos — cheia, é a massa crítica e a mina explode;
  as portas entre o poço e a mina fecham de vez em quando.

Anti-duplicado: slug `mad-miner`, título, variantes e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres
(`manic-miner/` e `miner/` são outros jogos). Candidatos
descartados na busca: Safari, Ladder Attack e Hunt Saboteur
(Spectrum no corpo/sumário de *Sinclair Programs* de julho
de 1984), Four in a Row (mesma mecânica de Connect Four/Link
4/Line Four já convertidos), Pit with Monsters (já
convertido como Monster Pit), Pontoons (Pontoon já
convertido) e The Ings of Threek (já convertido sem o
“the”). A pasta reservada
`cogitado-florencemen-apprentice-rat/` foi renomeada para
`mad-miner/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do corpo
da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 plutônios), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda pelos três níveis da mina; **A/Z** sobe/desce
  de elevador quando o mineiro está numa coluna de elevador
  (o poço à esquerda ou o elevador do meio da mina) e, fora
  do elevador, conserta o piso danificado sob os pés;
  **M** (ou fogo) dispara o laser três casas na direção do
  olhar, custando 20 de energia. No joystick 1, as direções
  e o fogo fazem o mesmo.
- **Plutônio:** o número vermelho vale o seu valor vezes 10
  pontos ao ser coletado. **Energia:** o sinal de mais dá
  +50; se passar de 200, é sobrecarga e perde 20. Começa
  com 150 e a radiação drena 1 a cada poucos segundos
  (mais rápido nos níveis maiores).
- **Estalactites** crescem no teto e pingam chuva ácida;
  estalactite crescida pode partir em bloco. Gota ou bloco
  que acerta o mineiro é batida: −50 de energia e volta ao
  poço. Que acerta um número, destrói o plutônio e soma o
  valor à **massa crítica** (barra `CRITICA x/30`); cheia,
  a mina explode e custa uma vida. Que acerta o piso,
  danifica; gota atravessa piso danificado até o piso
  inteiro de baixo. O reparo automático conserta um piso de
  tempos em tempos.
- **Portas** entre o poço e a mina fecham por alguns
  segundos de tempos em tempos, barrando a passagem.
- **Cota:** 6 plutônios (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante. Energia zerada
  ou massa crítica cheia custa uma vida; perder a vida
  reabre a mina mantendo o já coletado.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, coletados/cota e vidas; as linhas
  de informação mostram energia e massa crítica.

## Adaptações declaradas

- A mina virou três níveis com dois elevadores e porta do
  poço, em grade 20×10; um número de plutônio e um sinal de
  mais por vez, sorteados a cada coleta.
- Cota de 6/10 plutônios, níveis de velocidade da chuva e
  da drenagem, 3 vidas, vida extra na metade, pontos e
  bônus — acréscimos do padrão da frente para partida solo
  curta. Do original vêm os números de plutônio, o laser de
  três casas a −20, o mais de +50 com sobrecarga −20, a
  batida a −50 com retorno ao poço, estalactites/gotas/
  blocos, pisos danificados com reparo automático e manual,
  a massa crítica dos pontos destruídos e as portas que
  fecham.
- O patrulheiro opcional em código de máquina do original
  não foi incluído.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mad-miner.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mad-miner.wav` / `mad-miner.cas` | `mad-miner-basic.wav` / `mad-miner-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mad-miner-mono.wav` / `mad-miner-mono.cas` | `mad-miner-mono-basic.wav` / `mad-miner-mono-basic.cas` |
| SG6 em blocos | `mad-miner-sg6.wav` / `mad-miner-sg6.cas` | `mad-miner-sg6-basic.wav` / `mad-miner-sg6-basic.cas` |

Na CG6, mina azul, pisos e energia verdes, plutônio, porta e
estalactites vermelhos, mineiro e elevadores amarelos. Na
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
| `mad-miner` | `$3715` |
| `mad-miner-basic` | `$38F3` |
| `mad-miner-mono` | `$36B5` |
| `mad-miner-mono-basic` | `$3893` |
| `mad-miner-sg6` | `$36C5` |
| `mad-miner-sg6-basic` | `$38A3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição do mineiro e do plutônio, usa os elevadores,
  espera a porta e coleta até fechar a cota de 6 pelo
  teclado e um plutônio pelo joystick 1, além de laser a
  −20, metade da cota com vida extra, pausa, cota 10 e
  derrota por energia zerada:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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
