# More Places to Store Machine Code — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 461 da frente ZX 81 - MC 1000.
O capítulo sobre onde guardar código de
máquina no ZX81 vira quiz: diante de uma
pergunta sobre os esconderijos do código,
o jogador escolhe, entre quatro cartões,
o termo certo, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Wheelers Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Wheeler's" — só
conto/fábula clássica e resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **More Places to Store Machine Code**,
  capítulo 5, p. 39, de **Mastering Machine
  Code on Your ZX81 or ZX80**, de **Toni
  Baker** (**1981**);
- o sumário da edição confere a mecânica: o
  capítulo é um guia explícito do uso de
  linhas REM, da área de variáveis e das
  regiões protegidas da RAM. É material do
  ZX81, não de Spectrum.

Anti-duplicado: slug
`more-places-to-store-machine-code`, título
e fonte livro+ano+capítulo+página foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen — livres. A pasta
reservada `cogitado-wheelers-apprentice-rat/`
foi renomeada para
`more-places-to-store-machine-code/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com os
  7 termos e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre onde guardar código: onde
  o código fica escondido no BASIC (**REM**);
  a área que guarda as variáveis (**VARS**);
  o limite que protege o topo da RAM
  (**RAMTOP**); o arquivo que guarda a tela
  (**DFILE**); o fim da linha sendo editada
  (**ELINE**); a base da pilha de cálculo
  (**STKBOT**); e o ponteiro do próximo
  caractere a ler (**CHADD**).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com os termos embaralhados e
  distratores vizinhos no tema; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o termo certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de DFILE e CHADD.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina onde guardar
  código de máquina; virou partida solo
  curta: quiz de 4 cartões sobre os 7 termos
  dos esconderijos do código, com
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do
  capítulo vêm o tema, o título e os termos
  da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/more-places-to-store-machine-code.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `more-places-to-store-machine-code.wav` / `.cas` | `more-places-to-store-machine-code-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `more-places-to-store-machine-code-mono.wav` / `.cas` | `more-places-to-store-machine-code-mono-basic.wav` / `.cas` |
| SG6 em blocos | `more-places-to-store-machine-code-sg6.wav` / `.cas` | `more-places-to-store-machine-code-sg6-basic.wav` / `.cas` |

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
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `more-places-to-store-machine-code` | `$3246` |
| `more-places-to-store-machine-code-basic` | `$3424` |
| `more-places-to-store-machine-code-mono` | `$3269` |
| `more-places-to-store-machine-code-mono-basic` | `$3447` |
| `more-places-to-store-machine-code-sg6` | `$33EA` |
| `more-places-to-store-machine-code-sg6-basic` | `$35C8` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o termo
  certo, confere distratores distintos e na
  faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros:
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
