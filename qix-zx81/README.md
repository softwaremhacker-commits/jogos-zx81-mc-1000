# Qix — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 40 do conjunto **ZX 81 - MC 1000**.

## Confirmação: Qix no ZX81 (sem troca)

Confirmou-se edição ZX81 de Qix em descrição pública: **Q1K** (DrBeep/zx81coder), descrito pelo autor como "Play QIX in just 1K. The classic arcade game now in 1K on the ZX81" (itch.io, zx81coder.itch.io/160-q1k). Não se conhece edição comercial clássica para o ZX81; o Q1K é a edição ZX81 confirmada. As regras recriadas vêm das descrições públicas do clássico: marcador na borda de um retângulo vazio desenha linhas para fechar e reivindicar território até a meta de 75% da área, fugindo da entidade Qix que vagueia pelo espaço livre e dos Sparx que percorrem a borda. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Objetivo**: feche **75% da área** do retângulo (grade de 30×40 células) para passar de fase. O excedente acima de 75% rende bônus de 100 pontos por ponto percentual.
- **Marcador**: anda pelo território já reivindicado e pela borda. Ao entrar no vazio, começa a desenhar uma linha; ao alcançar território de novo, a área fechada do lado oposto ao Qix vira território (flood-fill a partir do Qix).
- **Desenho lento × rápido**: entrar no vazio **sem fogo** desenha lento (mais devagar, **20 pontos por célula** reivindicada, área amarela na versão colorida); com o **fogo segurado** desenha rápido (**10 pontos por célula**). Se qualquer trecho da linha for lento, a reivindicação inteira conta como lenta.
- **Qix**: a faísca em X ricocheteia pelo espaço livre; se tocar na linha inacabada ou no marcador enquanto desenha, custa uma vida e a linha se apaga.
- **Sparx**: faíscas que correm pela borda externa (1 na fase 1, até 3, cada vez mais rápidas); tocar no marcador fora do desenho custa uma vida.
- **Fusível**: parar no meio do desenho por ~3 segundos acende um fusível que corre pela linha; se alcançar o marcador, custa uma vida.
- **Vidas**: 3, com vida extra a cada 10.000 pontos. No título, **D** escolhe a fase inicial de 1 a 8 (fases mais altas: Qix e Sparx mais rápidos). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **O/P** (ou **5/8**) esquerda/direita, **7/6** cima/baixo, **M**/espaço segurado = desenho rápido. **H** ajuda no título, **D** fase inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Direções movem, fogo segurado = desenho rápido (sem fogo, lento). No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/qix-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental redesenhando só marcador, Qix, Sparx e células alteradas, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `qix-zx81.wav/.cas`, `qix-zx81-basic.wav/.cas` | 15468 / 15221 | $3D6C / $3F4A |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `qix-zx81-mono.wav/.cas`, `qix-zx81-mono-basic.wav/.cas` | 15511 / 15264 | $3D97 / $3F75 |
| Blocos SG6 64×48 ($80=$60) | `qix-zx81-sg6.wav/.cas`, `qix-zx81-sg6-basic.wav/.cas` | 15595 / 15348 | $3DEB / $3FC9 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e cada célula vira um bloco 2×1. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- O campo é uma grade de células (30×40); o marcador anda célula a célula, sem o movimento livre pixel a pixel do arcade. Não cruza a própria linha.
- Um só Qix (sem a divisão em dois nas fases altas) e Sparx restritos à borda externa, sem seguir o contorno do território reivindicado.
- Desenho lento/rápido pelo fogo segurado ou não (o arcade tem dois botões); trecho lento torna a reivindicação inteira lenta.
- Fusível simplificado: acende após ~3 s parado desenhando e corre pela linha em velocidade fixa.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (28 verificações cada, verde): título, ajuda, D girando a fase inicial, início pelo teclado, marcador O/P na borda, desenho lento fechando área e pontuando, desenho rápido com fogo fechando de novo, pausa pelo ENTER, fusível matando quem para desenhando, Qix sobre o marcador encerrando o jogo, recomeço, X e início/mover/desenhar/fechar pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
