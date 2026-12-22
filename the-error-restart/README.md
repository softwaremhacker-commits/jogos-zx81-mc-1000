# The 'Error' Restart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 470 da frente ZX 81 - MC 1000.
O restart de erro do ZX81 vira quiz:
diante de uma pergunta sobre a rotina,
escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Ashmen Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Error' Restart**, seção da listagem
  da **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan**
  (Melbourne House, **1982**): o restart em
  0008 (RST 08) copia CH-ADD para X-PTR e
  salta para ERROR-2 em 0056, que pega o
  byte de código logo após o RST, guarda-o
  em ERR-NR, restaura a pilha a partir de
  ERR-SP e segue para SET-MEM; ERR-NR com
  FF é o relatório 0, sem erro;
- o sumário e o corpo da edição conferem:
  a Parte A lista THE 'ERROR' RESTART logo
  depois de THE 'START' e antes de THE
  'PRINT A CHARACTER' RESTART, e o corpo a
  traz em 0008 com esses endereços. É
  material do ZX81/TS1000, não de Spectrum
  nem de ZX80 (a rotina equivalente do
  ZX80, em outra listagem, é diferente).

Anti-duplicado: slug `the-error-restart`,
título e fonte livro+ano+seção foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen
(`error-restart`) e as pastas criadas em
paralelo na sequência 470 — livres.
Distinto de **Error Code Summary** (a
tabela de códigos do ZX81 Pocket Book,
1981, sequência 420) e de **The 'Print a
Character' Restart** (a seção seguinte do
mesmo livro, sequência 468), já convertidos
de outras fontes/seções. Nenhum substituto
foi abandonado por colisão nesta tarefa. A
pasta reservada
`cogitado-ashmen-apprentice-rat/` foi
renomeada para `the-error-restart/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas da rotina: **ENDERECO**
  (o restart fica em 0008), **X-PTR** (CH-ADD
  é copiado para X-PTR), **CODIGO** (o byte
  após o RST 08 guarda o código), **ERR-NR**
  (o código é guardado em ERR-NR), **PILHA**
  (SP é restaurada de ERR-SP), **SEM ERRO**
  (ERR-NR vale FF) e **ERROR-2** (o salto vai
  para 0056).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (0000/0010/0038,
  ERR-NR/D-FILE/VARS, NOME/LINHA/TECLA,
  CH-ADD/X-PTR/FRAMES, RAMTOP/STKEND/D-FILE,
  00/01/0F, 0053/0010/03CB); **M** (ou
  fogo) confirma. Erro ou tempo esgotado
  custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de ENDERECO e SEM
  ERRO. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é uma listagem comentada
  da ROM; virou partida solo curta: quiz de
  4 cartões sobre as 7 perguntas da rotina,
  com distratores vizinhos, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Da seção vêm o tema, o título e os
  fatos (0008, CH-ADD para X-PTR, byte de
  código, ERR-NR, ERR-SP, FF sem erro,
  ERROR-2 em 0056).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-error-restart.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-error-restart.wav` / `.cas` | `the-error-restart-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-error-restart-mono.wav` / `.cas` | `the-error-restart-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-error-restart-sg6.wav` / `.cas` | `the-error-restart-sg6-basic.wav` / `.cas` |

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
| `the-error-restart` | `$3594` |
| `the-error-restart-basic` | `$3772` |
| `the-error-restart-mono` | `$35B7` |
| `the-error-restart-mono-basic` | `$3795` |
| `the-error-restart-sg6` | `$3738` |
| `the-error-restart-sg6-basic` | `$3916` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da rotina,
  cartões distintos e resposta única, move
  o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além
  de Q inerte, pausa, cota 10 e derrota por
  erros:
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
