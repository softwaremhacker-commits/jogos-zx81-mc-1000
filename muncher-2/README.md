# Muncher 2 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 429 da frente ZX 81 - MC 1000: mastigador em
labirinto 20×10 comendo pastilhas e fugindo dos fantasmas;
a pastilha grande inverte a caçada por alguns segundos.

## Origem e troca declarada

O cogitado era **"The Emperors Apprentice and the Rat"**, mas
as buscas não localizaram edição ZX81/TS1000 confirmada dele,
então foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido: **Muncher 2**,
de **Robert Turner**, publicado na revista **ZX Computing,
edição de agosto/setembro de 1983, p. 13**. O índice de
type-ins da revista classifica o programa como jogo ZX81 em
BASIC (código G/1/B). É programa distinto do **Muncher!**
comercial da Silversoft já convertido e do **Chomper
(Muncher)** de Spectrum do mesmo autor (ZX Computing,
junho/julho de 1983, p. 13).

Anti-duplicado conferido no catálogo
(`jogos-zx81-mc1000-github/CATALOGO-ZX81.md`), no `repo/` e em
todas as pastas `sequencia-*/`: slug `muncher-2` e variantes
com/sem hífen, com espaço e tudo junto (`muncher2`,
`muncher 2`) livres, sem colisão de título nem de fonte
(revista+ano+página). Candidatos descartados na investigação:
Twos Up (já convertido), Paintpad, Clearance, Cube Rotate e
Rainbow (Spectrum no corpo da edição), Stopwatch e
Ol' Faithful (ZX80) e ZX Mission (já convertido como Mission,
da mesma página da ZX Computing). A pasta reservada
`cogitado-emperors-apprentice-rat/` só foi renomeada para
`muncher-2/` após confirmar o destino livre, e a conferência
foi refeita ao final, sem colisão com pastas de outros
conversores da sequência 429.

Sem cópia de ROM, código, arte ou listagem: a mecânica foi
recriada a partir do título e do índice público, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (40 ou 60 pastilhas), **H** mostra a ajuda.
- Quem começa escolhe o controle, sem misturar: **ENTER** (ou
  espaço/M) começa no teclado; qualquer direção/fogo do
  **joystick 1** começa no joystick.
- Teclado: **O/P** move para esquerda/direita, **A/Z** sobe/
  desce, **M** dá uma arrancada na direção atual (recarga de
  2 s). **Q é inerte no teclado** (é o "baixo" do joystick 1).
  No joystick 1: direções movem e o fogo dá a arrancada.
- Pastilha comum vale **10 pontos**; a pastilha grande dos
  cantos vale **50** e deixa os fantasmas assustados por
  **8 segundos** — nesse tempo, encostar num fantasma o come
  por **200 pontos** e ele renasce no centro. Fora do poder,
  fantasma que encosta custa **1 vida** e as posições recomeçam
  (as pastilhas já comidas ficam comidas). Se o labirinto
  esvaziar, ele é refeito cheio.
- Nível: **fácil** tem 2 fantasmas lentos, **normal** tem 3 e
  **difícil** tem 3 rápidos. Os fantasmas perseguem o
  mastigador pelo caminho mais curto aparente; assustados,
  fogem e andam mais devagar.
- São **3 vidas**. Na **metade da cota** ganha-se **1 vida
  extra**. Ao cumprir a cota, bônus de **300 pontos + 100 por
  vida restante** e tela final; sem vidas, pego pelos
  fantasmas.
- **ESPAÇO** pausa: **ENTER** volta ao jogo, **R** recomeça,
  **T** volta ao título.
- Textos em pt-BR sem acentos. O placar mostra pontos,
  pastilhas/cota e vidas; as linhas de apoio mostram número
  de fantasmas, segundos de poder restantes, pastilhas que
  restam no labirinto e o número do labirinto.

## Adaptações declaradas

- Mecânica recriada do título: labirinto aberto 20×10 com
  blocos de parede, pastilhas em quase todo o caminho, 4
  pastilhas grandes nos cantos e fantasmas que perseguem —
  nada disso é cópia da listagem original.
- Pontuação (10/50/200), poder de 8 s, arrancada com recarga,
  renascimento do fantasma comido no centro e labirinto
  refeito ao esvaziar são adaptações do padrão da frente.
- Cota de 40/60 pastilhas (B), nível mudando número e
  velocidade dos fantasmas (A), 3 vidas, vida extra na metade
  da cota e bônus de 300 + 100/vida seguem o padrão vigente
  dos jogos da frente.
- Desenho próprio: paredes verdes, mastigador e pastilhas
  amarelos e fantasmas vermelhos sobre fundo azul na CG6; na
  RG6, tudo em preto sobre branco com paredes vazadas; na
  SG6, tudo em blocos, inclusive o placar.

## Versões e fitas

Mesmo fonte C (`src/muncher-2.c`) gerando as três versões,
cada uma com a fita principal gaming/TLOAD e a reserva BASIC
LOAD+RUN — 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build:

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `muncher-2.wav` / `.cas` | `muncher-2-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `muncher-2-mono.wav` / `.cas` | `muncher-2-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `muncher-2-sg6.wav` / `.cas` | `muncher-2-sg6-basic.wav` / `.cas` |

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
| `muncher-2` | `$34F3` |
| `muncher-2-basic` | `$36D1` |
| `muncher-2-mono` | `$34F8` |
| `muncher-2-mono-basic` | `$36D6` |
| `muncher-2-sg6` | `$3573` |
| `muncher-2-sg6-basic` | `$3751` |

## Previews e testes

6 previews conferidos visualmente (jogo e título nas 3 versões):
`preview.png`, `preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke sem pokes em `tests/smoke_z80.py`, com piloto que lê a
grade e as pastilhas das variáveis e navega por busca em
largura até a pastilha mais próxima, só pelas teclas: título,
A/B/H, início por teclado e por joystick, Q inerte no teclado,
arrancada, piloto comendo até a metade da cota (vida extra) e
até cumprir a cota de 40 com bônus, pausa ESPAÇO/ENTER/R/T,
cota de 60, joystick com baixo (Q) e piloto comendo, e derrota
ficando parado até os fantasmas zerarem as vidas. Tudo verde:

- CG6: **86/86**
- RG6: **87/87** (checagem extra preto sobre branco, +1)
- SG6: **86/86**

## Ressalvas

- O smoke em emulador não prova fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos e o placar também é em blocos;
  o EMU1000 não renderiza SG6 — usar MAME/MAME4droid ou
  hardware real para essa versão.
- As fitas foram geradas com `-Cz--fast`; em hardware real pode
  ser preciso recompilar sem essa opção se a carga falhar.
- Pasta final completa com 40 itens.
