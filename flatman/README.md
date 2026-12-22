# Flatman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 346 da frente ZX 81 - MC 1000. Você é o limpador
de janelas de um prédio: ande pelas marquises, limpe as
janelas sujas com a água do balde, troque os vidros
trincados — sem vidro reserva, a trincada derruba — e
termine o prédio antes que a sujeira volte.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Flatman**, type-in **ZX81** de **J Dave Rogers**, de
  Liverpool;
- revista ***ZX Computing***, edição de **abril/maio de
  1984**, página **56**;
- o corpo da edição confere: o sumário anuncia “in this ZX81
  game” e a matéria abre com “Flatman, a race against grime”
  (corrida contra a sujeira). O limpador anda pelas marquises
  do prédio, cair custa uma vida, é preciso pegar água e
  vidros reserva, janelas podem sujar ou trincar de novo
  durante o jogo e os níveis seguintes são mais difíceis,
  com menos água.

Anti-duplicado: slug `flatman`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados na varredura: Daredevil (já reivindicado por
outro conversor nesta sequência), Asteroid Storm (é o mesmo
programa já convertido como Asteroid Adventure), Catch
(genérico, com Catch 25, Catch a Star, Catch Me If You Can
e Catcher já convertidos) e os type-ins das Sinclair
Programs de maio a outubro de 1984 conferidos no corpo da
edição — a coluna ZX-81 já estava toda convertida e os
títulos livres no slug eram da coluna Spectrum. A pasta
reservada `cogitado-hen-snake/` foi renomeada para
`flatman/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 prédios), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar. **Q** é inerte no teclado (é o “baixo” do
  joystick 1).
- **O/P** anda para os lados, **A/Z** sobe e desce pelas
  marquises e **M** (ou fogo) limpa/conserta a janela atual
  sem sair do lugar. No joystick 1, as direções e o fogo
  fazem o mesmo.
- A fachada tem **6×5 = 30 janelas**: limpa (amarela), suja
  (verde) e trincada (azul com X). Entrar numa suja com água
  no balde limpa e vale **+10**; entrar numa trincada com
  vidro reserva conserta e vale **+25**; entrar numa
  trincada **sem vidro derruba** o limpador e custa uma
  vida. Suja sem água não limpa — desça ao balde.
- No térreo, o **balde** (canto esquerdo) enche a água e a
  **prateleira** (canto direito) repõe o vidro reserva até 3.
- Com o tempo, uma janela limpa **suja de novo** (nos níveis
  normal/difícil, às vezes trinca). Prédio com as 30 limpas
  ao mesmo tempo vale **+200** e passa ao prédio seguinte,
  com mais sujeira inicial e menos água no balde.
- Nível (A): fácil/normal/difícil muda as janelas sujas e
  trincadas iniciais (10/12/14 sujas, 3/4/5 trincadas), a
  água do balde (9/7/5) e o ritmo da sujeira nova.
- **3 vidas**; na metade da cota, **vida extra**; cumprir a
  cota dá bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T título).
  Textos em pt-BR sem acentos.

## Adaptações declaradas

- Fachada fixa de 30 janelas e térreo com balde e prateleira
  de vidro nos cantos, em vez dos pontos de coleta do
  original.
- Pontuação, cota de 2/3 prédios (B), nível (A), vida extra
  na metade da cota e bônus 300 + 100/vida são do padrão da
  frente, não do type-in.
- A sujeira que volta é temporizada e sorteada; no original
  ela também reaparece durante o jogo, sem ritmo fixo
  declarado na matéria.

## Versões e fitas

O mesmo fonte C (`src/flatman.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `flatman.wav` / `flatman.cas` | `flatman-basic.wav` / `flatman-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `flatman-mono.wav` / `flatman-mono.cas` | `flatman-mono-basic.wav` / `flatman-mono-basic.cas` |
| SG6 em blocos | `flatman-sg6.wav` / `flatman-sg6.cas` | `flatman-sg6-basic.wav` / `flatman-sg6-basic.cas` |

Na CG6, céu azul, parede vermelha, janela limpa amarela,
suja verde e trincada azul. Na RG6, desenhos pretos sobre
fundo branco (suja toda preta, trincada com X). Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as janelas alteradas e o limpador
  são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `flatman` | `$309F` |
| `flatman-basic` | `$327D` |
| `flatman-mono` | `$30C8` |
| `flatman-mono-basic` | `$32A6` |
| `flatman-sg6` | `$2FDE` |
| `flatman-sg6-basic` | `$31BC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  fachada, a água e o vidro e planeja o caminho (BFS)
  evitando trincada sem vidro, descendo ao balde e à
  prateleira quando precisa — fecha a cota de 2 prédios pelo
  teclado e um prédio pelo joystick 1, além de Q inerte,
  pausa, cota 3 e derrota por quedas repetidas em janela
  trincada sem vidro:
  - CG6: **75/75**;
  - RG6: **76/76** (checagem extra preto sobre branco);
  - SG6: **75/75**.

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
