# Goalkeeper — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Você é o goleiro na boca do gol, à esquerda da tela. Vinte bolas
são chutadas uma a uma da direita: suba, desça, adiante-se e
mergulhe para defender. Cada série tem 20 chutes e uma meta de
defesas; cumprir a cota de séries vencidas fecha o jogo.

## Origem e troca declarada

- Cogitado da sequência 344: a fábula de Esopo **"The Bear and
  the Ass"**. Não foi localizada edição ZX81/TS1000 confirmada do
  cogitado (busca web em 20/12/2026: só a fábula e títulos
  Spectrum sem relação). Vale a troca declarada.
- Substituto: **Goalkeeper**, de **R Gill**, type-in ZX81 na
  revista **ZX Computing**, edição de **outubro/novembro de
  1983**, **página 47**, seção **"The 1K Corral"**.
- Corpo da edição conferido no texto digitalizado
  (archive.org): o sumário anuncia "A great little collection of
  1K ZX81 games" e o corpo traz, sob "1K ZX81 GAMES", o título,
  o autor e a descrição da mecânica — goleiro na boca do gol à
  esquerda, 20 bolas chutadas uma a uma, tecla 6 desce e 7 sobe,
  +2 por defesa e −2 por gol, placar final de 40. A lista de
  type-ins da revista confirma jogo/ZX81/BASIC.
- Anti-duplicado conferido em 20/12/2026: título, slug
  `goalkeeper` e fonte (ZX Computing out/nov 1983, p. 47) livres
  no catálogo, em `repo/` e em todas as sequências, incluindo
  variantes com/sem hífen.
- Nenhuma listagem, código ou arte do original foi copiada; a
  mecânica foi recriada a partir da descrição pública, com as
  adaptações declaradas abaixo.

## Como jogar

- **Título:** A muda o nível (fácil/normal/difícil), B muda a
  cota (1 ou 2 séries vencidas), H abre a ajuda. ENTER/M/ESPAÇO
  começa no teclado; fogo ou direções do joystick 1 começam no
  joystick. Quem começa escolhe o controle, sem misturar.
- **Teclado:** A sobe, Z desce, O recua e P adianta o goleiro,
  M mergulha. Q é inerte no teclado (é o "baixo" do joystick 1).
- **Joystick 1:** cima/baixo move, esquerda/direita recua ou
  adianta, fogo mergulha.
- **Pausa:** ESPAÇO abre; ENTER volta, R recomeça, T volta ao
  título.
- A bola vem em altura variada; de vez em quando vem uma
  **bomba**, um passo mais rápida. No normal e no difícil, o
  **efeito** pode mudar a fileira da bola no meio do voo.
- **Defesa:** 20 pontos, +10 por casa adiantada do goleiro e
  +10 se defender mergulhando. O mergulho cobre também a
  fileira de cima e a de baixo por instantes, com recarga.
- **Gol sofrido:** −20 pontos (o placar não fica negativo).
- A linha **ORIG** mostra a contabilidade do original: +2 por
  defesa, −2 por gol, placar da série de 40.
- **Meta da série:** 10 defesas no fácil, 12 no normal, 14 no
  difícil, em 20 chutes. A série fecha nos 20 chutes ou quando
  a meta fica impossível. Série perdida custa uma das 3 vidas.
- **Metade da cota** dá vida extra (na cota de 1 série, metade
  da meta de defesas; na de 2, a primeira série vencida).
  Cumprir a cota dá bônus de **300 + 100 por vida** restante.
- A barra sob o campo marca os 20 chutes: defesa cheia, gol
  em destaque, chute por vir apagado.

## Adaptações declaradas

- A/Z e O/P no lugar das teclas 6/7 do original; mergulho com
  M ou fogo; adiantar o goleiro vale bônus; bomba ocasional;
  efeito na bola no normal e no difícil.
- Níveis A com velocidade da bola e meta de defesas por série;
  cota B de 1 ou 2 séries vencidas; 3 vidas (série perdida
  custa vida); vida extra na metade da cota; bônus
  300 + 100/vida; ajuda H; pausa no ESPAÇO; placar, linhas de
  informação e barra de chutes.
- Os 20 chutes, o +2/−2 e o placar de 40 do original ficam
  preservados na linha ORIG.
- Na SG6, torcida e linhas da área são omitidas para os blocos
  não poluírem a cena.

## Versões e fitas

Mesmo fonte C (`src/goalkeeper.c`), três variantes de vídeo,
cada uma com fita principal gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, `.bin` e `.map` de
cada build. Recompila com `./build.sh` (z88dk `+mc1000` local
do Freeway, `-Cz--audio -Cz--fast`).

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `goalkeeper.wav` / `.cas` | `goalkeeper-basic.wav` / `.cas` |
| RG6 fiel preto sobre branco (`-DMONO`) | `goalkeeper-mono.wav` / `.cas` | `goalkeeper-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `goalkeeper-sg6.wav` / `.cas` | `goalkeeper-sg6-basic.wav` / `.cas` |

## Técnica

Modo de jogo, IRQ própria, matriz de teclado direta pelo
AY-3-8910 com reg7 reescrito, desenho incremental em grade
20×10, textos em pt-BR sem acentos. `BSS_END < $4000`
conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| goalkeeper | $341F |
| goalkeeper-basic | $35FD |
| goalkeeper-mono | $33A8 |
| goalkeeper-mono-basic | $3586 |
| goalkeeper-sg6 | $3126 |
| goalkeeper-sg6-basic | $3304 |

## Previews e testes

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, pilotando o goleiro de
verdade (segue a fileira da bola para defender, foge dela para
sofrer gol, mergulha, pausa ENTER/R/T, metade da cota com vida
extra, cota com bônus, derrota perdendo as 3 séries, teclado e
joystick, Q inerte):

- CG6: **86/86 OK**
- RG6: **87/87 OK** (checagem extra de preto sobre branco)
- SG6: **86/86 OK**

## Ressalvas

- O smoke em emulador não prova fita, som nem hardware real.
- A SG6 é tela cheia em blocos; o EMU1000 não renderiza SG6 —
  usar MAME/MAME4droid para essa variante.
- As fitas foram geradas com `-Cz--fast`; em hardware real,
  se a carga falhar, recompilar sem essa opção.
- Pasta final com 40 itens, sem `__pycache__`.
