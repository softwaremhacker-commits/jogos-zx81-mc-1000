# Spider — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 427 da frente ZX 81 - MC 1000: a aranha anda pela teia
em grade 20×10 apanhando moscas antes que fujam, fugindo da
vespa que patrulha os fios.

## Origem e troca declarada

O cogitado era **"The Dukes Apprentice and the Rat"**, mas as
buscas não localizaram edição ZX81/TS1000 confirmada dele, então
foi substituído, conforme a regra da frente, por um type-in ZX81
confirmado ainda não convertido: **Spider**, de **Nicholas
Wilding**, publicado na seção **Spider's Web** da revista **ZX
Computing, edição de outubro/novembro de 1983, p. 98**. O índice
de type-ins da revista classifica o programa como jogo ZX81 em
BASIC (código G/1/B).

Anti-duplicado conferido no catálogo
(`jogos-zx81-mc1000-github/CATALOGO-ZX81.md`), no `repo/` e em
todas as pastas `sequencia-*/`: slug `spider` e variantes com/sem
hífen, com espaço e tudo junto livres, sem colisão de título nem
de fonte (revista+ano+página/seção). Spider Attack, Spider-Dan,
Spider Domain, Spiderwoman e Harriet Dodges the Spiders já
convertidos são outros jogos. Candidatos descartados na
investigação: Patience não é edição ZX81 distinta do Solitaire já
convertido; Snaker foi rejeitado por variante de Snake;
Micromouse, por Micro-Mouse já convertido. A pasta reservada
`cogitado-dukes-apprentice-rat/` só foi renomeada para `spider/`
após confirmar o destino livre, e a conferência foi refeita ao
final, sem colisão com pastas de outros conversores da
sequência 427.

Sem cópia de ROM, código, arte ou listagem: a mecânica foi
recriada a partir do título e da seção pública do índice, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (8 ou 12 moscas), **H** mostra a ajuda.
- Quem começa escolhe o controle, sem misturar: **ENTER** (ou
  espaço/M) começa no teclado; qualquer direção/fogo do
  **joystick 1** começa no joystick.
- Teclado: **O/P** anda para esquerda/direita, **A/Z** sobe/desce,
  **M** lança a teia. **Q é inerte no teclado** (é o "baixo" do
  joystick 1). No joystick 1: direções andam e o fogo lança a
  teia.
- Andar até a mosca a apanha. A teia apanha à distância se a
  mosca estiver na mesma linha ou coluna, a até **2 casas**.
  Mosca comum vale **30**, a **dourada** (cada 4ª) vale **80**,
  mais **1 ponto por segundo** que sobra no tempo da mosca e
  **10** se apanhada na teia. Teia no vazio tira **5 pontos**
  (sem ficar negativo).
- Cada mosca tem tempo para ser apanhada: **12 s** no fácil,
  **9 s** no normal e **6 s** no difícil. Se o tempo acabar, a
  mosca foge e custa **1 vida**. A **vespa** patrulha a teia de
  um lado ao outro (mais rápida nos níveis altos) e a picada
  também custa **1 vida**.
- São **3 vidas**. Na **metade da cota** ganha-se **1 vida
  extra**. Ao cumprir a cota, bônus de **300 pontos + 100 por
  vida restante** e tela final; sem vidas, fim da caçada.
- **ESPAÇO** pausa: **ENTER** volta ao jogo, **R** recomeça,
  **T** volta ao título.
- Textos em pt-BR sem acentos. O placar mostra pontos,
  moscas/cota e vidas; as linhas de apoio mostram posição da
  mosca, tempo restante, teias lançadas e moscas douradas.

## Adaptações declaradas

- Mecânica recriada do título/seção: teia em grade 20×10 com
  fios verticais e horizontais, aranha célula a célula, mosca em
  posição aleatória — nada disso é cópia da listagem original.
- Mosca dourada a cada 4ª, teia a até 2 casas alinhada, bônus de
  tempo, penalidade de −5 por teia no vazio, fuga da mosca e
  picada da vespa custando vida são adaptações do padrão da
  frente.
- Cota de 8/12 moscas (B), nível mudando o tempo da mosca e a
  velocidade da vespa (A), 3 vidas, vida extra na metade da cota
  e bônus de 300 + 100/vida seguem o padrão vigente dos jogos da
  frente.
- Desenho próprio: teia amarela sobre fundo azul, mosca verde,
  dourada amarela e vespa vermelha na CG6; na RG6, tudo em preto
  sobre branco; na SG6, tudo em blocos, inclusive o placar.

## Versões e fitas

Mesmo fonte C (`src/spider.c`) gerando as três versões, cada uma
com a fita principal gaming/TLOAD e a reserva BASIC LOAD+RUN —
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build:

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spider.wav` / `.cas` | `spider-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `spider-mono.wav` / `.cas` | `spider-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `spider-sg6.wav` / `.cas` | `spider-sg6-basic.wav` / `.cas` |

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
| `spider` | `$3136` |
| `spider-basic` | `$3314` |
| `spider-mono` | `$3136` |
| `spider-mono-basic` | `$3314` |
| `spider-sg6` | `$31CB` |
| `spider-sg6-basic` | `$33A9` |

## Previews e testes

6 previews conferidos visualmente (jogo e título nas 3 versões):
`preview.png`, `preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke sem pokes em `tests/smoke_z80.py`, com piloto que lê a
posição da aranha e da mosca das variáveis e anda pelas teclas:
título, A/B/H, início por teclado e por joystick, Q inerte no
teclado, teia no vazio deliberada, primeira mosca, piloto até a
metade da cota (vida extra e mosca dourada) e até cumprir a cota
de 8 com bônus, pausa ESPAÇO/ENTER/R/T, cota de 12, joystick com
baixo (Q) e mosca apanhada, e derrota deixando as moscas fugirem
até zerar as vidas. Tudo verde:

- CG6: **89/89**
- RG6: **90/90** (checagem extra preto sobre branco, +1)
- SG6: **89/89**

## Ressalvas

- O smoke em emulador não prova fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos e o placar também é em blocos;
  o EMU1000 não renderiza SG6 — usar MAME/MAME4droid ou hardware
  real para essa versão.
- As fitas foram geradas com `-Cz--fast`; em hardware real pode
  ser preciso recompilar sem essa opção se a carga falhar.
- Pasta final completa com 40 itens.
