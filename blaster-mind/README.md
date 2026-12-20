# Blaster-Mind — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 303 da frente ZX 81 - MC 1000. Deduza o código
secreto de dígitos sem repetir: palpite certo no lugar vale
um pino **preto**, certo fora do lugar vale um pino
**branco**, e o histórico fica na tela para raciocinar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farmer and the
Eagle”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Blaster-Mind**, de **Tim Hartnell**, no livro
  ***Getting Acquainted With Your ZX81*** (Creative Computing
  Press, 1982), páginas **32–33**;
- o corpo da edição confere as duas versões: **Blaster-Mind
  1**, código de 4 dígitos de 1 a 9, sem repetir e sem zero,
  com 10 palpites; **Blaster-Mind 2**, código de 3 dígitos de
  0 a 9, sem repetir e com zero nunca na primeira casa,
  cabendo em 1K. Nas duas, dígito certo no lugar certo ganha
  um “preto” e certo no lugar errado ganha um “branco”.

Anti-duplicado: slug `blaster-mind`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres, e distinto de Mastermind, Word
Mastermind, Mega Mind e Fastermind já convertidos. A pasta
reservada `the-farmer-and-the-eagle/` foi renomeada para
`blaster-mind/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 códigos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **Níveis:** no **fácil**, código de 3 dígitos de 0 a 9
  (zero nunca primeiro), como o Blaster-Mind 2; no
  **normal**, 4 dígitos de 1 a 9 sem zero, como o
  Blaster-Mind 1; no **difícil**, os mesmos 4 dígitos, mas
  só **7 palpites** em vez de 10.
- **O/P** escolhe a casa, **A/Z** sobe e desce o dígito dela
  e **M** (ou fogo) envia o palpite. No teclado, as teclas
  **0–9** também digitam direto na casa e avançam. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Palpite com dígito repetido, com zero no código de 4 ou
  começando com zero no de 3 é recusado sem gastar tentativa.
- Cada palpite válido entra no histórico com os pinos:
  quadrado cheio é **preto** (certo no lugar), quadrado
  vazado é **branco** (certo fora do lugar). O palpite atual
  fica nas caixas grandes embaixo, pronto para ajustar.
- Pontos: 10 por preto e 5 por branco em cada palpite, mais
  200 e 30 por palpite que sobrar ao quebrar o código.
- **Cota:** 4 códigos quebrados (padrão) ou 6. São 3 vidas;
  estourar os palpites de um código custa uma vida e revela
  o código (“ERA …”), e na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, códigos/cota e vidas; a linha de
  informação mostra o código e as tentativas (`COD 1 TENT
  3/10`).

## Adaptações declaradas

- As duas versões do livro viraram os níveis fácil (3
  dígitos com zero) e normal (4 sem zero); o difícil mantém
  o código de 4 dígitos com só 7 palpites.
- Cursor de casas, digitação direta 0–9, histórico com
  pinos, cota de códigos, vidas, revelação ao estourar,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm os códigos sem dígito
  repetido, as regras do zero, os 10 palpites e o retorno
  preto/branco.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/blaster-mind.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `blaster-mind.wav` / `blaster-mind.cas` | `blaster-mind-basic.wav` / `blaster-mind-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `blaster-mind-mono.wav` / `blaster-mind-mono.cas` | `blaster-mind-mono-basic.wav` / `blaster-mind-mono-basic.cas` |
| SG6 em blocos | `blaster-mind-sg6.wav` / `blaster-mind-sg6.cas` | `blaster-mind-sg6-basic.wav` / `blaster-mind-sg6-basic.cas` |

Na CG6, fundo azul, dígitos e textos amarelos, casa atual e
pinos brancos vermelhos, pinos pretos cheios amarelos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos e o histórico em duas colunas de cinco palpites.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: casa atual, linha nova do histórico e
  placar são redesenhados pontualmente, sem redesenhar a
  cena toda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `blaster-mind` | `$2FC1` |
| `blaster-mind-basic` | `$319F` |
| `blaster-mind-mono` | `$2FE4` |
| `blaster-mind-mono-basic` | `$31C2` |
| `blaster-mind-sg6` | `$3041` |
| `blaster-mind-sg6-basic` | `$321F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  deduz o código só pelo retorno preto/branco (elimina os
  candidatos incompatíveis a cada palpite) — fecha a cota de
  4 códigos pelo teclado e um código pelo joystick 1, além
  de palpite inválido, pausa, cota 6 e derrota repetindo o
  mesmo palpite no difícil até zerar as vidas:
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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
