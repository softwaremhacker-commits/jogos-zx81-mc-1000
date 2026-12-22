# Alien Zapper — TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 554 da frente ZX 81 - MC 1000. Última base de
defesa da Terra: a mira de radar varre a base e você
atira quando ela passa sob o alienígena. Acerto no
centro destrói; nos tanques laterais, ele encolhe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Silvertonmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in TS1000 confirmado ainda não convertido:

- **Alien Zapper**, Programa 3 do livro *Munchers: The
  Ultimate Timex/Sinclair Games Book*, de **Yin Chiu e
  Henry Mullish**, McGraw-Hill, 1984, Parte I (jogos
  para o Timex/Sinclair 1000), capítulo 3, pp. 25–29;
- o corpo do livro foi conferido: você é a última base
  de defesa da Terra, os alienígenas atacam em quatro
  níveis da atmosfera, são 15 tiros e a energia aparece
  em 15 bloquinhos, acerto direto no centro destrói o
  alienígena, acertar os tanques laterais faz ele
  ejetá-los e encolher, e os pontos são 1000, 500, 250
  e 100 do nível mais alto ao mais baixo, com o placar
  no rodapé — não é Spectrum nem ZX80.

Anti-duplicado: slug `alien-zapper`, título, variantes
com e sem hífen (`alienzapper`) e fonte+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 554 (Scottsmillsmen, Sublimitymen e
Staytonmen Apprentice Rat) — livres. A pasta reservada
`cogitado-silvertonmen-apprentice-rat/` foi renomeada
para `alien-zapper/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade da varredura da mira
  e o tempo antes de o alienígena fugir: 20, 15 ou 10
  segundos), **B** alterna a cota (2 ou 3 ondas
  vencidas), **H** abre a ajuda com um exemplo, e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada onda tem **15 tiros de energia**, mostrados em
  bloquinhos. Um alienígena aparece num dos **4
  níveis** (vale 1000 no mais alto, 500, 250 e 100 no
  mais baixo) e a **mira varre a base sozinha**, de um
  lado ao outro. Aperte **M** (ou o fogo do joystick 1)
  quando a mira estiver sob o **centro** dele: acerto
  direto destrói e vale os pontos do nível. Se o tiro
  pegar nos **tanques laterais**, eles são ejetados e
  o alienígena encolhe (uma vez); errar gasta o tiro.
  Se demorar demais, o alienígena foge e gasta 1 de
  energia. Destruir **10** vence a onda na hora; se a
  energia acabar com pelo menos **6** destruídos, a
  onda também é vencida; senão, custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, ondas vencidas/cota e vidas;
  a linha de informação mostra onda, tiro e tempo
  antes da fuga.

## Adaptações declaradas

- No original, o tiro é qualquer tecla quando o ponto
  do radar passa sob o alienígena, e a partida acaba
  quando os 15 tiros acabam. Aqui a mira varre a base
  e o tiro é **M** ou fogo, a partida vira ondas de 15
  tiros (vencidas com 10 destruídos, ou 6 ao fim da
  energia), e o alienígena que demora foge gastando 1
  de energia, para a onda não travar.
- Níveis, cota 2/3, vidas, bônus de onda e de cota são
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm os 4 níveis, os 15 tiros com
  energia em blocos, o acerto no centro que destrói, o
  tanque atingido que encolhe o alienígena e os pontos
  1000/500/250/100.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/alien-zapper.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alien-zapper.wav` / `alien-zapper.cas` | `alien-zapper-basic.wav` / `alien-zapper-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alien-zapper-mono.wav` / `alien-zapper-mono.cas` | `alien-zapper-mono-basic.wav` / `alien-zapper-mono-basic.cas` |
| SG6 em blocos | `alien-zapper-sg6.wav` / `alien-zapper-sg6.cas` | `alien-zapper-sg6-basic.wav` / `alien-zapper-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só alienígena, mira, energia e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `alien-zapper` | `$3026` |
| `alien-zapper-basic` | `$3204` |
| `alien-zapper-mono` | `$3049` |
| `alien-zapper-mono-basic` | `$3227` |
| `alien-zapper-sg6` | `$31B3` |
| `alien-zapper-sg6-basic` | `$3391` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere o
  nível, o centro, os pontos e a energia de cada
  alienígena, joga pelo teclado atirando quando a mira
  passa sob o centro até cumprir a cota de 2 ondas
  (com vida extra na metade), testa pausa/R/T, cota 3,
  Q inerte e a mira varrendo sozinha, e pelo joystick 1
  destrói um alienígena e depois erra de propósito até
  perder as vidas:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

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
- Pasta completa com 40 itens.
