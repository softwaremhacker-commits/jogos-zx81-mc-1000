# Alphabet Soup — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 568 da frente ZX 81 - MC 1000. Uma letra secreta
boia na sopa: chute letras do alfabeto e use a dica
antes/depois para pescá-la antes de acabarem as chances.

## Origem e troca declarada

O cogitado reservado da sequência era **“Northpowdermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Alphabet Soup**, de **Charles Bissel**, type-in para
  **ZX81 1K**;
- publicado na ***Sinclair User*** nº **23**, **fevereiro de
  1984**, p. **105**, na seção Starter Pack;
- o corpo da edição confere a máquina e a mecânica:
  adivinhar a letra escolhida pelo computador, com **seis
  chances** e uma dica se a letra escolhida está **antes ou
  depois** no alfabeto. Não é Spectrum nem ZX80.

Anti-duplicado: slug `alphabet-soup`, título, autor e
fonte+edição+página foram conferidos nos 3 catálogos, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por colisão de título/variante na busca: Four in
a Row (Connect Four já convertido), Pit with Monsters
(Monster Pit já convertido), Pontoons (Pontoon já
convertido), Sinclair Snooker e Smaug's Lair (Snooker e
Smaug já convertidos) e ZX Bingo (Mini Bingo já convertido).
A pasta reservada `cogitado-northpowdermen-apprentice-rat/`
foi renomeada para `alphabet-soup/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 letras), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada tigela esconde uma **letra secreta**. Embaixo, o
  alfabeto **A–Z** em duas fileiras: **O/P** e **A/Z** movem
  o cursor e **M** (ou fogo) chuta a letra. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Chute errado dá a dica **“DEPOIS DE X”** ou **“ANTES DE
  X”** e apaga da faixa destacada as letras impossíveis.
- **Nível fácil:** 8 chances e 60 s por tigela.
  **Normal:** 6 chances — como no original de 1984 — e 45 s.
  **Difícil:** 5 chances e 30 s.
- Acertar vale **50 + 25 por nível + 10 por chance restante
  + segundos restantes**; ficar sem chances ou sem tempo
  custa uma vida e revela a letra (“ERA X”).
- A **bolha** cruza o topo de tempos em tempos (aviso
  “BOLHA VEM!”); se atravessar antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 4 letras (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, além de
  tempo e chances (`TEMPO 37 CHAN 8`).

## Adaptações declaradas

- Do original vêm a letra secreta, as seis chances do nível
  normal e a dica antes/depois. A tigela de sopa com colher
  mexendo e letrinhas boiando, a faixa do alfabeto com
  cursor e faixa possível destacada são desenho próprio.
- Os níveis fácil/difícil (8/5 chances), o relógio por
  tigela, a bolha que rouba tempo, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/alphabet-soup.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphabet-soup.wav` / `alphabet-soup.cas` | `alphabet-soup-basic.wav` / `alphabet-soup-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alphabet-soup-mono.wav` / `alphabet-soup-mono.cas` | `alphabet-soup-mono-basic.wav` / `alphabet-soup-mono-basic.cas` |
| SG6 em blocos | `alphabet-soup-sg6.wav` / `alphabet-soup-sg6.cas` | `alphabet-soup-sg6-basic.wav` / `alphabet-soup-sg6-basic.cas` |

Na CG6, fundo azul, sopa e alfabeto amarelos, letrinhas e
cursor vermelhos, mesa verde. Na RG6, desenho preto sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e o alfabeto em
fonte de blocos 3×5.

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
| `alphabet-soup` | `$31FD` |
| `alphabet-soup-basic` | `$33DB` |
| `alphabet-soup-mono` | `$318C` |
| `alphabet-soup-mono-basic` | `$336A` |
| `alphabet-soup-sg6` | `$3182` |
| `alphabet-soup-sg6-basic` | `$3360` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/letra certa, espera a bolha cruzar e roubar tempo,
  acerta e erra de propósito até acabar as chances, fecha a
  cota de 4 letras pelo teclado, deixa o tempo esgotar, além
  de pausa, cota 6, nível difícil e derrota pelo joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
