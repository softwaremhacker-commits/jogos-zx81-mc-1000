# Ants — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 283 da frente ZX 81 - MC 1000. As formigas invadem
a toalha do piquenique atrás do pote de mel: conte quantas
eram, veja algumas marcharem para o formigueiro e responda
quantas saíram e quantas ficaram — antes que a mariposa
roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fly and the
Moth”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Ants**, de **Ms Goodridge**, type-in para **ZX81 1K**;
- publicado na ***ZX Computing*** de **junho/julho de 1983**,
  **p. 45**, um dos seis programas educativos “Six of the
  best”, para ajudar crianças na aritmética simples;
- o corpo da edição confere a mecânica: aparece “There are
  x ants” (x até 20), as formigas são desenhadas, algumas
  são apagadas e surge a pergunta **TAKEN?** — quantas foram
  retiradas; acertando, vem **LEFT?** — quantas ficaram na
  tela; errando, aparece **WRONG** e o jogo recomeça.

Anti-duplicado: slug `ants`, título e fonte foram conferidos
no catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
**Ant Attack**, o **Party Game** (troca de Ants in the Pants)
e o **Mandala Checkers** (troca de The Ants Go Marching) são
outros títulos e outras mecânicas; **Snuffles** e **Honey
Man**, também de mel, já foram convertidos. A pasta reservada
`the-fly-and-the-moth/` foi renomeada para `ants/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pares), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada anuncia **FORMIGAS: X** e mostra as formigas na
  toalha, entre o **pote de mel** e o **formigueiro**, com
  uma pausa para contar. Depois, as que saem **marcham uma a
  uma** para o formigueiro.
- Pergunta 1: **SAIRAM?** Pergunta 2: **FICARAM?** As
  respostas vão em **quatro cartões numéricos** — um deles é
  a troca sair/fica, de isca. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** 4 a 10 formigas, 30 s por pergunta.
  **Normal:** 8 a 16, 25 s. **Difícil:** 12 a 20 (o teto do
  original), 20 s.
- Acertar vale **25 + 10 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta (“SAIRAM 9”, “FICARAM 3”).
- A **mosca** ronda o pote de mel e a **mariposa** cruza o
  topo de tempos em tempos (aviso “MARIPOSA VEM!”); se chegar
  ao formigueiro antes da sua resposta, rouba **5 s** do
  relógio.
- **Cota:** 6 pares de respostas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante — e o mel se
  salva.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, pares/cota e vidas, o total de
  formigas e o tempo com a pergunta (`9S SAIRAM?`).

## Adaptações declaradas

- Do original vêm o anúncio do total (até 20), as formigas
  desenhadas, algumas sumindo e as duas perguntas em ordem —
  quantas saíram, quantas ficaram — com erro encerrando a
  rodada. A toalha de piquenique, o pote de mel, o
  formigueiro, a pausa para contar e a marcha uma a uma são
  a encenação desta conversão.
- As respostas digitadas do original viram quatro cartões
  numéricos, com a troca sair/fica como isca e vizinhos como
  distrações.
- A mosca, a mariposa que rouba tempo, o relógio por
  pergunta, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/ants.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ants.wav` / `ants.cas` | `ants-basic.wav` / `ants-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ants-mono.wav` / `ants-mono.cas` | `ants-mono-basic.wav` / `ants-mono-basic.cas` |
| SG6 em blocos | `ants-sg6.wav` / `ants-sg6.cas` | `ants-sg6-basic.wav` / `ants-sg6-basic.cas` |

Na CG6, grama verde, toalha e pote amarelos, formigas e mosca
vermelhas, mariposa azul. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos e os cartões em fonte de
blocos 3×5.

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
| `ants` | `$3A4F` |
| `ants-basic` | `$3C2D` |
| `ants-mono` | `$39ED` |
| `ants-mono-basic` | `$3BCB` |
| `ants-sg6` | `$37F7` |
| `ants-sg6-basic` | `$39D5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere total/saíram/ficaram e as
  formigas na toalha, espera a mariposa cruzar e roubar
  tempo, acerta as duas perguntas, erra de propósito, fecha a
  cota de 6 pares pelo teclado, deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **108/108**;
  - RG6: **109/109** (checagem extra preto sobre branco);
  - SG6: **108/108**.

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
