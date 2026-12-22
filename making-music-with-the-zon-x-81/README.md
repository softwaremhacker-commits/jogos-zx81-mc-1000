# Making Music with the ZON X-81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 620 da frente ZX 81 - MC 1000, fila A. Quiz de
4 cartões sobre o gerador de som ZON X-81: acerte o cartão
com o valor certo antes que o tempo da pergunta acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Wray Men /
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Making Music with the ZON X-81**, type-in
  **ZX81/TS1000** da revista ***SYNC***, **vol. 3, n. 6**,
  **novembro/dezembro de 1983**, páginas **42–44**;
- o corpo da edição confere: programar o gerador de som
  ZON da Bi-Pak para tocar uma melodia simples não é tarefa
  fácil; o valor de carga do dó médio é 388 e o do dó da
  oitava acima é 194, com sol 274, mi 322 e mi bemol 338
  na tabela de notas, 12 semitons por oitava e 3 canais; a
  melodia do artigo usa dó, sol, dó e os acordes de dó
  maior e dó menor, com o canal A reafinado para mi e mi
  bemol.

Anti-duplicado rigoroso: slug
`making-music-with-the-zon-x-81`, título, variantes com e
sem hífen e fonte revista+edição+páginas foram conferidos
no catálogo (`CATALOGO-ZX81.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as sequências 619 e 620
deste lote — livres. Candidatos descartados: African Seeds
(ZX Computing, agosto/setembro de 1985, p. 65, é Spectrum no
corpo/índice de type-ins) e A Mouthful for Every Occasion
(SYNC, vol. 2, n. 5, pp. 85–87, já convertido como
Mouthful). A pasta reservada
`cogitado-wraymen-apprentice-rat/` foi renomeada para
`making-music-with-the-zon-x-81/` só após confirmar que o
destino não existia, e o slug foi reconferido nas
sequências 619 e 620 antes de finalizar, sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título/descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** (ou direções do joystick 1) move o cursor
  entre os 4 cartões e **M** (ou fogo) confirma o cartão
  marcado.
- São **7 perguntas em ciclo** sobre o ZON X-81: valor de
  carga do dó médio (388), do dó da oitava acima (194), do
  sol/G (274), do mi/E (322), do mi bemol (338), semitons
  por oitava (12) e canais do ZON (3). Os outros 3 cartões
  trazem valores vizinhos.
- Acerto vale **100 mais o tempo restante** da pergunta.
  Errar o cartão ou deixar o tempo acabar custa **1 vida**
  (são 3) e a mensagem mostra a resposta certa.
- **Nível (A):** tempo por pergunta de 45/30/20 segundos
  (fácil/normal/difícil).
- **Cota (B):** 6 acertos (padrão) ou 10. Na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram o tempo restante e a pergunta.

## Adaptações declaradas

- O artigo virou um quiz de 4 cartões com as 7 perguntas
  acima, cursor, tempo por pergunta, níveis, vidas, cota,
  pontos e bônus — acréscimos do padrão da frente para
  partida solo curta. Da fonte vêm o ZON X-81, os valores
  de carga 388/194/274/322/338, os 12 semitons e os
  3 canais.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/making-music-with-the-zon-x-81.c`)
gera três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `making-music-with-the-zon-x-81.wav` / `.cas` | `making-music-with-the-zon-x-81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `making-music-with-the-zon-x-81-mono.wav` / `.cas` | `making-music-with-the-zon-x-81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `making-music-with-the-zon-x-81-sg6.wav` / `.cas` | `making-music-with-the-zon-x-81-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, cartões amarelos com números verdes,
cursor e textos de informação vermelhos, placar amarelo.
Na RG6, desenhos pretos sobre fundo branco, cartões pretos
com números brancos. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `making-music-with-the-zon-x-81` | `$2FA3` |
| `making-music-with-the-zon-x-81-basic` | `$3181` |
| `making-music-with-the-zon-x-81-mono` | `$2F6B` |
| `making-music-with-the-zon-x-81-mono-basic` | `$3149` |
| `making-music-with-the-zon-x-81-sg6` | `$2FFB` |
| `making-music-with-the-zon-x-81-sg6-basic` | `$31D9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a pergunta e os cartões, marca o cartão da resposta certa
  até cumprir a cota de 6 pelo teclado (com erro no meio,
  metade com vida extra e bônus), pausa, cota 10 e derrota
  por 3 erros pelo joystick 1:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
