# Target Practice — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 426 da frente ZX 81 - MC 1000: tiro ao alvo em campo
aberto, com mira que se move célula a célula e alvo concêntrico
3×3 que aparece em posição aleatória sobre um poste, atrás da
cerca.

## Origem e troca declarada

O cogitado era **"The Pages Apprentice and the Rat"**, mas as
buscas não localizaram edição ZX81/TS1000 confirmada dele, então
foi substituído, conforme a regra da frente, por um type-in ZX81
confirmado ainda não convertido: **Target Practice**, de
**Dominic Carter**, publicado na seção **The 1K Corral** da
revista **ZX Computing, edição de agosto/setembro de 1984,
p. 101**. O índice de type-ins da revista classifica o programa
como jogo ZX81 em BASIC (código G/1/B). É programa distinto dos
outros curtos da mesma página/seção.

Anti-duplicado conferido no catálogo
(`jogos-zx81-mc1000-github/CATALOGO-ZX81.md`), no `repo/` e em
todas as pastas `sequencia-*/`: slug `target-practice` e variantes
com/sem hífen, com espaço e tudo junto (`targetpractice`) livres,
sem colisão de título nem de fonte (revista+ano+página/seção).
Target (On Target), Gunsight, Sharpshooter e Shootout já
convertidos são outros jogos. Candidatos descartados na
investigação: Ol' Faithful e Stopwatch são de ZX80 no corpo da
edição; Clobber Castle, Clearance, Generate/Graphic Generator e
Cube Rotate são de Spectrum; Alphabet Sort já foi convertido
como Alphabetical Sorting; Snaker foi rejeitado por variante de
Snake. A pasta reservada `cogitado-pages-apprentice-rat/` só foi
renomeada para `target-practice/` após confirmar o destino livre,
e a conferência foi refeita ao final, sem colisão com pastas de
outros conversores da sequência 426.

Sem cópia de ROM, código, arte ou listagem: a mecânica foi
recriada a partir do título e da seção pública do índice, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (10 ou 15 acertos), **H** mostra a ajuda.
- Quem começa escolhe o controle, sem misturar: **ENTER** (ou
  espaço/M) começa no teclado; qualquer direção/fogo do
  **joystick 1** começa no joystick.
- Teclado: **O/P** move a mira para esquerda/direita, **A/Z**
  sobe/desce, **M** atira. **Q é inerte no teclado** (é o
  "baixo" do joystick 1). No joystick 1: direções movem a mira e
  o fogo atira.
- O alvo 3×3 vale por anel: canto (anel externo) **10**, cruz
  (anel médio) **30**, centro **50**, mais **1 ponto por segundo**
  que sobra no tempo do alvo. Errar o alvo tira **5 pontos**
  (sem ficar negativo) e o alvo continua lá.
- Cada alvo tem tempo para ser acertado: **12 s** no fácil,
  **9 s** no normal e **6 s** no difícil. Se o tempo acabar, o
  alvo "foge" e custa **1 vida**. No difícil, o alvo ainda anda
  de lado enquanto o tempo corre.
- São **3 vidas**. Na **metade da cota** ganha-se **1 vida
  extra**. Ao cumprir a cota, bônus de **300 pontos + 100 por
  vida restante** e tela final; sem vidas, fim do treino.
- **ESPAÇO** pausa: **ENTER** volta ao jogo, **R** recomeça,
  **T** volta ao título.
- Textos em pt-BR sem acentos. O placar mostra pontos,
  acertos/cota e vidas; as linhas de apoio mostram posição do
  alvo, tempo restante, tiros e centros acertados.

## Adaptações declaradas

- Mecânica recriada do título/seção: campo de tiro em grade
  20×10, alvo concêntrico 3×3 em posição aleatória, mira célula
  a célula — nada disso é cópia da listagem original.
- Pontuação por anel (10/30/50), bônus de tempo, penalidade de
  −5 por erro, expiração do alvo custando vida e alvo móvel no
  nível difícil são adaptações do padrão da frente.
- Cota de 10/15 acertos (B), nível mudando o tempo do alvo (A),
  3 vidas, vida extra na metade da cota e bônus de
  300 + 100/vida seguem o padrão vigente dos jogos da frente.
- Desenho próprio: céu com nuvens, cerca, chão, poste e alvo em
  vermelho/amarelo na CG6; na RG6, anéis vazados em preto sobre
  branco; na SG6, tudo em blocos, inclusive o placar.

## Versões e fitas

Mesmo fonte C (`src/target-practice.c`) gerando as três versões,
cada uma com a fita principal gaming/TLOAD e a reserva
BASIC LOAD+RUN — 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build:

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `target-practice.wav` / `.cas` | `target-practice-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `target-practice-mono.wav` / `.cas` | `target-practice-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `target-practice-sg6.wav` / `.cas` | `target-practice-sg6-basic.wav` / `.cas` |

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
| `target-practice` | `$2FA4` |
| `target-practice-basic` | `$3182` |
| `target-practice-mono` | `$2FA2` |
| `target-practice-mono-basic` | `$3180` |
| `target-practice-sg6` | `$303A` |
| `target-practice-sg6-basic` | `$3218` |

## Previews e testes

6 previews conferidos visualmente (jogo e título nas 3 versões):
`preview.png`, `preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke sem pokes em `tests/smoke_z80.py`, com piloto que lê a
posição da mira e do alvo das variáveis, mira e atira pelas
teclas: título, A/B/H, início por teclado e por joystick, Q
inerte no teclado, erro deliberado, acerto no centro, piloto até
a metade da cota (vida extra) e até cumprir a cota de 10 com
bônus, pausa ESPAÇO/ENTER/R/T, cota de 15, joystick com baixo
(Q) e acerto, e derrota deixando o alvo expirar até zerar as
vidas. Tudo verde:

- CG6: **88/88**
- RG6: **89/89** (checagem extra preto sobre branco, +1)
- SG6: **88/88**

## Ressalvas

- O smoke em emulador não prova fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos e o placar também é em blocos;
  o EMU1000 não renderiza SG6 — usar MAME/MAME4droid ou hardware
  real para essa versão.
- As fitas foram geradas com `-Cz--fast`; em hardware real pode
  ser preciso recompilar sem essa opção se a carga falhar.
- Pasta final completa com 40 itens.
