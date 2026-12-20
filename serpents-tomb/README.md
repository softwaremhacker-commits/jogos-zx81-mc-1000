# Serpent's Tomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 64 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Tomb Raider**, mas as descrições públicas
**não confirmam edição ZX81**: Tomb Raider é de 1996
(Saturn/PlayStation). O substituto é **Serpent's Tomb**
(Vortex Software, ZX81 16K, 1983), confirmado em descrições
públicas (lista de jogos ZX81 da Vortex Software e catálogo
Sinclair Library, como título ZX81 de 16K) e ainda não convertido
neste conjunto. As descrições públicas das regras do original são
escassas, por isso as regras abaixo são uma recriação original de
exploração de tumba, sem ROM, código ou arte copiados.

## O jogo

Labirinto da tumba visto de cima: recolha os **5 ouros** de cada
tumba, evite as **3 serpentes** guardiãs que perseguem o
explorador e saia pela porta, que só abre com todo o ouro.
Complete **3 tumbas** para conquistar o tesouro.

- Ouro: **+100**; sair da tumba: **+500**.
- Toque de serpente custa **1 vida** (3 vidas); o explorador
  volta à entrada com breve invulnerabilidade.
- **Fogo = clarão da tocha**: atordoa todas as serpentes por
  alguns segundos; **3 cargas** por tumba.
- Nível 1–3 (tecla `A` no título): serpentes mais rápidas.
- Cada tumba muda a posição dos ouros.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `K`/`S` sobe e
  desce, `A`/`L` esquerda e direita, `M` clarão da tocha.
- Fogo do **joystick 1** começa pelo joystick: direções movem
  (baixo é a linha do `Q`), fogo é o clarão.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `serpents-tomb`, `serpents-tomb-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `serpents-tomb-mono`, `serpents-tomb-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `serpents-tomb-sg6`, `serpents-tomb-sg6-basic` | SG6 64×48, porta `$80=$60` |

Na versão SG6 a tela inteira é de blocos (o pino A/S é global na
porta `$80`, sem misturar texto com blocos): placar, painel e
mensagens são desenhados em letras de bloco. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio do
smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a máquina
vazia até o prompt do BASIC, monte e rebobine a fita (Gerenciador de
Arquivos → Cassette), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa: monte o WAV `-basic`, digite `LOAD`,
aperte Play e depois `RUN` (rebobine antes de tentar de novo).

## Técnica

z88dk `+mc1000`, modo de jogo (gaming), IRQ própria de tick, matriz
de teclado lida direto pelo AY-3-8910 com o registrador de direção
(reg 7) reescrito a cada varredura, desenho incremental (só as
células do explorador e das serpentes são redesenhadas), sem soma
de comparações booleanas. `./build.sh` recompila os seis builds e
confere `BSS < $4000` em todos (última conferência: `$28DB`,
`$2AB9`, `$28FE`, `$2ADC`, `$2819`, `$29F7`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, andar para a direita recolhendo ouro (+100),
voltar à esquerda, subir e descer no labirinto, clarão da tocha
pelo fogo, serpente alcançando e tirando vida, 3 mortes encerrando
o jogo e volta ao título; depois início pelo fogo do joystick e o
mesmo roteiro de direções (inclusive `Q` = baixo) e fogo no
joystick. Resultado: **24/24 verificações nas três versões**
(CG6, RG6 e SG6), com previews de título e de jogo gerados do
próprio teste e conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
