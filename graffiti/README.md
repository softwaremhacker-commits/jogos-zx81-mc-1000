# Graffiti — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 298 da frente ZX 81 - MC 1000. Letras gigantes no
muro: guie a lata de spray, pinte todo o contorno da letra
antes de a tinta acabar e não borrife sob a lanterna do
vigia — três alarmes e ele pega você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the Old
Shepherd”** (fábula de Esopo/Fedro). Não foi localizada
edição ZX81/TS1000 distinta confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi substituído
por uma listagem ZX81 confirmada ainda não convertida:

- **Graffiti**, de **Tim Hartnell**, listagem **ZX81** em
  ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981), **p. 63**;
- o corpo do livro confere a mecânica: as letras tocadas no
  teclado são impressas em forma muito ampliada, sete letras
  por linha e cinco linhas na tela, com NEWLINE para espaço.

Anti-duplicado: slug `graffiti`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-ass-and-the-old-shepherd/` foi renomeada para
`graffiti/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 letras), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem a lata de spray pelo muro (segurar
  repete o movimento); **M** (ou fogo) **borrifa** a célula
  sob a lata. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Cada rodada mostra o contorno de uma letra gigante da
  sequência **G R A F F I T I**. Borrifada no contorno pinta
  a célula, vale **20 pontos** e gasta **1 de tinta**;
  borrifada fora do contorno deixa um **borrão** no muro e
  gasta **2 de tinta**. Célula já pintada não gasta nada.
- A **lanterna do vigia** varre as colunas do muro de um lado
  ao outro. Borrifar com a coluna iluminada na sua coluna
  levanta **alarme** (e não pinta); **3 alarmes** custam uma
  vida. **Tinta zerada** antes de fechar a letra também
  custa uma vida, e a letra recomeça.
- **Nível (A):** folga de tinta sobre o número de células da
  letra **+14/+10/+6** e lanterna mais rápida nos níveis
  altos (fácil/normal/difícil).
- **Cota:** 4 letras (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Fechar uma letra vale 150
  mais 5 por tinta restante; cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, letras/cota e vidas; as linhas de
  informação mostram a letra e o progresso (`LETRA G 10/26`)
  e tinta/alarmes (`TINTA 28 ALM 0`).

## Adaptações declaradas

- Do original vêm as letras ampliadas ocupando a tela. A
  lata de spray que pinta o contorno célula a célula, a
  tinta limitada, o borrão que gasta o dobro, a lanterna do
  vigia com alarmes, vidas, níveis, cota de 4/6 letras,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas de letra do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/graffiti.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `graffiti.wav` / `graffiti.cas` | `graffiti-basic.wav` / `graffiti-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `graffiti-mono.wav` / `graffiti-mono.cas` | `graffiti-mono-basic.wav` / `graffiti-mono-basic.cas` |
| SG6 em blocos | `graffiti-sg6.wav` / `graffiti-sg6.cas` | `graffiti-sg6-basic.wav` / `graffiti-sg6-basic.cas` |

Na CG6, muro azul com tijolos vermelhos, letra pintada
verde, contorno, lata, lanterna e textos amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `graffiti` | `$34A6` |
| `graffiti-basic` | `$3684` |
| `graffiti-mono` | `$3445` |
| `graffiti-mono-basic` | `$3623` |
| `graffiti-sg6` | `$33C5` |
| `graffiti-sg6-basic` | `$35A3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  contorno da letra, move a lata e borrifa esperando a
  lanterna sair da coluna — fecha a cota de 4 letras pelo
  teclado e uma letra pelo joystick 1, além de spray certo,
  borrão, pausa, cota 6 e derrota por três alarmes
  pilotados:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
