# Bombs Away! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 331 da frente ZX 81 - MC 1000. O bombardeiro
cruza o céu da esquerda para a direita e desce um andar
a cada passagem: solte a bomba na hora certa e acerte
todos os alvos da base antes de o avião ficar baixo
demais para outra passagem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dove and
the Crow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Bombs Away!**, de **Neil Dewhurst**, type-in ZX81 na
  coluna **Just for Fun** da revista ***SYNC***, volume
  2, número 5, **setembro/outubro de 1982**, páginas
  **20 e 22**;
- o corpo da edição confere a mecânica: o bombardeiro
  rápido aparece no topo e anda da esquerda para a
  direita, os alvos são os “O” inversos na base, qualquer
  tecla solta a bomba, a cada passagem o avião desce
  mais perto dos alvos e o objetivo é acertar todos os
  “O” antes de ele ficar baixo demais para outra
  passagem — na listagem, sem soltar na 8ª e última
  passagem, e a bomba cai na diagonal para a direita,
  com volta na borda, uma por vez.

Anti-duplicado: slug `bombs-away`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Cover the Box (é o Shut the Box já
convertido), Fire Brigade (no sumário; no corpo da
edição é Fire Escape, já convertido), Ol'Faithful
(ZX80), Rainbow, Clearance e Generate (Spectrum no
corpo da edição), Bio-Rhythms (= Biorhythms já
convertido), Alphabet Sort (= Alphabetical Sorting já
convertido) e House of Horrors (ZX80). A pasta reservada
`cogitado-dove-crow/` foi renomeada para `bombs-away/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 campos limpos), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O avião cruza sozinho as **16 colunas** do campo, da
  esquerda para a direita, e **desce um andar a cada
  passagem**, num total de **8 passagens**. **M** (ou o
  fogo do joystick 1) solta a bomba.
- A bomba cai **na diagonal para a direita**, com volta
  na borda do campo, e só há **uma bomba no ar** por
  vez. Calcule a queda: quanto mais alto o avião, mais
  colunas a bomba avança até a base.
- Na **8ª passagem** não dá mais para soltar: é a
  passagem baixa final. Se restar algum alvo ao fim
  dela, perde-se uma vida.
- **Nível:** no fácil são **12 alvos** e o avião anda
  devagar; no normal e no difícil são os **16 alvos** do
  original, com o avião mais rápido no difícil.
- Acerto vale **25 pontos mais 5 por passagem que ainda
  faltava**; limpar o campo vale **200 mais 25 por
  passagem restante**. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, campos/cota e vidas; as linhas
  de informação mostram alvos restantes e passagem
  (`ALVOS 10 PASSO1`) e bombas lançadas e acertos
  (`BOMBAS 4 OK 2`).

## Adaptações declaradas

- Do original vêm o bombardeiro que cruza o topo e
  desce a cada passagem, os alvos “O” na base, a bomba
  diagonal com volta na borda, uma bomba por vez, as 8
  passagens sem soltar na última e a meta de acertar
  todos os alvos antes de ficar baixo demais.
- Acréscimos do padrão da frente para partida solo
  curta: nível com velocidade e 12 alvos no fácil, cota
  de 2/3 campos limpos, vidas, vida extra na metade da
  cota, pontos por alvo e bônus de campo e de cota.
- Controles do MC-1000 (M ou fogo do joystick 1 para
  soltar; o avião anda sozinho, como no original).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/bombs-away.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bombs-away.wav` / `bombs-away.cas` | `bombs-away-basic.wav` / `bombs-away-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bombs-away-mono.wav` / `bombs-away-mono.cas` | `bombs-away-mono-basic.wav` / `bombs-away-mono-basic.cas` |
| SG6 em blocos | `bombs-away-sg6.wav` / `bombs-away-sg6.cas` | `bombs-away-sg6-basic.wav` / `bombs-away-sg6-basic.cas` |

Na CG6, céu azul, avião e nuvens amarelos, alvos e bomba
vermelhos, solo verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `bombs-away` | `$2EFA` |
| `bombs-away-basic` | `$30D8` |
| `bombs-away-mono` | `$2E9D` |
| `bombs-away-mono-basic` | `$307B` |
| `bombs-away-sg6` | `$2ED9` |
| `bombs-away-sg6-basic` | `$30B7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  calcula a coluna de pouso da bomba diagonal e só solta
  quando ela cai num alvo vivo — fecha a cota de 2 campos
  pelo teclado e um campo pelo joystick 1, além de erro
  em falha do campo, acerto, pausa, cota 3, proibição de
  soltar na 8ª passagem e derrota por ficar baixo demais:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
