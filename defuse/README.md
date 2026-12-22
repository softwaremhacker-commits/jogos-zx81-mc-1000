# Defuse — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 458 da frente ZX 81 - MC 1000. Uma bomba está
escondida num prédio de 100 × 100 × 100 salas e o seu detector
dá um sinal mais forte quanto mais perto você sonda — mas cada
sonda consome 10 segundos do prazo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pitchforkers
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela regra de
troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Defuse**, de **Raymond Fowkes**, type-in na revista
  ***SYNC***, vol. 1, nº 5, **setembro/outubro de 1981**,
  pp. **35–36** (“The race against the clock”), adaptado ao
  ZX80 de 1K a partir do livro *More Basic Computer Games*;
- a edição para a família 8K — **ZX81/TS1000** — saiu na seção
  **8K Updates** da ***SYNC*** vol. 3, nº 1,
  **janeiro/fevereiro de 1983**;
- o corpo da edição confirma a mecânica: você é o chefe de
  segurança de um prédio de 100 andares, 100 salas de
  comprimento e 100 de largura; o detector emite um sinal que
  fica mais forte perto da bomba; o prazo é de 200 segundos e
  cada coordenada testada (comprimento, largura, altura)
  consome 10 segundos.

Anti-duplicado: slug `defuse`, título e fonte foram conferidos
no catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen — livres. Candidatos
descartados pelo corpo da edição: Tourist Trap (ZX Computing,
verão de 1982) é programa de **ZX80 4K**, não ZX81; Ganeymede
II já foi convertido na sequência 361; Paintpad, Clearance e
Generate (Sinclair Programs, set/out de 1982) são de
**Spectrum**. A pasta reservada
`cogitado-pitchforkers-apprentice-rat/` foi renomeada para
`defuse/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 bombas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A bomba está num ponto **L** (comprimento), **W** (largura)
  e **H** (altura), cada eixo de 0 a 99. A sonda começa em
  0, 0, 0, já com o sinal inicial na tela. **A/Z** escolhe o
  eixo (o `>` marca o eixo ativo), **O/P** ajusta o valor de
  1 em 1 (segurar repete) e **M** (ou fogo) **sonda** o ponto.
  No joystick 1, as direções e o fogo fazem o mesmo.
- O **sinal** vai de 0 a 9999 e sobe conforme a sonda se
  aproxima da bomba (a barra no pé do prédio acompanha); o
  `+`/`-` ao lado mostra se o sinal subiu ou caiu na última
  sonda. Ajustar as coordenadas não muda o sinal — só sondar
  mede de novo, e **cada sonda custa 10 segundos**.
- Acertar as três coordenadas **desarma** a bomba e vale
  **100 + segundos restantes + 25 por nível**. Se o prazo
  zerar, o prédio **explode**, custa uma vida e a tela revela
  onde a bomba estava (“ERA …”).
- **Nível fácil:** 300 s e dica “QUENTE!”/“FRIO...” a cada
  sonda. **Normal:** 200 s (o prazo do original). **Difícil:**
  150 s e sinal arredondado à centena.
- **Cota:** 3 bombas (padrão) ou 5. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, bombas desarmadas/cota e vidas; a
  linha de cima mostra o tempo restante e as sondas da rodada.

## Adaptações declaradas

- Do original vêm o prédio 100 × 100 × 100, os três eixos
  L/W/H, o detector com sinal mais forte perto da bomba, o
  prazo de 200 s no nível normal e os 10 s por sonda. A
  fachada do prédio, o marcador em cruz (L × H), a barra do
  sinal e a sirene são desenho próprio.
- O sinal é calculado como `9999 − 33 × distância` (distância
  de Manhattan entre sonda e bomba); a entrada de coordenadas
  digitadas virou ajuste com A/Z e O/P, eixo a eixo.
- Níveis de 300/150 s, dica quente/frio, sinal grosso no
  difícil, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/defuse.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `defuse.wav` / `defuse.cas` | `defuse-basic.wav` / `defuse-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `defuse-mono.wav` / `defuse-mono.cas` | `defuse-mono-basic.wav` / `defuse-mono-basic.cas` |
| SG6 em blocos | `defuse-sg6.wav` / `defuse-sg6.cas` | `defuse-sg6-basic.wav` / `defuse-sg6-basic.cas` |

Na CG6, céu azul, prédio amarelo com janelas e marcador
vermelhos, barra do sinal amarela sobre o chão verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos e as coordenadas em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas, e a grade só é remontada quando marcador,
  barra, sirene ou explosão mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `defuse` | `$32DA` |
| `defuse-basic` | `$34B8` |
| `defuse-mono` | `$3269` |
| `defuse-mono-basic` | `$3447` |
| `defuse-sg6` | `$32F5` |
| `defuse-sg6-basic` | `$34D3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que sonda
  na origem, aproxima o eixo L, desarma três bombas pelo
  teclado fechando a cota (com explosão e vida extra da
  metade no caminho), além de pausa, cota 5, nível difícil,
  desarme e derrota pelo joystick 1:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
