# Number Nine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 334 da frente ZX 81 - MC 1000. Os dígitos de 0 a 9
estão espalhados pelo campo e você anda apagando um por um,
na ordem, sem poder recruzar a própria trilha: planeje o
caminho antes de fechar a própria saída.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the Two
Travellers”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Number Nine**, de **Jon Passler**, type-in **ZX81** na
  coluna *Just for Fun* da revista ***SYNC***, volume 2,
  número 6, **novembro/dezembro de 1982**, **páginas 19–22** —
  conferido no corpo da edição;
- o corpo da revista confere a mecânica original: apagar os
  dígitos **0 a 9 em ordem**, sem recruzar o caminho nem sair
  da área de jogo, com o cursor piscando entre bloco cheio e
  o dígito da vez; vencer rende um “W” na tela.

Anti-duplicado: slug `number-nine`, título, variantes com e
sem hífen (`number-9`) e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. *Nine Stop* é outro jogo, já
convertido; *Mousetrap*, *Unvader* e *Eliminator*, da mesma
coluna e edição, são outros programas, também já convertidos.
Descartados na busca: *Crazybugs* e *Cyberzone* (são do
TS2068, não do ZX81) e *Keygame* (repetiria a mecânica do
*Keyboard* já convertido). A pasta reservada
`cogitado-bear-travellers/` foi renomeada para `number-nine/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 campos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O campo é uma grade **20×10** com os dígitos **0 a 9**
  sorteados em faixas da esquerda para a direita (o dígito *d*
  fica na coluna 2*d* ou 2*d*+1), para o campo ter sempre
  solução. O cursor começa na margem esquerda e o dígito da
  vez fica destacado em vermelho.
- **O/P** e **A/Z** andam (no joystick 1, as direções fazem o
  mesmo). Cada casa pisada vira trilha e **não pode ser
  recruzada**; parede, trilha e dígito fora de ordem barram o
  passo. Ficar **sem saída** ou **sem tempo** custa uma vida.
- **M** (ou fogo) pede a **dica** do próximo dígito: ele
  pisca no campo, mas a dica custa **3 segundos** do relógio.
- **Nível fácil:** 60 s por campo. **Normal:** 45 s.
  **Difícil:** 30 s.
- Apagar um dígito vale **10 + 5 por nível**; fechar o campo
  vale **50 + os segundos restantes**.
- **Cota:** 6 campos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, campos/cota e vidas; o painel
  mostra o campo atual e o tempo com os acertos
  (`TEMPO 45 AC 2`); embaixo, o próximo dígito e os passos.

## Adaptações declaradas

- O original sorteia os dígitos num campo cinza de cerca de
  15×15 e o cursor pisca entre bloco e dígito da vez: aqui o
  campo é 20×10, os dígitos vão em faixas da esquerda para a
  direita (garante campo solúvel e leitura da ordem), o
  dígito da vez fica destacado e a trilha é desenhada. Campo,
  cursor, trilha e dígitos são desenhos próprios.
- Passo barrado sem punição além do aviso, dica com custo de
  tempo, relógio por campo, níveis, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente; a regra central —
  apagar 0 a 9 em ordem sem recruzar o caminho nem sair da
  área — é a do original.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/number-nine.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `number-nine.wav` / `number-nine.cas` | `number-nine-basic.wav` / `number-nine-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-nine-mono.wav` / `number-nine-mono.cas` | `number-nine-mono-basic.wav` / `number-nine-mono-basic.cas` |
| SG6 em blocos | `number-nine-sg6.wav` / `number-nine-sg6.cas` | `number-nine-sg6-basic.wav` / `number-nine-sg6-basic.cas` |

Na CG6, fundo azul, dígitos e textos amarelos, trilha verde e
cursor e dígito da vez vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e dígitos
3×3 próprios.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: a grade 20×10 só é reconstruída quando
  muda, e só as células alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `number-nine` | `$32E3` |
| `number-nine-basic` | `$34C1` |
| `number-nine-mono` | `$32CC` |
| `number-nine-mono-basic` | `$34AA` |
| `number-nine-sg6` | `$337E` |
| `number-nine-sg6-basic` | `$355C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que lê
  cursor, dígitos e grade e apaga 0 a 9 em ordem sem recruzar
  a trilha: confere parede barrando o passo, dica custando
  tempo, fecha a cota de 6 campos pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível difícil e derrota
  pelo joystick 1 esgotando o relógio com dicas:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
