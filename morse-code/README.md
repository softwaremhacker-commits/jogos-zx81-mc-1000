# Morse Code — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 326 da frente ZX 81 - MC 1000. A lâmpada da torre
mostra o código em pontos e traços e pergunta: que letra é?
Escolha entre quatro cartões antes de gastar as três
tentativas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Frogs Asking
for a King”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (variantes
*The Frogs Desiring a King* e *The Frogs Who Desired a King*
já foram cogitadas em sequências anteriores). Pela regra de
troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Morse Code**, de **R. S. P. Humpleby**, de Heckmondwike,
  West Yorkshire, type-in **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, página **46**;
- o corpo da edição confere a mecânica: o programa mostra os
  códigos do alfabeto em ordem aleatória e pede a letra
  certa; ao fim do alfabeto, dá o total de acertos; os
  códigos da listagem vão em ordem alfabética como
  referência para quem não conhece Morse; cabe em 1K RAM. A
  listagem dá três tentativas por letra.

Anti-duplicado: slug `morse-code`, título, variante `morse`
e a fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen — livres. *Morse
Trainer* (Tim Hartnell, 1983, escutar/transmitir) é outro
programa, de outra fonte, já convertido. Candidatos
descartados: Stopwatch (o corpo da edição de maio/junho de
1982 prova que é ZX80), Wizard Wiz (escrito para ZX80, com
alterações para ZX81) e Cricket Averages (programa longo
demais para a revista, sem listagem publicada). A pasta
reservada `cogitado-frogs-king/` foi renomeada para
`morse-code/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 letras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de informação mostra o **código** em pontos e
  traços (ex.: `CODIGO - - .`) e a tentativa; a cena mostra
  o mesmo código em sinais grandes ao lado da lâmpada da
  torre, e quatro **cartões** com letras em grade 2×2.
- **O/P** circula pelos cartões pulando os eliminados,
  **A/Z** sobe/desce na grade e **M** (ou fogo) confirma.
  Ao confirmar, a lâmpada **transmite** o código sinal a
  sinal, com som, antes do veredito. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **3 tentativas** por letra, como no original: cartão
  errado é eliminado (vira X); na terceira errada, a letra
  certa é revelada e custa uma vida. Acerto vale 100 pontos
  mais 25 por nível, menos 25 por erro já gasto na letra.
- **Nível:** fácil só códigos de até 2 sinais, normal até 3,
  difícil o alfabeto todo. Os cartões errados têm, quando
  possível, código do mesmo comprimento que o da letra.
- **Cota:** 6 letras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, letras/cota e vidas.

## Adaptações declaradas

- O original percorre o alfabeto inteiro e dá o total de
  acertos; aqui cada letra é uma rodada com cota de 6/10,
  níveis por comprimento do código, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
- A resposta digitada do original virou escolha entre 4
  cartões, com eliminação do cartão errado; a transmissão
  pela lâmpada ao confirmar e os distratores de mesmo
  comprimento são acréscimos declarados. Do original vêm o
  código em ordem aleatória pedindo a letra, as três
  tentativas e a referência alfabética (na ajuda).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/morse-code.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `morse-code.wav` / `morse-code.cas` | `morse-code-basic.wav` / `morse-code-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `morse-code-mono.wav` / `morse-code-mono.cas` | `morse-code-mono-basic.wav` / `morse-code-mono-basic.cas` |
| SG6 em blocos | `morse-code-sg6.wav` / `morse-code-sg6.cas` | `morse-code-sg6-basic.wav` / `morse-code-sg6-basic.cas` |

Na CG6, céu azul, torre e cartões eliminados vermelhos,
lâmpada, sinais e textos amarelos, cartão escolhido verde.
Na RG6, desenhos pretos sobre fundo branco, com o cartão
escolhido em branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e o cartão
escolhido em azul.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só cartões, código e linhas de
  informação alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `morse-code` | `$307B` |
| `morse-code-basic` | `$3259` |
| `morse-code-mono` | `$309D` |
| `morse-code-mono-basic` | `$327B` |
| `morse-code-sg6` | `$313E` |
| `morse-code-sg6-basic` | `$331C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  letra, confere o código contra a tabela Morse completa,
  erra dois cartões (eliminados), acerta na terceira, fecha
  a cota de 6 pelo teclado e uma letra pelo joystick 1, além
  de níveis, pausa, cota 10, limite da grade e derrota por
  três letras reveladas:
  - CG6: **111/111**;
  - RG6: **112/112** (checagem extra preto sobre branco);
  - SG6: **111/111**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
