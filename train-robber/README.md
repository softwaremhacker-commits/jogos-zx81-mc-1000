# Train Robber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 367 da frente ZX 81 - MC 1000. Assalte o trem
parado na linha: saqueie os vagões de ouro, prata, joias,
moedas e o cofre antes que ele parta, sem roubar o vagão
onde o guarda está.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Rat”** (fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Train Robber**, de **John Penney**, type-in **ZX81**
  em BASIC;
- revista ***ZX Computing***, edição de
  **dezembro de 1982/janeiro de 1983**, página **86**;
- a lista de type-ins ZX80/81 da revista marca o programa
  como COMP 81 (ZX81), gênero jogo, linguagem BASIC.

Anti-duplicado: slug `train-robber`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Cover the Box (é o Shut the Box já
convertido), Tourist Trap e Shift (ZX80 no corpo da
edição), Ol' Faithful (ZX80), Fire Brigade do sumário
(no corpo é Fire Escape, já convertido), Micromouse
(= Micro-Mouse já convertido), Mad Miner e Money
Grabber (variantes já cobertas). A pasta reservada
`cogitado-crow-rat/` foi renomeada para `train-robber/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 assaltos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** escolhe a ação (**ROUBA**, **DINAMITE**,
  **SUBORNA**, **ESPERA**), **A/Z** escolhe o vagão e
  **M** (ou fogo) executa. No joystick 1, as direções e o
  fogo fazem o mesmo. A linha de mensagem mostra ação,
  vagão e butim (ex.: `ROUBA COFRE $740`).
- **5 vagões** com butim sorteado a cada assalto:
  **ouro** $300–599, **prata** $200–399, **joias**
  $250–499, **moedas** $150–299 e **cofre** $400–799.
  Roubar leva o butim todo do vagão e vale o valor
  dividido por 10 em pontos.
- O **guarda** fica sobre um vagão (marcador no teto) e
  muda de vagão a cada ação — um passo para o lado, ou
  para qualquer vagão no nível difícil. Roubar o vagão
  dele é ser preso e perder uma vida.
- **Dinamite** (2 por assalto): atordoa o guarda e
  destrói metade do butim do vagão alvo. **Suborno**:
  paga $100 do ouro já saqueado e o guarda dorme.
  **Espera** passa a vez para o guarda sair do caminho.
- **Meta:** juntar o ouro da meta antes de o trem partir.
  Fácil: $600 em 14 ações; normal: $800 em 11; difícil:
  $1.000 em 9. A meta sobe $100 a cada assalto cumprido.
  Estourar o prazo (o trem parte) ou ser preso custa uma
  vida. Fechar o assalto vale 500 mais 10 por ação
  restante.
- **Cota:** 2 assaltos (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, assaltos/cota e vidas; as
  linhas de informação mostram ouro/meta (`OURO 682/600`)
  e prazo/guarda (`TREM9 G4`, com `Z` quando o guarda
  está zonzo ou dormindo).

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; a
  mecânica detalhada do type-in não consta das
  descrições públicas consultadas, então o assalto foi
  recriado do título: 5 vagões com butim sorteado,
  guarda que muda de vagão a cada ação, dinamite,
  suborno, espera, meta de ouro com prazo em ações,
  cota de 2/3 assaltos, níveis, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/train-robber.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `train-robber.wav` / `train-robber.cas` | `train-robber-basic.wav` / `train-robber-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `train-robber-mono.wav` / `train-robber-mono.cas` | `train-robber-mono-basic.wav` / `train-robber-mono-basic.cas` |
| SG6 em blocos | `train-robber-sg6.wav` / `train-robber-sg6.cas` | `train-robber-sg6-basic.wav` / `train-robber-sg6-basic.cas` |

Na CG6, céu azul, vagões e locomotiva vermelhos, sacos de
ouro, marcadores e textos amarelos, trilhos verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `train-robber` | `$36D7` |
| `train-robber-basic` | `$38B5` |
| `train-robber-mono` | `$3677` |
| `train-robber-mono-basic` | `$3855` |
| `train-robber-sg6` | `$3669` |
| `train-robber-sg6-basic` | `$3847` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  saqueador que lê butim e posição do guarda, rouba o
  vagão mais rico sem o guarda e espera quando só resta
  o vagão dele — fecha a cota de 2 assaltos pelo teclado
  e um assalto pelo joystick 1, além de espera, dinamite
  (metade do butim), suborno de $100, pausa, cota 3 e
  derrota roubando o vagão do guarda:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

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
