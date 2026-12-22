# Tay Bridge Disaster — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 417 da frente ZX 81 - MC 1000. Noite de
tempestade sobre o rio Tay, em 1879: você é o inspetor
que corre pelo tabuleiro da ponte reforçando as vigas
com rebites, enquanto as rajadas de vento afrouxam as
seções e o trem se aproxima. Se uma seção zerada ficar
sob a locomotiva, a ponte cai.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Giants
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Tay Bridge Disaster**, de **Nick Telfer**;
- revista ***ZX Computing***, edição de **dezembro de
  1982/janeiro de 1983**, página **87**, na seção
  “Train entries steam in” (entradas de trem da edição,
  cada uma com título e autor próprios);
- o índice de type-ins da revista marca o programa
  como jogo ZX81 em BASIC.

Anti-duplicado: slug `tay-bridge-disaster`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres (`bridge`, `bridgehead` e
`london-bridge` são outros jogos, já convertidos). A
pasta reservada `cogitado-giants-apprentice-rat/` foi
renomeada para `tay-bridge-disaster/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do tema
público — a queda da ponte do Tay na tempestade de
1879 —, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (3 ou 5 travessias),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** anda pelo tabuleiro e **M** (ou fogo) repara
  a seção sob os pés, gastando **1 rebite** (+15
  pontos). No joystick 1, esquerda/direita e fogo
  fazem o mesmo.
- A ponte tem **10 seções** com integridade de **0 a
  3**, desenhadas nas vigas sob o tabuleiro: viga
  dupla é seção forte, viga fina é seção fraca e
  ruptura é seção zerada. A linha de informação mostra
  a contagem do trem (`TREM EM 7`, ou `TREM NA
  PONTE!`) e rebites/seção/integridade (`REB 5 SEC
  9/2`).
- **Rajadas de vento** danificam uma seção ao acaso
  (a mensagem avisa qual: `RAJADA! SEC 4`). Começa-se
  cada rodada com **6 rebites** (teto 9); quando eles
  baixam a 2 ou menos, uma **caixa** surge no
  tabuleiro e pegá-la dá **+4 rebites**.
- Quando a espera acaba, o **trem atravessa** a ponte.
  Se a seção sob a locomotiva estiver em **0**, a
  ponte cai e custa uma vida. Trem que passa vale
  **200 pontos mais 20 por ponto da menor integridade**
  e fecha a rodada; nas rodadas seguintes a ponte já
  começa um pouco mais fraca.
- **Nível (A):** espera do trem de 300/240/180
  quadros, rajada a cada 110/85/60 quadros e trem
  andando a cada 9/7/6 quadros (fácil/normal/difícil).
- **Cota:** 3 travessias (padrão) ou 5. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, travessias/cota e vidas.

## Adaptações declaradas

- Do type-in vêm o título, o tema do desastre da
  ponte do Tay e o trem na tempestade. O inspetor
  correndo pelo tabuleiro, as 10 seções de
  integridade 0–3, os rebites e caixas, as rajadas
  que danificam uma seção ao acaso, a espera contada
  do trem, os níveis, a cota de 3/5 travessias, as
  vidas, os pontos e os bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/tay-bridge-disaster.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tay-bridge-disaster.wav` / `tay-bridge-disaster.cas` | `tay-bridge-disaster-basic.wav` / `tay-bridge-disaster-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tay-bridge-disaster-mono.wav` / `tay-bridge-disaster-mono.cas` | `tay-bridge-disaster-mono-basic.wav` / `tay-bridge-disaster-mono-basic.cas` |
| SG6 em blocos | `tay-bridge-disaster-sg6.wav` / `tay-bridge-disaster-sg6.cas` | `tay-bridge-disaster-sg6-basic.wav` / `tay-bridge-disaster-sg6-basic.cas` |

Na CG6, noite azul, tabuleiro e textos amarelos,
torres, vigas e trem vermelhos, água verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da
  cena 20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `tay-bridge-disaster` | `$3432` |
| `tay-bridge-disaster-basic` | `$3610` |
| `tay-bridge-disaster-mono` | `$33D0` |
| `tay-bridge-disaster-mono-basic` | `$35AE` |
| `tay-bridge-disaster-sg6` | `$338E` |
| `tay-bridge-disaster-sg6-basic` | `$356C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  inspetor que lê as integridades, reforça a seção
  mais fraca, busca a caixa quando os rebites acabam
  e espera a travessia — fecha a cota de 3 travessias
  pelo teclado e uma pelo joystick 1, além de reparo,
  pausa, cota 5 e derrota com o inspetor parado no
  difícil:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre
    branco);
  - SG6: **96/96**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
