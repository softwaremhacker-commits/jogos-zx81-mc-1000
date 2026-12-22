# Currency Conversion — ZX 81 → MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 632 da fila A de conversões ZX 81 → MC-1000 (placar 2.520/2.518).

## Origem e troca declarada

O cogitado desta sequência, **"Drake Men / Apprentice Rat"**, não tem edição
ZX81/TS1000 confirmada nas buscas. Aplicada a regra de troca, o substituto é
**Currency Conversion**, de **J Howard**, type-in ZX81 1K publicado na seção
**The 1K Corral** da revista **ZX Computing**, edição de **dezembro de
1983/janeiro de 1984**, **p. 50**. O corpo da edição foi conferido: é um
programa curto que converte libras esterlinas em dólares americanos, marcos
alemães, francos suíços e francos franceses, mantendo o resultado na tela por
cerca de 15 segundos para anotação e avisando que as taxas precisam estar
atualizadas no dia do cálculo. Não é Spectrum nem ZX80.

Anti-duplicado rigoroso: título, slug `currency-conversion`, variantes com/sem
hífen e fonte+edição+página conferidos em `CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`, no `repo/` e em todas as pastas
`sequencia-*/`, incluindo 631/632 — livre. A pasta reservada
`cogitado-drakemen-apprentice-rat/` só foi renomeada para
`currency-conversion/` depois de confirmar o destino livre.

Não confundir com **Currency Converter** (`currency-converter/`), de Bob
Perrigo e Tim Hartnell, *ZX Computing*, verão de 1982 (nº 1), p. 23, já
convertido em sequência anterior: título, autores, edição e página são
diferentes, e a mecânica também — lá se escolhe quanto o cliente recebe ao
trocar moedas; aqui há rodízio de tipos de pergunta.

Sem ROM, código, arte ou listagem copiados; mecânica recriada a partir do
corpo da edição, com adaptações declaradas abaixo.

## Como jogar

Você atende numa casa de câmbio. Cada pergunta mostra 4 cartões (2×2) e uma
barra de tempo; a tabela de taxas fica sempre na tela (`D1.5 M4 S3 F12`).

- Taxas redondas de época (adaptação declarada): 1 libra = 1,50 dólar,
  4,00 marcos, 3,00 francos suíços, 12,00 francos franceses.
- Rodízio de 4 tipos de pergunta: libras → moeda; moeda → libras (inversa);
  qual moeda dá mais/menos unidades; qual é a taxa.
- **O/P** move o cursor na horizontal, **A/Z** na vertical, **M** confirma.
  No joystick 1: direções e fogo. Quem começa escolhe o controle (teclado ou
  joystick 1), sem misturar; **Q é inerte no teclado** (é o "baixo" do
  joystick 1).
- Acerto vale 100 pontos + 2 por segundo restante. Erro ou tempo esgotado
  perde uma vida (3 vidas).
- **A** no título alterna o nível (fácil/normal/difícil: tempo por pergunta
  de 45/30/20 s e alternativas erradas mais longe ou mais perto da certa).
- **B** no título alterna a cota: **6 ou 10 acertos**.
- **H** abre a ajuda. **ESPAÇO** pausa (ENTER volta, R recomeça, T título).
- Na metade da cota, vida extra. Ao fechar a cota, bônus de 300 pontos +
  100 por vida restante.
- Textos em pt-BR, sem acentos.

## Versões e fitas

Mesmo fonte C (`src/currency-conversion.c`) para as três versões, cada uma
com fita principal gaming/TLOAD e fita reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `currency-conversion.wav/.cas` | `currency-conversion-basic.wav/.cas` |
| RG6 mono (`-DMONO`) | `currency-conversion-mono.wav/.cas` | `currency-conversion-mono-basic.wav/.cas` |
| SG6 blocos (`-DSG6`) | `currency-conversion-sg6.wav/.cas` | `currency-conversion-sg6-basic.wav/.cas` |

Recompilar tudo com `./build.sh` (z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`; o script confere `BSS_END < $4000` nos 6 builds).

| Build | BSS_END |
|---|---|
| currency-conversion | $30EE |
| currency-conversion-basic | $32CC |
| currency-conversion-mono | $3117 |
| currency-conversion-mono-basic | $32F5 |
| currency-conversion-sg6 | $3210 |
| currency-conversion-sg6-basic | $33EE |

## Técnica

- Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta via
  AY-3-8910 reescrevendo o registrador 7 a cada varredura.
- Desenho incremental: só o cartão que muda de seleção e a barra de tempo
  são redesenhados durante a pergunta.
- CG6 colorida; RG6 fiel preto sobre branco; SG6 em tela cheia de blocos,
  placar também em blocos (sem misturar texto e blocos célula a célula).
- Cabe em 16 KB (`BSS_END < $4000` nos 6 builds).

## Previews e testes

Previews gerados pelo smoke e conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

Smoke sem pokes (`tests/smoke_z80.py`, via `/tmp/z80venv/bin/python`), verde
nas 3 versões jogando de verdade pelo teclado e pelo joystick 1 (acerto nos
4 tipos de pergunta, metade com vida extra, cota fechada com bônus, pausa
ENTER/R/T, ajuda, nível/cota, Q inerte, derrota por erros):

- CG6: **86/86**
- RG6: **87/87** (checagem extra preto sobre branco)
- SG6: **86/86**

## Ressalvas

- Testes em emulador/simulação Z80, sem hardware real; comportamento no
  MAME4droid ainda não conferido pelo Marcelo.
- Na SG6 o texto é em blocos 3×3, como no padrão do conjunto; os cartões
  SG6 têm fundo preto com borda (a cor do bloco é por byte, texto sobre
  cartão colorido borraria).
- As taxas são redondas e de época, declaradas como adaptação — não servem
  para câmbio de verdade, como o próprio type-in original já avisava.
