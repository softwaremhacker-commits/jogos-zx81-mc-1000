# U-Boat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 428 da frente ZX 81 - MC 1000: submarino em grade
20×10 que se move sob a superfície e lança torpedos para cima
contra o navio que cruza o mar, fugindo das cargas de
profundidade.

## Origem e troca declarada

O cogitado era **"The Princesses Apprentice and the Rat"**, mas
as buscas não localizaram edição ZX81/TS1000 confirmada dele,
então foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido: **U-Boat**, de
**Neil Stevens**, publicado na seção **The 1K Corral** da
revista **ZX Computing, edição de dezembro de 1983/janeiro de
1984, p. 50**. O índice de type-ins da revista classifica o
programa como jogo ZX81 em BASIC e código de máquina (código
G/1/D). É programa distinto dos outros curtos da mesma
página/seção (Snaker, Ghost Hunt, Happy Landings e Tower
Attack, já convertidos de outras entradas da mesma página).

Anti-duplicado conferido no catálogo
(`jogos-zx81-mc1000-github/CATALOGO-ZX81.md`), no `repo/` e em
todas as pastas `sequencia-*/`: slug `u-boat` e variantes
com/sem hífen, com espaço e tudo junto (`uboat`, `u boat`)
livres, sem colisão de título nem de fonte
(revista+ano+página/seção). Candidatos descartados na
investigação por já convertidos ou variante de grafia:
3-Dimensional Cubes (já convertido como Three-Dimensional
Cubes), Maths Maze (variante de Math Maze), Sinclair Snooker
(variante de Snooker), Money Grabber (variante de
Moneygrabber), Power Boat (de Powerboat) e Shoot-Out (de
Shootout). A pasta reservada
`cogitado-princesses-apprentice-rat/` só foi renomeada para
`u-boat/` após confirmar o destino livre, e a conferência foi
refeita ao final, sem colisão com pastas de outros conversores
da sequência 428.

Sem cópia de ROM, código, arte ou listagem: a mecânica foi
recriada a partir do título e da seção pública do índice, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (8 ou 12 navios afundados), **H** mostra a
  ajuda.
- Quem começa escolhe o controle, sem misturar: **ENTER** (ou
  espaço/M) começa no teclado; qualquer direção/fogo do
  **joystick 1** começa no joystick.
- Teclado: **O/P** move o submarino para esquerda/direita,
  **A/Z** sobe/desce (profundidade), **M** lança o torpedo.
  **Q é inerte no teclado** (é o "baixo" do joystick 1). No
  joystick 1: direções movem e o fogo lança o torpedo.
- O navio cruza a superfície de um lado ao outro; o torpedo
  sobe em linha reta da posição do submarino. Acertar o navio
  (centro ou ponta do casco) vale **100 pontos**, mais **10 por
  nível de profundidade** abaixo do raso e **1 ponto por
  segundo** que sobra na travessia. Torpedo que chega à
  superfície sem acertar tira **10 pontos** (sem ficar
  negativo).
- Se o navio completar a travessia e escapar, custa **1 vida**.
  No normal e no difícil o navio ainda solta **cargas de
  profundidade** quando passa perto do submarino: carga que
  acerta o submarino custa **1 vida**; no fundo, explode sem
  dano.
- Nível: navio cruza em **18 s** no fácil (sem cargas),
  **14 s** no normal (cargas lentas) e **10 s** no difícil
  (cargas rápidas).
- São **3 vidas**. Na **metade da cota** ganha-se **1 vida
  extra**. Ao cumprir a cota, bônus de **300 pontos + 100 por
  vida restante** e tela final; sem vidas, submarino perdido.
- **ESPAÇO** pausa: **ENTER** volta ao jogo, **R** recomeça,
  **T** volta ao título.
- Textos em pt-BR sem acentos. O placar mostra pontos,
  afundados/cota e vidas; as linhas de apoio mostram posição do
  navio, tempo restante, torpedos e afundados.

## Adaptações declaradas

- Mecânica recriada do título/seção: mar em grade 20×10, navio
  de 3 células cruzando a superfície, submarino de 3 células em
  4 profundidades, torpedo vertical e cargas de profundidade —
  nada disso é cópia da listagem original.
- Pontuação (100 + profundidade + tempo), penalidade de −10 por
  torpedo perdido, navio que escapa ou carga que acerta
  custando vida e cargas só no normal/difícil são adaptações do
  padrão da frente.
- Cota de 8/12 navios (B), nível mudando velocidade do navio e
  cargas (A), 3 vidas, vida extra na metade da cota e bônus de
  300 + 100/vida seguem o padrão vigente dos jogos da frente.
- Desenho próprio: ondas, navio vermelho com ponte, submarino
  amarelo com torre, bolhas e fundo verde na CG6 azul; na RG6,
  submarino vazado em preto sobre branco; na SG6, tudo em
  blocos, inclusive o placar.

## Versões e fitas

Mesmo fonte C (`src/u-boat.c`) gerando as três versões, cada
uma com a fita principal gaming/TLOAD e a reserva BASIC
LOAD+RUN — 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build:

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `u-boat.wav` / `.cas` | `u-boat-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `u-boat-mono.wav` / `.cas` | `u-boat-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `u-boat-sg6.wav` / `.cas` | `u-boat-sg6-basic.wav` / `.cas` |

Recompilar com `./build.sh` (z88dk `+mc1000` local, `-Cz--audio
-Cz--fast`); o script confere `BSS_END < $4000` nos 6 builds e
falha se estourar.

## Técnica

- Modo de jogo (gaming mode), IRQ própria, matriz de teclado
  direta via AY-3-8910 com registrador 7 reescrito a cada
  varredura, desenho incremental (só células que mudam).
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:

| Build | BSS_END |
|---|---|
| `u-boat` | `$30DE` |
| `u-boat-basic` | `$32BC` |
| `u-boat-mono` | `$309A` |
| `u-boat-mono-basic` | `$3278` |
| `u-boat-sg6` | `$3162` |
| `u-boat-sg6-basic` | `$3340` |

## Previews e testes

6 previews conferidos visualmente (jogo e título nas 3 versões):
`preview.png`, `preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke sem pokes em `tests/smoke_z80.py`, com piloto que lê a
posição do submarino e do navio das variáveis, posiciona e
atira pelas teclas: título, A/B/H, início por teclado e por
joystick, Q inerte no teclado, torpedo perdido deliberado,
acerto, piloto até a metade da cota (vida extra) e até cumprir
a cota de 8 com bônus, pausa ESPAÇO/ENTER/R/T, cota de 12,
joystick com baixo (Q) e acerto, e derrota deixando o navio
escapar até zerar as vidas. Tudo verde:

- CG6: **88/88**
- RG6: **89/89** (checagem extra preto sobre branco, +1)
- SG6: **88/88**

## Ressalvas

- O smoke em emulador não prova fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos e o placar também é em blocos;
  o EMU1000 não renderiza SG6 — usar MAME/MAME4droid ou
  hardware real para essa versão.
- As fitas foram geradas com `-Cz--fast`; em hardware real pode
  ser preciso recompilar sem essa opção se a carga falhar.
- Pasta final completa com 40 itens.
