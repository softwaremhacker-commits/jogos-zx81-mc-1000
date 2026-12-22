# User Character Set — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 366 da frente ZX 81 - MC 1000. Na prensa, a
palavra-modelo aparece em letras grandes — maiúsculas
cheias, minúsculas pequenas — e o borrão de tinta cruza
o topo para roubar seu tempo enquanto você escolhe o
cartão de caixa idêntica.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and
the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula;
**Horse Race** e **Rat Invasion**, já convertidos na
frente, são outros títulos. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **User Character Set**, de **David Mold**, type-in
  ZX81 (utilitário) em ***ZX Computing*** **nº 6**,
  **abril/maio de 1983**, **pp. 98–99** — programa para
  imprimir maiúsculas e minúsculas no ZX81, que só tinha
  maiúsculas;
- o sumário da edição classifica o programa como
  “ZX81 Utility” — não é type-in de Spectrum nem de
  ZX80 (na mesma edição, por exemplo, “Horsing About”
  é ZX80 e “F.A. Cup” é Spectrum).

Anti-duplicado: slug `user-character-set`, título e
fonte (revista+edição+página) foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres (Large Characters, Character Enlarger e
The Unprintable Characters, já convertidos, são outros
títulos). A pasta reservada `cogitado-horse-rat/` foi
renomeada para `user-character-set/` só após confirmar
que o destino não existia e que nenhum outro conversor
da sequência o reivindicava.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do sumário, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra uma **palavra-modelo** em letras
  grandes na prensa (CASA, LIVRO, SOL, LUA, MAR, FLOR,
  PEIXE, GATO, BOLA, MESA, PORTA, CHAVE): **maiúscula**
  é letra cheia, **minúscula** é letra pequena. Embaixo
  vão **quatro cartões** com a mesma palavra em caixas
  diferentes — um idêntico ao modelo e três vizinhos
  (virar a primeira letra, virar a última, virar todas).
  **O/P** e **A/Z** movem o cursor entre os cartões e
  **M** (ou fogo) confirma. No joystick 1, as direções e
  o fogo fazem o mesmo.
- **Nível fácil:** três padrões fixos (tudo maiúscula,
  tudo minúscula ou só a primeira maiúscula), 30 s por
  rodada. **Normal:** caixa alternada, 25 s. **Difícil:**
  caixa misturada letra a letra, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a resposta certa (“ERA …”).
- O **borrão de tinta** cruza o topo de tempos em tempos
  (aviso “BORRAO VEM!”); se atravessar antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; o
  carrinho da prensa desliza sobre a palavra-modelo.

## Adaptações declaradas

- O utilitário original virou jogo de cópia de caixa:
  palavras, padrões, cartões errados e a prensa são
  próprios, em pt-BR sem acentos, com fonte de minúsculas
  desenhada para esta conversão. Do original vêm o tema —
  maiúsculas e minúsculas no ZX81 — e o título.
- O borrão que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/user-character-set.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `user-character-set.wav` / `user-character-set.cas` | `user-character-set-basic.wav` / `user-character-set-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `user-character-set-mono.wav` / `user-character-set-mono.cas` | `user-character-set-mono-basic.wav` / `user-character-set-mono-basic.cas` |
| SG6 em blocos | `user-character-set-sg6.wav` / `user-character-set-sg6.cas` | `user-character-set-sg6-basic.wav` / `user-character-set-sg6-basic.cas` |

Na CG6, fundo azul, maiúsculas e cartões amarelos,
minúsculas e cursor vermelhos, prensa verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos e os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `user-character-set` | `$35A6` |
| `user-character-set-basic` | `$3784` |
| `user-character-set-mono` | `$3535` |
| `user-character-set-mono-basic` | `$3713` |
| `user-character-set-sg6` | `$34D3` |
| `user-character-set-sg6-basic` | `$36B1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a máscara de caixa e as
  letras na grade, espera o borrão cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos
  pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
