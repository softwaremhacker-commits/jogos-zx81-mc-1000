# Psymon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 583 da frente ZX 81 - MC 1000. Quatro blocos
acendem numa sequência cada vez maior — memorize a ordem e
repita apertando os blocos certos antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Kalamamen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico/type-in ZX81
confirmado ainda não convertido:

- **Psymon**, de **Stephen Proctor**, type-in para **ZX81**
  na seção **Follow Me** da revista ***ZX Computing***,
  **junho/julho de 1984**, **p. 138**;
- o índice de type-ins da revista cataloga o programa como
  `[G/1/B]` (jogo / ZX81 / BASIC) — corpo conferido no
  índice, não é Spectrum nem ZX80;
- a mecânica recriada é a do título/seção pública: seguir
  (memorizar e repetir) a sequência que acende.

Anti-duplicado: slug `psymon`, título e fonte+edição+página
foram conferidos nos três catálogos da frente, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. Candidatos descartados por
colisão/armadilha: **Micromouse** (ZX Computing, verão de
1982, p. 49) colide com o **Micro-Mouse** já convertido;
**Tourist Trap** e **One Armed Bandit**, da mesma revista,
são de **ZX80** no corpo do índice, não ZX81. A pasta
reservada `cogitado-kalamamen-apprentice-rat/` foi renomeada
para `psymon/` imediatamente após confirmar que o destino
estava livre, e as pastas das sequências 583/584 foram
reconferidas antes de finalizar, sem slug igual de outro
conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título/descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 sequências), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra **“OLHE E MEMORIZE”**: os quatro
  blocos (**VERDE**, **OURO**, **RUBI** e **LISTRA**)
  acendem um a um na ordem da sequência. Depois,
  **“SUA VEZ REPITA”**: mova o cursor com **O/P** e
  **A/Z** (no joystick 1, as direções) e aperte **M** (ou
  fogo) em cada bloco, na mesma ordem. O bloco sob o
  cursor ganha moldura cheia e o rótulo embaixo leva `>`.
- **Nível fácil:** sequência inicial de 3, acende devagar,
  30 s para repetir. **Normal:** inicial de 4, 25 s.
  **Difícil:** inicial de 5, acende rápido, 20 s. Cada
  sequência completa alonga a próxima em 1 (até 14).
- Bloco certo vale **10**; fechar a sequência vale
  **50 + 25 por nível + segundos restantes**. Bloco errado
  ou tempo esgotado custa uma vida e mostra o bloco que
  era (“ERA RUBI”, por exemplo), acendendo-o.
- **Cota:** 6 sequências (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, sequências/cota e vidas, o tempo
  e o comprimento da sequência (`TEMPO 29 SEQ 3`).

## Adaptações declaradas

- Os quatro blocos são próprios: VERDE, OURO (amarelo),
  RUBI (vermelho) e LISTRA (listrado verde/ouro, pois a
  paleta CG6 de quatro cores já usa o azul no fundo);
  bloco aceso fica amarelo sólido nas versões coloridas.
  Do original vêm o nome, a seção Follow Me e a ideia de
  seguir a sequência que acende.
- Relógio por sequência, pontos, vidas, cota, vida extra
  na metade e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/psymon.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `psymon.wav` / `psymon.cas` | `psymon-basic.wav` / `psymon-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `psymon-mono.wav` / `psymon-mono.cas` | `psymon-mono-basic.wav` / `psymon-mono-basic.cas` |
| SG6 em blocos | `psymon-sg6.wav` / `psymon-sg6.cas` | `psymon-sg6-basic.wav` / `psymon-sg6-basic.cas` |

Na CG6, fundo azul, blocos verde, ouro, rubi e listrado
verde/ouro, bloco aceso e moldura do cursor amarelos. Na
RG6, blocos pretos sobre fundo branco, distinguidos pela
posição e pelo rótulo. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os rótulos em fonte de blocos 3×5; na SG6 a cor é por byte
compartilhado entre elementos vizinhos, então blocos
encostados na moldura do cursor podem puxar a cor dela —
posição e rótulo continuam valendo.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `psymon` | `$3209` |
| `psymon-basic` | `$33E7` |
| `psymon-mono` | `$319A` |
| `psymon-mono-basic` | `$3378` |
| `psymon-sg6` | `$3295` |
| `psymon-sg6-basic` | `$3473` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/bloco esperado, espera a sequência acender,
  repete certo e errado de propósito, fecha a cota de 6
  sequências pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
