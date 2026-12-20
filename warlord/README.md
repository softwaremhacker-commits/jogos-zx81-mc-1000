# Warlord — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 70 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Sekiro: Shadows Die Twice**, mas as
descrições públicas **não confirmam edição ZX81**: Sekiro é um
jogo de 2019 (PlayStation 4, Xbox One e PC no lançamento). O
substituto temático é **Warlord**, da MC Lothlorien (1982),
confirmado para o ZX81 e ainda não convertido neste conjunto:
no Japão de 1201, início do período Kamakura, o jogador
governa uma aldeia costeira sustentada por trabalho escravo e
saques de guerra, decidindo a cada ano treinar tropas,
contratar samurais e mercenários, construir navios mercantes,
ajustar os camponeses nos campos, importar e exportar comida
para alimentar o povo e encher o tesouro, atacar piratas ou
invadir os vizinhos. Senhores rivais podem desafiar — pagar
tributo evita a luta — e os próprios samurais podem se voltar
contra um líder fraco. O jogo termina ao subjugar os rivais,
após 30 anos de reinado ou com a morte do senhor; há três
níveis de dificuldade e a versão ZX81 não mostra mapa nem
animações. Recriação original a partir dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Você começa em 1201 com 200 habitantes, 600 de comida, 200 de
ouro (menos nos níveis altos), 50 tropas, 2 samurais, 1 navio
e 40% dos camponeses nos campos. A cada ano, escolha ações no
menu e encerre o ano:

- **Treinar tropas** (2 de ouro e 1 de comida por soldado),
  **contratar samurai** (30 de ouro; cada um vale 10 de força)
  e **construir navio** (80 de ouro; comércio e importação
  mais barata).
- **Mais/menos camponeses**: a fração nos campos (20–80%)
  decide a colheita; menos campo, mais imposto de comércio.
- **Importar/exportar comida** em lotes de 20.
- **Atacar piratas**: saque de ouro e comida se a sua força
  (tropas + 10 por samurai) vencer; derrota custa tropas e
  moral.
- **Invadir vizinho**: vencer subjuga um dos **4 senhores
  rivais** (cada um mais forte que o anterior) e traz saque.
- **Encerrar o ano**: colheita conforme o tempo, consumo do
  povo e das tropas (fome derruba população e moral),
  impostos, gastos com samurais/navios/tropas e eventos —
  saque pirata, tempestade, samurais exigindo ouro — e, em
  alguns anos, o **desafio de um senhor rival**: lutar ou
  pagar tributo.

Vence quem subjugar os 4 rivais ou sobreviver aos **30 anos**
(até 1230). Moral zerada ou povo dizimado é a morte do senhor.
Nível 1–3 (tecla `A` no título) aperta o ouro inicial e a
força dos inimigos. O passo (1, 5 ou 10) multiplica treino,
contratações, navios, campos e comércio.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `K`/`S` sobe e
  desce o cursor do menu, `A`/`L` ajusta o passo, `M` executa
  a ação e confirma relatos e desafios.
- Fogo do **joystick 1** começa pelo joystick: cima/baixo move
  o cursor (baixo é a linha do `Q`), esquerda/direita ajusta o
  passo e o fogo executa/confirma.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `warlord`, `warlord-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `warlord-mono`, `warlord-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `warlord-sg6`, `warlord-sg6-basic` | SG6 64×48, porta `$80=$60` |

Na versão SG6 a tela inteira é de blocos (o pino A/S é global na
porta `$80`, sem misturar texto com blocos): placar, painel e
mensagens vão em letras de bloco e o menu mostra 5 itens por
vez, com rolagem. O EMU1000 não renderiza SG6; use essa versão
no MAME4droid ou em hardware real.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e
rebobine a fita no Gerenciador de Arquivos → Cassette, digite
`TLOAD` e aperte Play no Controle da Fita. Na alternativa BASIC,
monte o WAV `-basic`, digite `LOAD`, aperte Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila as três versões (z88dk `+mc1000`, modo de
jogo com IRQ própria e matriz de teclado lida direto pelo
AY-3-8910) e confere o limite de 16 KB: BSS abaixo de `$4000`
nos seis builds.

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico
(módulos Python `z80` e `pillow`), com o mesmo roteiro nas três
versões e sem pokes: título, ajuda, início por teclado e por
joystick, cursor e passo nos dois controles (inclusive com o
`Q` = baixo do joystick 1), campos, treino, samurai, piratas,
invasão, importar/exportar, um reinado inteiro até a vitória
(com desafio rival), a derrota por fome e moral zerada e os
previews. O teste não prova a carga da fita nem o ritmo/cores
exatos no MAME4droid.
