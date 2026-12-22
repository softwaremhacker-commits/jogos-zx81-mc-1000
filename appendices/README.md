# Appendices — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 463 da frente ZX 81 - MC 1000.
Os apêndices do livro, com informações
úteis para quem escreve programas, viram
quiz: diante de uma pergunta sobre os
anexos, o jogador escolhe, entre quatro
cartões, o termo certo, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Bargemen Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas, nem com as grafias
"Bargeman"/"Bargemen's" — só conto/fábula
clássica e resultados sem relação com o
ZX81. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Appendices**, p. 165, de **Mastering Machine Code on
  Your ZX81 or ZX80**, de **Toni Baker**
  (**1981**);
- o sumário da edição confere: os apêndices
  trazem informações úteis para quem escreve
  programas ("Useful information you might
  need when writing programs"). É material
  do ZX81, não de Spectrum.

Anti-duplicado: slug
`appendices`, título e fonte
livro+ano+seção+página foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. Distinto dos
demais capítulos já convertidos do mesmo
livro e de "Appendix A - The Character
Set", de outro livro. A pasta reservada
`cogitado-bargemen-apprentice-rat/`
foi renomeada para
`appendices/`
só após confirmar que o destino não existia.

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
  em ciclo, sobre os anexos do livro:
  a parte final, após o capítulo 17, são os
  **ANEXOS**; as informações deles são
  **UTEIS**; ajudam a escrever **CODIGO**;
  a consulta rápida vem em forma de
  **TABELA**; a relação ordenada de itens é
  a **LISTA**; os valores guardados na
  memória são os **DADOS**; e os anexos
  servem como **GUIA**.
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
  extras nas perguntas de LISTA e GUIA.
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

- Os apêndices originais reúnem informações
  úteis de consulta; viraram partida solo
  curta: quiz de 4 cartões sobre os 7 termos
  do tema, com distratores, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Da seção vêm o tema, o título e
  os termos da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/appendices.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `appendices.wav` / `.cas` | `appendices-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `appendices-mono.wav` / `.cas` | `appendices-mono-basic.wav` / `.cas` |
| SG6 em blocos | `appendices-sg6.wav` / `.cas` | `appendices-sg6-basic.wav` / `.cas` |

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
| `appendices` | `$3218` |
| `appendices-basic` | `$33F6` |
| `appendices-mono` | `$323B` |
| `appendices-mono-basic` | `$3419` |
| `appendices-sg6` | `$33BC` |
| `appendices-sg6-basic` | `$359A` |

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
