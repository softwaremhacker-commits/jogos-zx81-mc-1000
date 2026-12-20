# Wordfit — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 281 da frente ZX 81 - MC 1000. Grade de palavras
cruzadas sem dicas: encaixe a palavra certa no espaço
destacado, guiado só pelas letras dos cruzamentos — e a
borracha cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Eagle and the
Owl”** (fábula de Esopo/La Fontaine). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Wordfit**, da **RAM Writer**, jogo ZX81 em código de
  máquina;
- resenhado por Nick Pearce na ***ZX Computing***,
  **junho/julho de 1983**, **p. 34**, seção Software Reviews
  (“A stitch in time?”);
- o corpo da resenha confere a mecânica: jogo tipo palavras
  cruzadas **sem dicas** — encaixar palavras numa grade de
  desenho aleatório; oito opções (grades 8×8, 12×12, 16×16
  ou 20×20, com ou sem inserção aleatória de vogais); não
  permite usar a mesma palavra duas vezes, só letras são
  aceitas; comandos de uma tecla (9 apaga a última letra,
  V limpa a casa, cursores movem pela grade), informações
  na tela (palavras inseridas, espaços, tamanhos) e COPY
  para a impressora.

Anti-duplicado: slug `wordfit`/`word-fit`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres. Candidatos descartados por colisão:
Space Mission (já convertido) e Duckshoot (colide com o
Duck Shoot já convertido). A pasta reservada
`the-eagle-and-the-owl/` foi renomeada para `wordfit/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
resenha, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra a **grade 8×8** entre prateleiras de
  livros, com um **espaço destacado** (horizontal ou
  vertical) e os **cruzamentos já preenchidos**: o padrão
  aparece no topo (ex.: `ENCAIXA -A-O`) e as letras dos
  cruzamentos vão desenhadas na grade. Embaixo, **quatro
  cartões de palavra** do mesmo tamanho — só uma encaixa
  nos cruzamentos, e nenhuma se repete na rodada. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** palavras de 4 letras com as **vogais
  inseridas** (a opção do original), 30 s por rodada.
  **Normal:** 5 letras com 2 cruzamentos, 25 s. **Difícil:**
  6 letras com 1 só cruzamento, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra certa (“ERA …”).
- A **borracha** cruza o topo de tempos em tempos (aviso
  “BORRACHA VEM!”); se chegar ao fim antes da sua resposta,
  rouba **5 s** do relógio. O lápis anda pela prateleira.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, o padrão
  a encaixar e o tempo com as palavras feitas
  (`T 19 FEITAS 0`).

## Adaptações declaradas

- Grade fixa 8×8 (a menor opção do original) com um espaço
  destacado por rodada, em vez de preencher a grade inteira
  letra a letra; os cruzamentos preenchidos e o padrão no
  topo substituem a digitação livre, e os 4 cartões
  substituem o vocabulário aberto — a palavra errada nunca
  encaixa nos cruzamentos e nenhuma se repete na rodada,
  como no original. Palavras próprias em pt-BR sem acentos
  (8 por nível, 24 no total). Do original vêm: grade sem
  dicas, desenho aleatório das casas bloqueadas, inserção
  de vogais no fácil, só letras e a contagem de palavras
  inseridas/espaços.
- A borracha que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/wordfit.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wordfit.wav` / `wordfit.cas` | `wordfit-basic.wav` / `wordfit-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wordfit-mono.wav` / `wordfit-mono.cas` | `wordfit-mono-basic.wav` / `wordfit-mono-basic.cas` |
| SG6 em blocos | `wordfit-sg6.wav` / `wordfit-sg6.cas` | `wordfit-sg6-basic.wav` / `wordfit-sg6-basic.cas` |

Na CG6, fundo azul, casas livres e cruzamentos amarelos,
espaço destacado e borracha vermelhos, casas bloqueadas e
prateleiras verdes. Na RG6, grade preta sobre fundo branco
(casa livre é um ponto, bloqueada/cruzamento têm miolo
branco, espaço destacado é cheio). Na SG6, os mesmos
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
| `wordfit` | `$3732` |
| `wordfit-basic` | `$3910` |
| `wordfit-mono` | `$36C0` |
| `wordfit-mono-basic` | `$389E` |
| `wordfit-sg6` | `$3542` |
| `wordfit-sg6-basic` | `$3720` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a borracha cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  palavras pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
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
