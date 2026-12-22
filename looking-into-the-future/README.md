# Looking Into the Future — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 458 da frente ZX 81 - MC 1000.
A lista de desejos para o computador pessoal
do futuro, escrita em 1982: diante da
descrição de um desejo, o jogador escolhe,
entre quatro cartões, o número certo dele
na lista, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Cartwrights Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Cartwright's" —
só conto/fábula clássica e resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Looking Into the Future**, seção do
  capítulo 2 (**Talking to Computers**),
  página **6**, de **ZX81 BASIC Book**, de
  **Robin Norman** (Newnes, **1982**);
- o corpo da edição confere a mecânica: é o
  "departamento da bola de cristal", a lista
  dos 7 desejos do autor para o computador
  pessoal do futuro — (1) maior acordo sobre
  normas comuns; (2) comunicação por voz;
  (3) saída impressa barata, tipo máquina de
  escrever eletrônica; (4) memória permanente
  barata e sem fim; (5) saída em cor de alta
  definição, padrão TV; (6) programas baratos
  em forma simples encaixável; (7) ligação à
  rede mundial de dados. É material do ZX81,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `looking-into-the-future`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. Candidatos
descartados: **The character set** (capítulo
11, p. 75, de ZX81 BASIC Programming — já
reivindicado por uma irmã desta sequência
458, e título vizinho de Character Set, já
convertido de outra fonte) e **Using machine
code** (slug já convertido). A pasta reservada
`cogitado-cartwrights-apprentice-rat/` foi
renomeada para `looking-into-the-future/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com a lista dos
  7 desejos e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, descrevendo um desejo: normas
  comuns (**1**); voz com o computador (**2**);
  saída impressa barata (**3**); memória
  permanente sem fim (**4**); cor de alta
  definição tipo TV (**5**); programas
  encaixáveis (**6**); e rede mundial de
  dados (**7**).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e
  distratores vizinhos na lista; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o número certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nos desejos 5 (cores) e 7 (rede).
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

- A seção original é texto de especulação do
  livro; virou partida solo curta: quiz de
  4 cartões sobre os 7 desejos e a ordem deles
  na lista, com distratores, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Da seção vêm o tema, a lista e o
  título.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/looking-into-the-future.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `looking-into-the-future.wav` / `.cas` | `looking-into-the-future-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `looking-into-the-future-mono.wav` / `.cas` | `looking-into-the-future-mono-basic.wav` / `.cas` |
| SG6 em blocos | `looking-into-the-future-sg6.wav` / `.cas` | `looking-into-the-future-sg6-basic.wav` / `.cas` |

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
| `looking-into-the-future` | `$3269` |
| `looking-into-the-future-basic` | `$3447` |
| `looking-into-the-future-mono` | `$328C` |
| `looking-into-the-future-mono-basic` | `$346A` |
| `looking-into-the-future-sg6` | `$340D` |
| `looking-into-the-future-sg6-basic` | `$35EB` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o número
  certo do desejo, confere distratores distintos
  e na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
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
