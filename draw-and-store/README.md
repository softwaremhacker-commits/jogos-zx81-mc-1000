# Draw and Store (ZX81) para o CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequencia 360 da frente ZX 81 - MC 1000. Trace o modelo
pontilhado com o lapis, sem gastar a tinta nem borrar o
papel, e guarde o quadro completo. Cota de 4 ou 6 quadros
guardados.

## Origem e troca declarada

O cogitado desta sequencia era "The Woodman and the Dog",
fabula de Esopo conferida livre no catalogo. Nas buscas
nao foi localizada edicao ZX81/TS1000 confirmada desse
titulo: e fabula, sem jogo ZX81 localizado. Pela regra de
troca do brief, foi convertido um type-in ZX81 confirmado
ainda nao convertido:

- **Draw and Store**, de **James John Hollandsworth**,
  type-in ZX81 2K (com versao 1K) na secao **Just for
  Fun** da revista **SYNC**, **vol. 2, no 6,
  novembro/dezembro de 1982**, **pp. 19-22** da secao
  (a pagina exata do item dentro da secao nao foi
  isolada; declara-se o intervalo, sem inventar pagina
  unica). Corpo da edicao conferido na pagina da edicao
  em Timex/Sinclair Computers: desenhar um desenho
  movendo um pixel com as teclas de direcao, deixando
  rastro ao segurar shift, guardar a tela numa matriz
  de caracteres com ENTER, salvar programa e matriz em
  fita e, ao iniciar, mostrar o desenho guardado ou
  apagar e comecar outro.

A pasta reservada `cogitado-woodman-dog/` foi renomeada
para `draw-and-store/` somente apos confirmar o destino
livre.

## Anti-duplicado

Titulo e slug `draw-and-store` conferidos livres no
catalogo `CATALOGO-ZX81.md`, em `repo/` e em todas as
`sequencia-*/`, incluindo variantes de grafia e slug com
e sem hifen e a fonte revista+edicao+paginas. Candidatos
examinados e descartados, conferindo o corpo da edicao
(o sumario pode indicar outra maquina ou outro titulo):

- Fire Brigade (Sinclair Programs jul/ago 1982, sumario
  p. 28): no corpo, a p. 28 traz Memory e Fire Escape;
  Fire Escape ja foi convertido.
- Ol'Faithful (mesma edicao, p. 41) e Stopwatch
  (Sinclair Programs mai/jun 1982, p. 32): programas
  para ZX80 no corpo da edicao.
- Cover the Box (Sinclair Programs jul/ago 1982, p. 42):
  baseado em Shut the Box, ja convertido.
- Paintpad, Clearance, Graphic Generator, Amaze e Cube
  Rotate (Sinclair Programs set/out 1982): Spectrum no
  corpo da edicao.
- Alphabet Sort (mesma edicao): no corpo e Alphabetical
  Sorting, ja convertido.
- House of Horrors (SYNC set/out 1982, p. 80): ZX80.
- Four Quadrants (SYNC mar/abr 1983): utilitario
  matematico de plotagem, nao jogo.

Nenhuma ROM, codigo, arte ou listagem foi copiado. A
mecanica foi recriada a partir da descricao publica do
corpo da edicao, com as adaptacoes declaradas abaixo.

## Como jogar

- Titulo: **A** nivel (facil/normal/dificil), **B** cota
  (4 ou 6 quadros), **H** ajuda, **ENTER** joga no
  teclado. Quem comeca escolhe o controle, sem misturar:
  teclado ou joystick 1.
- **O/P** esquerda/direita, **A/Z** sobe/desce o cursor
  na folha 20x10. **M** (ou fogo do joystick 1) liga e
  desliga o lapis: com o lapis ligado, entrar numa
  celula pinta; e o rastro com shift do original.
- Os pontos verdes sao o modelo do quadro (moldura,
  losango, cruz, triangulo, ziguezague, anel, nesta
  ordem). Pintar celula do modelo vale **10**; pintar
  fora e borrao: custa **5**, gasta tinta e conta erro.
  Celula ja pintada nao gasta tinta de novo; na moldura
  da folha nao pinta.
- Tinta do quadro: celulas do modelo mais folga do nivel
  (facil +18, normal +12, dificil +8). Limite de erros:
  facil 10, normal 7, dificil 5. Acabar a tinta ou
  passar do limite de erros perde uma vida e o quadro
  recomeca na forma seguinte.
- Quadro completo fica **guardado** e vale **500** mais
  **5** por tinta restante. Cota cumprida: bonus de
  **300** mais **100** por vida restante. 3 vidas; na
  metade da cota, vida extra.
- **ESPAÇO** pausa: ENTER volta, R recomeca, T titulo.
  **Q** e inerte no teclado: e o "baixo" do joystick 1.
- Textos em pt-BR sem acentos.

## Adaptacoes declaradas

- O desenho livre do original virou jogo de tracar o
  modelo pontilhado na folha 20x10, com formas
  procedurais proprias (nenhuma arte copiada).
- O rastro com shift virou o lapis ligado/desligado em
  M/fogo; guardar a tela na matriz virou guardar o
  quadro completo; salvar/recarregar da fita nao tem
  equivalente em jogo e virou a cota de quadros.
- Tinta, limite de erros, niveis, vidas, cota, bonus e
  pontuacao sao adaptacoes do padrao do conjunto.

## Versoes e fitas

Mesmo fonte C (`src/draw-and-store.c`), tres variantes,
cada uma com fita principal gaming/TLOAD e reserva
BASIC LOAD+RUN: 6 builds, 12 fitas WAV/CAS, `.bin` e
`.map` de cada build.

| Build | Variante | Fitas |
|---|---|---|
| `draw-and-store` | CG6 colorida, gaming | `.wav` / `.cas` |
| `draw-and-store-basic` | CG6 colorida, BASIC | `.wav` / `.cas` |
| `draw-and-store-mono` | RG6 preto sobre branco (`-DMONO`), gaming | `.wav` / `.cas` |
| `draw-and-store-mono-basic` | RG6 preto sobre branco, BASIC | `.wav` / `.cas` |
| `draw-and-store-sg6` | SG6 em blocos (`-DSG6`), gaming | `.wav` / `.cas` |
| `draw-and-store-sg6-basic` | SG6 em blocos, BASIC | `.wav` / `.cas` |

## Tecnica

- z88dk `+mc1000` local do Freeway, `-Cz--audio
  -Cz--fast`; `./build.sh` recompila os seis builds e
  confere **BSS_END < $4000** em todos.
- BSS_END conferidos: CG6 gaming `$392D`, CG6 BASIC
  `$3B0B`, RG6 gaming `$38AB`, RG6 BASIC `$3A89`, SG6
  gaming `$38B6`, SG6 BASIC `$3A94`.
- Modo de jogo (gaming mode), IRQ propria, matriz de
  teclado direta via AY-3-8910 com registrador 7
  reescrito a cada varredura, desenho incremental
  celula a celula.
- SG6 e tela cheia em blocos: nao mistura texto e
  blocos celula a celula; o placar tambem e em blocos.

## Previews e smoke

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png` (titulo e jogo, com o modelo
pontilhado, celulas pintadas, borrao, tinta e erros).

Smoke em `tests/smoke_z80.py`, sem pokes, com piloto que
le a grade da memoria e traca o modelo pelo teclado e
pelo joystick 1, mais pausa/R/T, cota 4/6, niveis, Q
inerte, borrao, metade da cota, vitoria, derrota por
erros, BSS e AY registrador 7:

- CG6: **96/96**
- RG6 (`-DMONO`): **97/97** (checagem extra preto sobre
  branco)
- SG6 (`-DSG6`): **96/96**

## Ressalvas

- O smoke nao prova fita, som, teclado/joystick fisicos
  nem temporizacao real; e simulacao Z80 sem pokes.
- A SG6 em blocos pode nao ser reproduzida fielmente
  pelo EMU1000; vale o comportamento em blocos aqui
  descrito.
- Fitas com `-Cz--fast` podem exigir recompilacao sem a
  opcao em hardware real.
