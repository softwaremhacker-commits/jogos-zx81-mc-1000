# Setting up the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 446 da frente ZX 81 - MC 1000. Ligar o
ZX81: a TV vai em que sinal e canal? A fonte é de
quantos volts? Para ouvir e gravar a fita, o que
se liga? O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Students Apprentice and the Rat"** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Setting up the ZX81**, capítulo 1 de
  **ZX81 BASIC Programming**, de **Steven
  Vickers**, **Sinclair Research**, 2ª edição
  **1981**, página **5**;
- o sumário e o corpo do capítulo foram
  conferidos: ele trata de ligar o ZX81 na TV
  (sinal UHF, canal 36), a fonte de 9V, as
  ligações EAR/MIC do gravador de fitas, o
  cursor K de palavra-chave e a expansão de
  memória RAM.

Anti-duplicado: slug `setting-up-the-zx81`,
título e fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Títulos
parecidos já convertidos (Character Set, User
Character Set, Useful Subroutines, Using Machine
Code) são outros capítulos/fontes e não foram
reusados.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com o enunciado no quadro (linhas
  10–40): a TV usa sinal `UHF`, no canal `36`, a
  fonte é de `9V`, ouvir a fita usa `EAR`, gravar
  usa `MIC`, o cursor K é palavra-`CHAVE` e atrás
  liga o pacote de `RAM`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores do próprio tema; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do cursor K e da RAM.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o capítulo de instalação do
  manual do ZX81; virou partida solo curta:
  quiz de 4 cartões sobre o capítulo, 7 perguntas
  girando, distratores, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm o tema e as regras
  perguntadas (TV UHF canal 36, fonte 9V,
  EAR/MIC, cursor K e expansão RAM).
- As respostas foram abreviadas para caber no
  quadro e nos cartões (`UHF`, `36`, `9V`, `EAR`,
  `MIC`, `CHAVE`, `RAM`).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/setting-up-the-zx81.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `setting-up-the-zx81.wav` / `.cas` | `setting-up-the-zx81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `setting-up-the-zx81-mono.wav` / `.cas` | `setting-up-the-zx81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `setting-up-the-zx81-sg6.wav` / `.cas` | `setting-up-the-zx81-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `setting-up-the-zx81` | `$2FBD` |
| `setting-up-the-zx81-basic` | `$319B` |
| `setting-up-the-zx81-mono` | `$2FE0` |
| `setting-up-the-zx81-mono-basic` | `$31BE` |
| `setting-up-the-zx81-sg6` | `$3161` |
| `setting-up-the-zx81-sg6-basic` | `$333F` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é a resposta do capítulo,
  move o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
