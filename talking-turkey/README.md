# Talking Turkey — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 371 da frente ZX 81 - MC 1000. O peru falante
inventa palavras seguindo as regras das letras: complete a
fala dele escolhendo a letra certa — e não deixe a raposa
roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lamb and the
Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Talking Turkey**, type-in para **ZX81**;
- revista ***ZX Computing***, edição de **dezembro de
  1982/janeiro de 1983**, página **14**;
- o corpo da edição confere: o programa “decidiu que, embora
  a língua inglesa não exista, algumas de suas regras
  existem” e gera palavras inventadas seguindo regras de
  transição entre letras (tabela, por letra, das letras
  seguintes prováveis), com `SCROLL` e `CHR$` do ZX81 —
  um gerador de poesia sem sentido, não um programa de
  Spectrum nem de ZX80.

Anti-duplicado: slug `talking-turkey`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen e tudo junto — livres.
Candidatos descartados na conferência do corpo das edições:
**Fire Brigade** (Sinclair Programs, julho/agosto de 1982,
p. 28) é no corpo o **Fire Escape** já convertido;
**Ol' Faithful** (p. 41) e **Tourist Trap** (ZX Computing,
verão de 1982, pp. 38–41) são programas de ZX80; **Cover the
Box** (p. 42) é o **Shut the Box** já convertido. A pasta
reservada `cogitado-lamb-rat/` foi renomeada para
`talking-turkey/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O peru, no centro do cercado entre a cerca e o celeiro,
  fala uma **palavra inventada com a última letra oculta**
  (`PERU: VOP?`), com o pintinho andando entre os dois.
  Embaixo, **quatro cartões de letra**: uma obedece à regra
  do peru e três quebram a regra. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **A regra do peru:** consoante chama vogal; vogal chama
  consoante suave (**M N R L S T**). É a simplificação
  declarada das regras de transição do original.
- **Nível fácil:** palavra de 4 letras, com dica na tela
  (`VOGAL` ou `SUAVE`), 30 s por palavra. **Normal:** 5
  letras, sem dica, 25 s. **Difícil:** 7 letras, com
  consoantes duras de isca nos cartões, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra inteira (“ERA …”).
- A **raposa** cruza o topo de tempos em tempos (aviso
  “RAPOSA VEM!”); se chegar ao celeiro antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, a fala do
  peru e o tempo com a dica ou o total de falas.

## Adaptações declaradas

- O original é um gerador: imprime palavras inventadas
  seguindo uma tabela de transições entre letras. Aqui isso
  virou jogo de completar a fala: a palavra é gerada
  alternando consoante e vogal e a última letra segue a
  regra simplificada e declarada acima (consoante chama
  vogal; vogal chama consoante suave M N R L S T), com três
  cartões que quebram a regra — no difícil, iscas de
  consoante dura após vogal.
- O peru, o cercado, a cerca, o celeiro, o pintinho e a
  raposa que rouba tempo, o relógio por palavra, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/talking-turkey.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `talking-turkey.wav` / `talking-turkey.cas` | `talking-turkey-basic.wav` / `talking-turkey-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `talking-turkey-mono.wav` / `talking-turkey-mono.cas` | `talking-turkey-mono-basic.wav` / `talking-turkey-mono-basic.cas` |
| SG6 em blocos | `talking-turkey-sg6.wav` / `talking-turkey-sg6.cas` | `talking-turkey-sg6-basic.wav` / `talking-turkey-sg6-basic.cas` |

Na CG6, céu azul, peru/pintinho/celeiro amarelos, cerca e
chão verdes, crista, raposa e cursor vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos e os cartões em fonte de blocos 3×5.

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
| `talking-turkey` | `$3754` |
| `talking-turkey-basic` | `$3932` |
| `talking-turkey-mono` | `$36E3` |
| `talking-turkey-mono-basic` | `$38C1` |
| `talking-turkey-sg6` | `$36E7` |
| `talking-turkey-sg6-basic` | `$38C5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a raposa cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 palavras pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil (palavra de 7 letras) e derrota pelo
  joystick 1:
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
- Pasta completa com 40 itens.
