# Conjecture — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 606 da frente ZX 81 - MC 1000, fila A. A frase
está escondida em pontos: escolha as letras uma a uma sem
gastar os passes.

## Origem e troca declarada

O cogitado reservado da sequência era **“Parkermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81/TS1000 confirmado ainda não
convertido:

- **Conjecture**, type-in da revista ***Synchro-Sette***,
  **vol. 2, nº 5, maio de 1983**, página **4** (revista de
  assinatura para Sinclair ZX-81 / TS-1000);
- o corpo da edição confere a mecânica: jogo de palavras
  para dois, “parecido com forca” — um jogador entra um
  grupo de palavras de até 32 caracteres, o computador
  substitui os caracteres por **pontos gráficos** e o outro
  jogador adivinha a frase **letra por letra**, com **5
  passes** permitidos; letra presente revela todas as
  ocorrências e não gasta passe, letra ausente gasta um
  passe, e chutar a frase inteira errado encerra o jogo.
  Não é Spectrum nem ZX80.

Anti-duplicado: slug `conjecture`, título, variantes com e
sem hífen e fonte revista+edição+página foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 605 e 606
reconferidas antes de finalizar — livres. A pasta reservada
`cogitado-parkermen-apprentice-rat/` foi renomeada para
`conjecture/` logo após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 frases), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **frase** aparece escondida em pontos, com uma **dica**
  de categoria (animal, comida, lugar, objeto, natureza ou
  esporte). **O/P/A/Z** move o cursor pelo quadro do
  alfabeto 13×2 (ou as direções do joystick 1) e **M** (ou
  fogo) escolhe a letra. Acerto revela todas as ocorrências
  e vale **+10 por ocorrência**; erro gasta um **passe** e
  a letra vira traço no quadro. Letra repetida não custa
  nada.
- Completar a frase fecha a rodada: **+50** mais **+20 por
  passe restante**. Zerar os passes custa uma vida e revela
  a frase.
- Nível (A): passes 7/5/4 conforme fácil/normal/difícil — o
  normal mantém os 5 passes do original — e no difícil a
  dica some (`DICA ???`).
- **Cota:** 6 frases (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, frases/cota e vidas; as linhas de
  informação mostram frase e passes (`FRASE 1 PASSES 5`),
  os erros (`ERROS X----`) e a dica.

## Adaptações declaradas

- Do original vêm a frase escondida em pontos gráficos, o
  palpite letra por letra, os 5 passes do nível normal, o
  acerto que não gasta passe e revela todas as ocorrências.
  O segundo jogador vira um banco de 24 frases em português
  com dica de categoria; a escolha da letra é por cursor no
  quadro do alfabeto (para o joystick 1 também jogar), em
  vez de digitar a frase inteira de uma vez; níveis, vidas,
  cota, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/conjecture.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `conjecture.wav` / `conjecture.cas` | `conjecture-basic.wav` / `conjecture-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `conjecture-mono.wav` / `conjecture-mono.cas` | `conjecture-mono-basic.wav` / `conjecture-mono-basic.cas` |
| SG6 em blocos | `conjecture-sg6.wav` / `conjecture-sg6.cas` | `conjecture-sg6-basic.wav` / `conjecture-sg6-basic.cas` |

Na CG6, fundo azul, frase e informações em vermelho, quadro
do alfabeto e textos em amarelo, letra errada em verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a célula do cursor, a letra
  escolhida, a frase e as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `conjecture` | `$2F9D` |
| `conjecture-basic` | `$317B` |
| `conjecture-mono` | `$2FBD` |
| `conjecture-mono-basic` | `$319B` |
| `conjecture-sg6` | `$308E` |
| `conjecture-sg6-basic` | `$326C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  frase sorteada e escolhe as letras pelo cursor — fecha a
  cota de 6 frases pelo teclado e uma frase pelo joystick 1,
  além de erro/repetida, pausa, cota 10 e derrota zerando os
  passes:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
