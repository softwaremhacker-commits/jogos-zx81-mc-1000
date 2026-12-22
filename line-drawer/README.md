# Line Drawer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 327 da frente ZX 81 - MC 1000. Trace o
desenho-modelo ponto a ponto na tela de desenho: escolha o
símbolo na paleta, pinte as células marcadas e complete o
quadro antes que o tempo ou os erros acabem com a tinta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Huntsman and
the Woodman”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Line Drawer**, de **Stephen Adams**, type-in para
  máquinas de **1K**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **19**;
- o corpo da edição confere a mecânica: desenho livre com
  o caractere ou caracteres que o usuário escolher; depois
  de entrar o símbolo, as teclas de cursor **5, 6, 7 e 8**
  desenham figuras numa área um pouco menor que a tela, e a
  tecla **1** troca o caractere.

Anti-duplicado: slug `line-drawer`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos da
mesma edição descartados: Wizard Wiz (o corpo da edição
prova que foi escrito para o ZX80, com alterações para o
ZX81) e Bomb, Quest, Dogfight, Wander, entre outros, já
convertidos. A pasta reservada
`cogitado-huntsman-woodman/` foi renomeada para
`line-drawer/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 quadros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o cursor pela tela de desenho
  16×8 (ou as direções do joystick 1). **M** (ou fogo)
  pinta a célula com o símbolo escolhido; apertar de novo
  na mesma célula apaga.
- A **paleta** na fileira de baixo troca o símbolo — é a
  troca de caractere da tecla 1 do original: leve o cursor
  até um dos quatro símbolos (bloco, cruz, ponto, xis) e
  aperte fogo. Cada quadro pede um símbolo: pintar com ele
  vale **+5** a mais por célula.
- Os pontinhos são o **desenho-modelo** (casa, barco,
  árvore, peixe, foguete ou coração). Célula certa vale
  **+10**; célula fora do modelo vale **−5** e conta um
  erro (apagar a célula desfaz o erro). Completar o quadro
  vale **200 mais o tempo restante**.
- **Nível:** tempo de **300/240/180** segundos e no máximo
  **12/8/5** erros por quadro, conforme fácil/normal/
  difícil. Estourar o tempo ou os erros custa uma vida.
- **Cota:** 2 quadros (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas; as linhas
  de informação mostram a figura e o símbolo pedido
  (`CASA USE CRUZ`) e o andamento (`FALTA 24 E0 T300`).

## Adaptações declaradas

- O desenho livre do original virou **jogo de traçar o
  desenho-modelo**, com seis figuras próprias, para caber
  no padrão de partida solo curta da frente; do original
  vêm a tela de desenho um pouco menor que a tela, o cursor
  que desenha e a troca do caractere/símbolo.
- A troca de caractere pela tecla 1 virou a **paleta** na
  fileira de baixo, alcançável também pelo joystick 1, com
  símbolo pedido por quadro e bônus de +5.
- Níveis, tempo, limite de erros, apagar célula, vidas,
  cota de quadros, pontos e bônus são acréscimos do padrão
  da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/line-drawer.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `line-drawer.wav` / `line-drawer.cas` | `line-drawer-basic.wav` / `line-drawer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `line-drawer-mono.wav` / `line-drawer-mono.cas` | `line-drawer-mono-basic.wav` / `line-drawer-mono-basic.cas` |
| SG6 em blocos | `line-drawer-sg6.wav` / `line-drawer-sg6.cas` | `line-drawer-sg6-basic.wav` / `line-drawer-sg6-basic.cas` |

Na CG6, papel e textos amarelos sobre fundo azul, moldura
vermelha, tinta verde, erro e cursor vermelhos e pontinhos
do modelo azuis. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `line-drawer` | `$3405` |
| `line-drawer-basic` | `$35E3` |
| `line-drawer-mono` | `$342A` |
| `line-drawer-mono-basic` | `$3608` |
| `line-drawer-sg6` | `$3450` |
| `line-drawer-sg6-basic` | `$362E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o desenho-modelo, escolhe o símbolo pedido na paleta e
  traça o quadro célula a célula — fecha a cota de 2
  quadros pelo teclado e um quadro pelo joystick 1, além
  de pintar errado e apagar, troca de símbolo, pausa, cota
  3 e derrota por erros demais:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
