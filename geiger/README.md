# Geiger — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 296 da frente ZX 81 - MC 1000. Um esconderijo de
plutônio está enterrado num plano 10×10: siga a leitura do
contador Geiger, escave no lugar certo e não deixe a dose
de radiação zerar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tunny and the
Dolphin”** (fábula de Esopo, Perry 113). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Geiger**, listagem **ZX81** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982; copyright UK 1981), página **25**;
- o corpo do livro confere a mecânica: o jogador procura
  um esconderijo de plutônio escondido num plano preto,
  aprendendo a interpretar a leitura do contador Geiger
  para encontrá-lo; o plano é 10×10, o cursor é um X
  movido por teclas e o programa conta as tentativas até
  achar o plutônio.

Anti-duplicado: slug `geiger`, título e fonte livro+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/` — livres. A pasta reservada
`the-tunny-and-the-dolphin/` foi renomeada para `geiger/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 9 esconderijos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou direções do joystick 1) move o cursor X
  pelo plano 10×10. A **leitura** do contador é a distância
  até o esconderijo: quanto menor, mais perto — o bip fica
  mais agudo e o medidor da esquerda enche. O rastro marca
  as casas visitadas (vermelho quando quente, leitura ≤ 2).
- **M** (ou fogo) **escava** na casa do cursor. Achou:
  **100 pontos + 5 por dose restante** (+10 por nível acima
  do fácil) e um novo esconderijo é enterrado. Buraco
  errado custa **3 de dose** e fica marcado no plano.
- A **dose** de cada esconderijo é **40/30/22** conforme o
  nível: gasta 1 por passo e 1 a cada **4/3/2 segundos**.
  Com dose ≤ 5 vem o aviso **“DOSE ALTA!”**; dose zerada
  custa uma vida. A cada 3 esconderijos o campo sobe um
  nível no placar.
- **Cota:** 6 esconderijos (padrão) ou 9. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, esconderijos/cota e vidas; as
  linhas de informação mostram esconderijos e campo e a
  leitura com a dose (ou o aviso de dose); os quadros
  mostram passos, leitura, dose e nível. Os medidores
  laterais mostram leitura (esquerda) e dose (direita).

## Adaptações declaradas

- Do original vêm o plano 10×10, o cursor X, o esconderijo
  de plutônio, a leitura do contador guiando a busca e a
  contagem de tentativas.
- São acréscimos do padrão da frente: leitura como
  distância de Manhattan declarada na ajuda, escavação com
  M (no original basta pisar na casa), buraco errado
  custando dose, dose por passo e por tempo custando
  vida, rastro de casas visitadas, medidores laterais,
  campo, níveis, cota, vidas, pontos e bônus.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/geiger.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `geiger.wav` / `geiger.cas` | `geiger-basic.wav` / `geiger-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `geiger-mono.wav` / `geiger-mono.cas` | `geiger-mono-basic.wav` / `geiger-mono-basic.cas` |
| SG6 em blocos | `geiger-sg6.wav` / `geiger-sg6.cas` | `geiger-sg6-basic.wav` / `geiger-sg6-basic.cas` |

Na CG6, fundo azul, plano verde, cursor e moldura
amarelos, plutônio, medidores e rastro quente vermelhos.
Na RG6, plano preto sobre fundo branco, como o plano preto
do original. Na SG6, o plano vai em blocos verdes sobre
fundo preto, com cursor amarelo, medidores vermelhos e o
placar também em blocos (uma cor por bloco 2×3, limitação
do modo).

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
| `geiger` | `$388B` |
| `geiger-basic` | `$3A69` |
| `geiger-mono` | `$380C` |
| `geiger-mono-basic` | `$39EA` |
| `geiger-sg6` | `$35FD` |
| `geiger-sg6-basic` | `$37DB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/esconderijo, escava buraco errado, acha
  esconderijos seguindo a leitura e zera a dose de
  propósito — fecha a cota de 6 pelo teclado e acha pelo
  joystick 1, além de aviso de dose no difícil, pausa,
  cota 9 e derrota por vidas:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
