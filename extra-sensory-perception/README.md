# Extra-Sensory Perception — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 290 da frente ZX 81 - MC 1000. O computador
pensa um número e não conta: ajuste o palpite, aperte M
e leia a mente dele pelas dicas de maior ou menor antes
que os palpites — ou o tempo — acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and the
Rider”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Extra-Sensory Perception**, listagem para ZX81 em
  ***Making the Most of Your ZX81***, de **Tim Hartnell**
  (Reston, **1981**), página **28**;
- o corpo da edição confere a mecânica: o programa
  (intitulado *GUESS MY NUMBER* na listagem) pensa um
  número **de 0 a 99** e o jogador tem **5 palpites**,
  recebendo **HIGHER** ou **LOWER** a cada erro; ao
  acertar, ganha um título de brincadeira sorteado
  (“MASTER OF ESP” entre eles).

Anti-duplicado: slug `extra-sensory-perception`, título e
fonte livro+ano+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres; “Guess My
Number” também está livre. Candidatos descartados:
*High Noon at the Old Intergalactic* (mesmo livro, p. 72),
por colidir com o **High Noon** já convertido, e *Hot
Sauce* (p. 58), já reservado por outro conversor desta
sequência 290. A pasta reservada
`the-horse-and-the-rider/` foi renomeada para
`extra-sensory-perception/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** muda o palpite de 1 em 1, **A/Z** muda de 10 em
  10 (no joystick 1, esquerda/direita e cima/baixo) e
  **M** (ou fogo) faz o palpite.
- Errou, a dica diz **MAIOR...** ou **MENOR...** — e
  **QUENTE** quando o palpite está a 5 ou menos do
  segredo. O intervalo ainda possível estreita na barra
  verde e na linha `ENTRE lo E hi`; o marcador vermelho
  mostra onde o palpite está na faixa.
- **Níveis (A):** fácil, número de **0 a 49**, **6
  palpites** e 45 s por rodada; normal, **0 a 99** com
  **5 palpites** (como no original) e 35 s; difícil,
  **0 a 199**, 6 palpites e 30 s. Palpite errado vale 5
  pontos; acertar vale 100, mais 30 por palpite que
  sobrou, mais 2 por segundo restante — e acertar de
  primeira rende 100 extras de telepatia.
- Esgotar os palpites (o segredo é revelado na mensagem
  e na barra) ou o tempo custa uma vida. São 3 vidas; na
  metade da cota ganha-se uma vida extra.
- **Cota:** 6 acertos (padrão) ou 10. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as
  linhas de informação mostram palpite e tempo
  (`PALPITE 24 T43`) e o intervalo (`ENTRE 11 E 49`).

## Adaptações declaradas

- O palpite digitado do original virou palpite ajustado
  na tela (O/P, A/Z, M), com a barra do intervalo
  conhecido, o marcador do palpite e os quadradinhos de
  palpites usados/restantes.
- A dica **QUENTE** (a 5 ou menos), o tempo por rodada,
  os níveis fácil/difícil em volta do normal original
  (0–99, 5 palpites), a cota de 6/10 acertos, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o número pensado
  pelo computador, a faixa 0–99, os 5 palpites e as
  respostas maior/menor.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/extra-sensory-perception.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `extra-sensory-perception.wav` / `.cas` | `extra-sensory-perception-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `extra-sensory-perception-mono.wav` / `.cas` | `extra-sensory-perception-mono-basic.wav` / `.cas` |
| SG6 em blocos | `extra-sensory-perception-sg6.wav` / `.cas` | `extra-sensory-perception-sg6-basic.wav` / `.cas` |

Na CG6, noite azul, mentalista e palpite vermelhos,
mesa e intervalo verdes, textos e bola de cristal
amarelos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `extra-sensory-perception` | `$2FE0` |
| `extra-sensory-perception-basic` | `$31BE` |
| `extra-sensory-perception-mono` | `$2F83` |
| `extra-sensory-perception-mono-basic` | `$3161` |
| `extra-sensory-perception-sg6` | `$2FC1` |
| `extra-sensory-perception-sg6-basic` | `$319F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o intervalo conhecido e palpita pelo meio dele
  (busca binária) — fecha a cota de 6 acertos pelo
  teclado e um acerto pelo joystick 1, além de palpite
  errado com dica e intervalo estreitando, rodada
  perdida por palpites esgotados, pausa, cota 10 e
  derrota por tempo:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
