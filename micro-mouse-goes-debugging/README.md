# Micro Mouse Goes De-bugging — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 48 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Spy Hunter → Micro Mouse Goes De-bugging

O título pedido para esta posição da sequência 48 era **Spy Hunter**, mas não se confirmou edição ZX81 dele em descrições públicas: Spy Hunter (Bally Midway, 1983) consta para arcade, ZX Spectrum 48K (U.S. Gold, 1985), Commodore 64, Amstrad CPC, Atari 2600/8-bit, BBC Micro, Apple II, ColecoVision, IBM PC e NES, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 48, sem repetir nenhum dos 188 anteriores nem os outros pedidos da sequência 48 — Zaxxon, Congo Bongo e Tapper): **Micro Mouse Goes De-bugging**.

**Micro Mouse Goes De-bugging** consta como edição ZX81 16K em descrições públicas (MC Lothlorien; resenha na *Sinclair User* de novembro de 1984, na seção de software do ZX81, 16K): o rato é um morador em miniatura das entranhas do computador; as linhas de um programa BASIC estão sob ataque dos bugs e algumas letras faltam, piscando na tela; é preciso ir a um dos quatro depósitos nos cantos da tela, coletar as letras e repô-las no programa; os bugs, entretanto, carregam mais letras e perseguem o rato, cuja única defesa é uma lata de *data-kill*; se o programa ficar corrompido o bastante, o sistema cai (*crash*). As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **O programa**: cinco linhas de BASIC ocupam a tela. As letras que faltam **piscam** (vermelhas na versão colorida) e o painel mostra quantas faltam.
- **Reparo**: passe por um dos **quatro depósitos nos cantos** para pegar uma letra (uma de cada vez) e leve-a até uma falha para repô-la: 50 pontos por reparo, 5 por letra coletada.
- **Bugs**: perseguem o rato e, de tempos em tempos, **roubam uma letra** da linha onde estão, abrindo uma nova falha. Encostar num bug custa uma vida (3 vidas); a letra que você carregava se perde.
- **Spray**: o fogo usa a lata de *data-kill* — elimina o bug mais próximo (até 3 casas) por 100 pontos. São **5 cargas por nível**; o bug eliminado volta depois de um tempo pela borda.
- **Crash**: se as falhas chegarem a **18**, o programa está corrompido demais e o sistema cai — fim de jogo. Perder as 3 vidas também encerra.
- **Níveis**: reparar todas as falhas salva o nível (bônus de 250) e o próximo começa com mais falhas e mais bugs, mais rápidos. Salvar os **5 níveis** vence, com bônus pelas vidas restantes. No título, **D** escolhe a dificuldade de 0 a 20, de 5 em 5 (mais bugs, mais rápidos e roubando com mais frequência — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** esquerda/direita, **7**/**6** cima/baixo, **M** ou espaço usa o spray. **H** ajuda no título, **D** dificuldade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem o rato, fogo usa o spray. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/micro-mouse-goes-debugging.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — células do rato, dos bugs e das falhas piscando —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `micro-mouse-goes-debugging.wav/.cas`, `micro-mouse-goes-debugging-basic.wav/.cas` | 13049 / 12802 | $33F9 / $35D7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `micro-mouse-goes-debugging-mono.wav/.cas`, `micro-mouse-goes-debugging-mono-basic.wav/.cas` | 13079 / 12832 | $3417 / $35F5 |
| Blocos SG6 64×48 ($80=$60) | `micro-mouse-goes-debugging-sg6.wav/.cas`, `micro-mouse-goes-debugging-sg6-basic.wav/.cas` | 13382 / 13135 | $3546 / $3724 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (rato dentro do computador, linhas de BASIC com letras faltando piscando, quatro depósitos nos cantos para coletar as letras e repô-las, bugs roubando mais letras e perseguindo o rato, lata de *data-kill* como defesa e crash se o programa ficar corrompido demais); o número de linhas e de falhas por nível, o limite de 18 falhas para o crash, 3 vidas, 5 cargas de spray por nível, o alcance do spray, a velocidade e a perseguição dos bugs, os 5 níveis, a dificuldade de 0 a 20 de 5 em 5 e a pontuação são desta conversão, declarados como adaptação. As linhas de BASIC exibidas são inventadas para esta conversão.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (34 verificações cada, verde): título, ajuda, D girando a dificuldade, começo pelo teclado no nível 1 com falhas e spray, andar nas quatro direções, depósito do canto entregando a letra, reparo levando a letra à falha, spray eliminando o bug próximo e gastando carga, bug roubando letra do programa, pausa pelo ENTER, contato com bug tirando uma vida, reparar tudo avançando de nível, salvar os 5 níveis vencendo, recomeço, crash por corrupção, X e começo/andar nas quatro direções/spray pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
