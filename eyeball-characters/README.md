# Eyeball Characters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 284 da frente ZX 81 - MC 1000. Uma letra gigante
8×8 aparece à esquerda; copie pixel a pixel na tela ao lado
antes que o relógio acabe — no difícil, o modelo some e
vale a memória.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Mask”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por uma rotina type-in
ZX81 confirmada ainda não convertida:

- **Eyeball Characters**, rotina **ZX81** de **The ZX81
  Pocket Book**, de **Trevor Toms**, Phipps Associates,
  **1981**, páginas **39–43** (sumário p. 39; tape name
  “EYEBALL”);
- o corpo do livro confere a mecânica: a rotina imprime uma
  string em caracteres gigantes **8×8** com `PLOT`, até
  **8 caracteres** por linha e **5 linhas** na tela, lendo o
  gerador de caracteres da ROM do ZX81 em
  **7680 + código×8**, com duas versões da sub-rotina e o
  exemplo “HELLO” gigante no centro da tela.

Anti-duplicado: slug `eyeball-characters`, título e fonte
livro+ano+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-fox-and-the-mask/` foi renomeada para
`eyeball-characters/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo do livro, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 letras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o cursor sobre a tela de cópia
  (8×8, à direita) e **M** (ou fogo) pinta ou apaga o pixel.
  No joystick 1, as direções e o fogo fazem o mesmo.
- As letras vêm da sequência **HELLO ZX81 MC A?**, em desenhos
  próprios 8×8. Pixel certo vale **10 pontos**; pixel errado
  custa **3 segundos** do relógio (apagar o erro não custa
  vida; apagar pixel certo devolve 5 pontos). A cópia exata
  fecha a letra e vale 50 + 25 por nível + segundos restantes.
- **Níveis:** fácil, o modelo fica sempre visível e o relógio
  é de **75 s**; normal, o modelo **pisca** (some e volta) e
  o relógio é de **60 s**; difícil, o modelo **some após
  8 s** e a cópia é de memória, com relógio de **45 s**.
  Tempo esgotado custa uma vida.
- **Cota:** 6 letras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, letras/cota e vidas; as linhas de
  informação mostram a letra e o modo (`LETRA H GIGANTE`) e
  tempo/pixels (`TEMPO 68 P 20/21`). Um olho passeia pelo
  topo da arena.

## Adaptações declaradas

- A rotina original é um utilitário de impressão gigante, sem
  jogo: o jogo de copiar a letra pixel a pixel, a sequência
  de letras, os níveis de visibilidade do modelo, o relógio,
  pixel errado custando tempo, cota, vidas, pontos e bônus
  são acréscimos do padrão da frente para partida solo curta.
  Do original vêm os caracteres gigantes 8×8, o exemplo
  HELLO e a ideia de montar a letra pixel a pixel.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/eyeball-characters.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `eyeball-characters.wav` / `eyeball-characters.cas` | `eyeball-characters-basic.wav` / `eyeball-characters-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `eyeball-characters-mono.wav` / `eyeball-characters-mono.cas` | `eyeball-characters-mono-basic.wav` / `eyeball-characters-mono-basic.cas` |
| SG6 em blocos | `eyeball-characters-sg6.wav` / `eyeball-characters-sg6.cas` | `eyeball-characters-sg6-basic.wav` / `eyeball-characters-sg6-basic.cas` |

Na CG6, fundo azul, modelo amarelo, cópia vermelha, moldura
verde e cursor verde/vermelho. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e as células da
arena com altura dobrada para a letra continuar legível.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `eyeball-characters` | `$3343` |
| `eyeball-characters-basic` | `$3521` |
| `eyeball-characters-mono` | `$3319` |
| `eyeball-characters-mono-basic` | `$34F7` |
| `eyeball-characters-sg6` | `$3343` |
| `eyeball-characters-sg6-basic` | `$3521` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  pixels do modelo na grade, move o cursor e pinta a cópia —
  fecha a cota de 6 letras pelo teclado e uma letra pelo
  joystick 1, além de pixel errado custando 3 s, modelo
  sumindo no difícil, tempo esgotado, pausa, cota 10 e
  derrota por vidas:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
