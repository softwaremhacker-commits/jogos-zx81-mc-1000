# Force Field — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 286 da frente ZX 81 - MC 1000. Você comanda o
campo de força que guarda a cidade: nove OVNIs numerados
no radar soltam bombas, e só o número certo, apertado na
hora em que a bomba entra no campo, a destrói.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox in the
Well”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Force Field**, type-in **ZX81** fornecido pela
  **Video Software** (de Stourbridge);
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **18**;
- o corpo da edição confere a mecânica: o comandante do
  campo de força defende a cidade de um esquadrão de
  OVNIs hostis; o radar identifica cada OVNI com um
  número de 1 a 9 e é preciso apertar a tecla do número
  certo quando a bomba entra no campo; ativar cedo demais
  dissipa a energia e não destrói a bomba; tarde demais,
  a bomba atinge a cidade. O original tem quatro níveis
  de dificuldade e uma série de 50 bombas com contagem
  de acertos e erros.

Não confundir com **Forcefield**, programa de Spectrum
publicado em *Sinclair Programs* em dezembro de 1983 —
é outro programa, de outra máquina.

Anti-duplicado: slug `force-field`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `forcefield` e `force field` — livres. A pasta
reservada `the-fox-in-the-well/` foi renomeada para
`force-field/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 bombas destruídas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- O radar mostra os **9 OVNIs numerados de 1 a 9** sobre
  a cidade, com a faixa do campo de força entre eles e
  os prédios. Um OVNI por vez solta a bomba, que cai em
  linha reta sob ele.
- Quando a bomba **entra no campo** (a faixa verde e a
  fileira logo abaixo dela), aperte a **tecla do número
  do OVNI** que a soltou: a bomba é destruída e vale
  **70 pontos** na faixa do campo ou **60** logo abaixo.
  Como alternativa no teclado, **O/P/A/Z** move o cursor
  sob os OVNIs e **M** ativa o campo no OVNI do cursor;
  no joystick 1, as direções movem o cursor e o fogo
  ativa.
- Apertar o número certo **cedo demais**, com a bomba
  ainda acima do campo, **dissipa a energia**: gasta 1
  carga e aquela bomba fica imune, atingindo a cidade.
  Apertar um **número errado** também gasta 1 carga e
  trava o campo por instantes, mas ainda dá para acertar
  a mesma bomba. O campo tem **3 cargas**; destruir uma
  bomba repõe 1, e se zerar, recarrega 1 na bomba
  seguinte.
- Bomba que atinge a cidade custa **1 de 3 vidas**. O
  nível muda a velocidade da queda da bomba.
- **Cota:** 12 bombas destruídas (padrão) ou 20. Na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bombas destruídas/cota e
  vidas; as linhas de informação mostram energia e
  quantas faltam (`EN 3 FALTAM 4`) e destruídas/erros
  (`BOMBAS 8 ERRO 1`).

## Adaptações declaradas

- A série de 50 bombas do original virou **cota de 12/20
  bombas destruídas**, com 3 vidas, vida extra na metade
  e bônus — acréscimos do padrão da frente para partida
  solo curta. Os quatro níveis do original viraram três
  (fácil/normal/difícil), pela velocidade da queda.
- A energia do campo virou **3 cargas** contadas:
  número errado ou ativação cedo demais consome 1,
  destruir repõe 1 e zero recarrega 1 na bomba seguinte.
  A bomba ativada cedo demais fica imune, como no
  original, em que a energia dissipada não a destrói.
- O cursor O/P/A/Z+M e o cursor+fogo do joystick 1 são
  alternativas às teclas 1–9 do original, para quem
  começa pelo joystick.
- Controles do MC-1000 (teclas 1–9, O/P/A/Z, M ou
  joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/force-field.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `force-field.wav` / `force-field.cas` | `force-field-basic.wav` / `force-field-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `force-field-mono.wav` / `force-field-mono.cas` | `force-field-mono-basic.wav` / `force-field-mono-basic.cas` |
| SG6 em blocos | `force-field-sg6.wav` / `force-field-sg6.cas` | `force-field-sg6-basic.wav` / `force-field-sg6-basic.cas` |

Na CG6, céu azul, OVNIs e campo verdes, o OVNI que
soltou a bomba e os textos amarelos, bomba e cidade
vermelhas. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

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
| `force-field` | `$31EB` |
| `force-field-basic` | `$33C9` |
| `force-field-mono` | `$317A` |
| `force-field-mono-basic` | `$3358` |
| `force-field-sg6` | `$3222` |
| `force-field-sg6-basic` | `$3400` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o OVNI que soltou a bomba e aperta o número certo
  quando ela entra no campo — fecha a cota de 12 pelo
  teclado e destrói 3 bombas pelo joystick 1, além de
  ativação cedo demais que dissipa e imuniza a bomba,
  número errado que gasta energia sem imunizar, bomba
  na cidade, pausa, cota 20 e derrota por vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
