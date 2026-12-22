# Plotting a Projectile — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 576 da frente ZX 81 - MC 1000. O canhão à esquerda,
o alvo T à direita e a trajetória pontilhada desenhada no céu:
acerte o ângulo antes que os tiros acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“Sutherlinmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele foi
substituído por um clássico/type-in ZX81 confirmado ainda não
convertido:

- **Plotting a Projectile**, de **David Grosjean**, coluna
  *In and Out of SYNC*, revista ***SYNC*** vol. **3** n. **6**,
  **novembro/dezembro de 1983**, pp. **17-24**;
- o corpo da edição confere a versão TS1000/ZX81: as equações
  do projétil, o ângulo do canhão de 1 a 90 graus, o alcance de
  32.000 jardas, o alvo T sorteado entre 12.000 e 32.000
  jardas, o aviso de tiro curto ou longo em jardas, 5 alvos
  com no máximo 5 tiros por alvo e a derrota se o inimigo
  pegar o jogador antes de acertar.

Anti-duplicado: slug `plotting-a-projectile`, título, variantes
com e sem hífen e fonte+edição+páginas foram conferidos nos
três catálogos, em `repo/` e em todas as pastas `sequencia-*/`
das três faixas — livres. **Plotting Sine Curves**,
**Curve-plotting Graphics** e **Plotting and Printing**, já
convertidos, são outros títulos, de outras fontes e mecânicas.
A pasta reservada `cogitado-sutherlinmen-apprentice-rat/` foi
renomeada para `plotting-a-projectile/` logo ao decidir o
substituto, e as pastas das sequências 575 e 576 foram
reconferidas antes de finalizar, sem colisão com os outros
conversores do lote.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 alvos; 5 é o original), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O placar mostra a distância do alvo em jardas (`D 12057`),
  os tiros restantes e o ângulo atual. **A/Z** ajusta o ângulo
  de 1 em 1 grau e **O/P** de 5 em 5 (1 a 89); **M** (ou fogo)
  dispara. No joystick 1, as direções e o fogo fazem o mesmo.
- O alcance segue a tabela 32.000 × seno(2 × ângulo): 45 graus
  é o tiro mais longo, e ângulos simétricos em torno de 45
  caem no mesmo lugar, um com arco baixo e outro com arco
  alto. A trajetória fica pontilhada na tela, como o plot do
  original.
- Errando, o aviso diz **CURTO** ou **LONGO** e por quantas
  jardas — corrija o ângulo e tente de novo. Acertar vale
  **200 + 50 por tiro restante**; errar por até 3.000 jardas
  vale 10 de consolação.
- **Nível fácil:** 6 tiros por alvo, tolerância de 1.500
  jardas. **Normal:** 5 tiros (o original), tolerância de
  1.000. **Difícil:** 4 tiros, tolerância de 700 e **vento**
  de −2.000 a +2.000 jardas, mostrado no rodapé.
- Gastar os tiros sem acertar custa uma vida (“INIMIGO
  PEGOU!”, como no original). São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.

## Adaptações declaradas

- Grade 20×10 com canhão, alvo T, chão e rastro pontilhado;
  a distância do alvo é mostrada em jardas, como na versão
  VZ200 do artigo, para o ajuste ser jogável no MC-1000.
- Ângulo ajustado por teclas (1 e 5 graus) em vez de digitado;
  tolerância de acerto por nível, vento só no difícil, pontos,
  vidas, cota 3/5 e bônus são acréscimos do padrão da frente.
  Do original vêm o alcance de 32.000 jardas, o alvo entre
  12.000 e 32.000, o aviso curto/longo em jardas, os 5 alvos
  com 5 tiros e o inimigo que pega quem demora.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/plotting-a-projectile.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `plotting-a-projectile.wav` / `plotting-a-projectile.cas` | `plotting-a-projectile-basic.wav` / `plotting-a-projectile-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `plotting-a-projectile-mono.wav` / `plotting-a-projectile-mono.cas` | `plotting-a-projectile-mono-basic.wav` / `plotting-a-projectile-mono-basic.cas` |
| SG6 em blocos | `plotting-a-projectile-sg6.wav` / `plotting-a-projectile-sg6.cas` | `plotting-a-projectile-sg6-basic.wav` / `plotting-a-projectile-sg6-basic.cas` |

Na CG6, céu azul, canhão/projetil amarelos, alvo verde, chão e
avisos vermelhos. Na RG6, tudo preto sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `plotting-a-projectile` | `$309D` |
| `plotting-a-projectile-basic` | `$327B` |
| `plotting-a-projectile-mono` | `$303D` |
| `plotting-a-projectile-mono-basic` | `$321B` |
| `plotting-a-projectile-sg6` | `$3118` |
| `plotting-a-projectile-sg6-basic` | `$32F6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  distância e o vento, calcula o melhor ângulo, ajusta pelas
  teclas/direções, erra curto de propósito, acerta a cota de 5
  alvos pelo teclado, além de pausa, cota 3, acerto e derrota
  pelo joystick 1:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
