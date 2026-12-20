# Panic HR — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 65 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Pokémon Red**, mas as descrições públicas
**não confirmam edição ZX81**: Pokémon Red é de 1996 (Game Boy,
Game Freak/Nintendo). O substituto é **Panic HR** (Toddy Software,
ZX81 16K, 2010), confirmado no catálogo Sinclair Library como
título ZX81 de 16K e ainda não convertido neste conjunto. As regras
seguem as descrições públicas do gênero Panic/Space Panic
(plataformas, escadas, cavar buracos, prender e derrubar monstros,
oxigênio limitado), em recriação original, sem ROM, código ou arte
copiados.

## O jogo

Cinco pisos ligados por escadas, com **3 monstros** perseguindo
você. **Fogo cava um buraco** no piso onde você está (o piso de
baixo não se cava); atraia um monstro para cair nele e aperte fogo
de novo para **fechar o buraco e derrubá-lo**. Monstro forte
(marcado com 2 ou 3 riscos) só morre caindo esse número de andares
de uma vez: alinhe buracos na vertical. Se ele escapar do buraco,
fica mais forte. O **oxigênio** diminui com o tempo.

- Monstro morto: **100 × força**; limpar a tela: **+500**.
- Toque de monstro ou oxigênio zerado custa **1 vida** (3 vidas).
- Limpe **3 telas** para vencer; nas telas seguintes os monstros
  começam mais fortes.
- Nível 1–3 (tecla `A` no título): monstros mais rápidos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `K`/`S` sobe e
  desce as escadas, `A`/`L` esquerda e direita, `M` cava/fecha
  buraco.
- Fogo do **joystick 1** começa pelo joystick: direções movem
  (baixo é a linha do `Q`), fogo cava/fecha buraco.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `panic-hr`, `panic-hr-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `panic-hr-mono`, `panic-hr-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `panic-hr-sg6`, `panic-hr-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
células do jogador e dos monstros são redesenhadas), sem soma de
comparações booleanas. `./build.sh` recompila os seis builds e
confere `BSS < $4000` em todos (última conferência: `$2C6D`,
`$2E4B`, `$2C94`, `$2E72`, `$2BA7`, `$2D85`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, andar para a direita, voltar à escada, subir,
cavar buraco pelo fogo, fechar o buraco, descer, oxigênio
diminuindo, monstro alcançando e tirando vida, 3 mortes encerrando
o jogo e volta ao título; depois início pelo fogo do joystick e o
mesmo roteiro de direções (inclusive `Q` = baixo) e fogo no
joystick. Resultado: **26/26 verificações nas três versões**
(CG6, RG6 e SG6), com previews de título e de jogo gerados do
próprio teste e conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
