# Peeking and Poking — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 427 da frente ZX 81 - MC 1000: ler e gravar bytes na
memória — ponteiro que se move célula a célula sobre o mapa da
placa e POKE no endereço pedido do bloco de memória 3×3.

## Origem e troca declarada

O cogitado era **"The Barons Apprentice and the Rat"**, mas as
buscas não localizaram edição ZX81/TS1000 confirmada dele (é
conto/fábula, sem jogo ZX81 distinto), então foi substituído,
conforme a regra da frente, por um título ZX81 confirmado ainda
não convertido: **Peeking and Poking**, capítulo de **Usborne
Introduction to Machine Code for Beginners**, de **Lisa Watts e
Mike Wharton (Usborne, 1983), pp. 12–13**. O livro é voltado a
computadores com Z80 (ZX81 e Spectrum) e o capítulo ensina a ler
bytes da memória com PEEK e a gravar com POKE.

Anti-duplicado conferido no catálogo
(`jogos-zx81-mc1000-github/CATALOGO-ZX81.md`), no `repo/` e em
todas as pastas `sequencia-*/`: slug `peeking-and-poking` e
variantes com/sem hífen, com espaço e tudo junto
(`peekingandpoking`) livres, sem colisão de título nem de fonte
(livro+ano+páginas; nenhum outro capítulo convertido usa as
pp. 12–13 desse livro). Poker, já convertido, é outro jogo. A
pasta reservada `cogitado-barons-apprentice-rat/` só foi renomeada
para `peeking-and-poking/` após confirmar o destino livre, e a
conferência foi refeita ao final, sem colisão com pastas de
outros conversores da sequência 427.

Sem cópia de ROM, código, arte ou listagem: a mecânica foi
recriada a partir do título do capítulo, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (10 ou 15 bytes gravados), **H** mostra a ajuda.
- Quem começa escolhe o controle, sem misturar: **ENTER** (ou
  espaço/M) começa no teclado; qualquer direção/fogo do
  **joystick 1** começa no joystick.
- Teclado: **O/P** move o ponteiro para esquerda/direita, **A/Z**
  sobe/desce, **M** faz o POKE. **Q é inerte no teclado** (é o
  "baixo" do joystick 1). No joystick 1: direções movem o
  ponteiro e o fogo faz o POKE.
- A linha de apoio mostra o endereço pedido e o byte a gravar
  (`END x/y Bbyte Ttempo`). O bloco 3×3 vale por posição: canto
  **10**, cruz **30**, endereço exato (centro) **50**, mais **1
  ponto por segundo** que sobra no tempo do bloco. POKE fora do
  bloco tira **5 pontos** (sem ficar negativo) e o bloco continua
  lá.
- Cada bloco tem tempo: **12 s** no fácil, **9 s** no normal e
  **6 s** no difícil. Se o tempo acabar, custa **1 vida**. No
  difícil, o bloco ainda anda de lado enquanto o tempo corre.
- São **3 vidas**. Na **metade da cota** ganha-se **1 vida
  extra**. Ao cumprir a cota, bônus de **300 pontos + 100 por
  vida restante** e tela final; sem vidas, fim da memória.
- **ESPAÇO** pausa: **ENTER** volta ao jogo, **R** recomeça,
  **T** volta ao título.
- Textos em pt-BR sem acentos. O placar mostra pontos,
  bytes/cota e vidas; as linhas de apoio mostram endereço, byte,
  tempo restante, POKEs e endereços exatos.

## Adaptações declaradas

- Mecânica recriada do título do capítulo: mapa de memória em
  grade 20×10 com chips, células RAM, barramento e bloco 3×3 em
  posição aleatória, ponteiro célula a célula — nada disso é
  cópia de listagem ou arte do livro.
- Pontuação por posição (10/30/50), bônus de tempo, penalidade
  de −5 por POKE errado, tempo esgotado custando vida e bloco
  móvel no nível difícil são adaptações do padrão da frente.
- Cota de 10/15 bytes (B), nível mudando o tempo do bloco (A),
  3 vidas, vida extra na metade da cota e bônus de
  300 + 100/vida seguem o padrão vigente dos jogos da frente.
- Desenho próprio: placa verde com chips e bloco
  vermelho/amarelo na CG6; na RG6, bloco vazado em preto sobre
  branco; na SG6, tudo em blocos, inclusive o placar.

## Versões e fitas

Mesmo fonte C (`src/peeking-and-poking.c`) gerando as três
versões, cada uma com a fita principal gaming/TLOAD e a reserva
BASIC LOAD+RUN — 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build:

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `peeking-and-poking.wav` / `.cas` | `peeking-and-poking-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `peeking-and-poking-mono.wav` / `.cas` | `peeking-and-poking-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `peeking-and-poking-sg6.wav` / `.cas` | `peeking-and-poking-sg6-basic.wav` / `.cas` |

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
| `peeking-and-poking` | `$3085` |
| `peeking-and-poking-basic` | `$3263` |
| `peeking-and-poking-mono` | `$3083` |
| `peeking-and-poking-mono-basic` | `$3261` |
| `peeking-and-poking-sg6` | `$311B` |
| `peeking-and-poking-sg6-basic` | `$32F9` |

## Previews e testes

6 previews conferidos visualmente (jogo e título nas 3 versões):
`preview.png`, `preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke sem pokes no binário em `tests/smoke_z80.py`, com piloto
que lê a posição do ponteiro e do bloco das variáveis e joga
pelas teclas: título, A/B/H, início por teclado e por joystick,
Q inerte no teclado, POKE errado deliberado, endereço exato,
piloto até a metade da cota (vida extra) e até cumprir a cota de
10 com bônus, pausa ESPAÇO/ENTER/R/T, cota de 15, joystick com
baixo (Q) e acerto, e derrota deixando o tempo acabar até zerar
as vidas. Tudo verde:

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
