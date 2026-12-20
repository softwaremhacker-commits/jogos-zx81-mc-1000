# Astral Convoy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 51 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Hyper Sports → Astral Convoy

O título pedido para esta posição da sequência 51 era **Hyper Sports**, mas não se confirmou edição ZX81 dele em descrições públicas: Hyper Sports (Konami, 1984) consta para arcade, Amstrad CPC, BBC Micro, Commodore 64, MSX, ZX Spectrum e SG-1000, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 51, sem repetir nenhum dos 200 anteriores nem os outros pedidos da sequência 51 — Daley Thompson's Decathlon, Track & Field e Combat School): **Astral Convoy**.

**Astral Convoy** consta como edição ZX81 em descrições públicas: jogo da Vortex Software (1982), de Costa Panayi, para o ZX81 de 16K — a versão atualizada para o ZX Spectrum chamou-se Cosmos. Nas descrições, o comboio fica no setor central de uma área de espaço de 3×3 setores, a tela de visão mostra um setor por vez, e é preciso rolar a mira entre os setores e disparar os lasers para proteger os cargueiros de naves alienígenas, chuvas de asteroides e minas espaciais, decidindo entre ficar perto do comboio ou caçar os inimigos nos setores vizinhos. As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **O comboio**: 4 cargueiros parados no **setor central** (setor 2-2) de uma área de **3×3 setores**; a tela mostra um setor por vez e a mira **rola para o setor vizinho** ao cruzar a borda. O placar mostra o setor atual.
- **Alienígenas**: nascem nas bordas do espaço (os primeiros já na borda do setor central) e avançam rumo ao cargueiro mais próximo. Destruir vale **100 pontos**; se um alcançar um cargueiro, os dois se perdem. Cada onda tem uma cota de alienígenas (8 na primeira, +2 por onda) para resolver.
- **Asteroides e minas**: asteroides cruzam o espaço em linha reta e também destroem cargueiro ao encostar (destruir vale **50**); minas ficam paradas nos setores externos (destruir vale **25**).
- **Ondas**: são **5 ondas**; fechar uma repara 1 cargueiro (até 4) e dá +200. Perder os 4 cargueiros encerra o jogo; vencer as 5 salva o comboio, com bônus de 50 por cargueiro restante. No título, **D** escolhe a dificuldade de 0 a 20, de 5 em 5 (alienígenas mais rápidos e numerosos — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** mira esquerda/direita, **7**/**6** mira cima/baixo, **M** ou espaço dispara os lasers (fogo contínuo). **H** ajuda no título, **D** dificuldade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem a mira, fogo dispara. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/astral-convoy.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — células da mira, dos alienígenas, asteroides e minas —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `astral-convoy.wav/.cas`, `astral-convoy-basic.wav/.cas` | 15076 / 14829 | $3BE4 / $3DC2 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `astral-convoy-mono.wav/.cas`, `astral-convoy-mono-basic.wav/.cas` | 15116 / 14869 | $3C0C / $3DEA |
| Blocos SG6 64×48 ($80=$60) | `astral-convoy-sg6.wav/.cas`, `astral-convoy-sg6-basic.wav/.cas` | 15439 / 15192 | $3D4F / $3F2D |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (comboio no setor central de uma grade 3×3, um setor visível por vez, mira que rola entre setores, lasers contra alienígenas, asteroides e minas); os 4 cargueiros, a cota por onda, as 5 ondas, o reparo entre ondas, a dificuldade de 0 a 20 de 5 em 5 e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (36 verificações cada, verde): título, ajuda, D girando a dificuldade, começo pelo teclado no setor central, mira nas quatro direções, rolagem para o setor vizinho e de volta, borda do mundo bloqueando, alienígena avançando sozinho rumo ao comboio, laser destruindo alienígena, asteroide e mina, pausa pelo ENTER, alienígena destruindo um cargueiro, cota avançando de onda com reparo, vencer as 5 ondas, recomeço, perder o último cargueiro, X e começo/mira nas quatro direções/fogo pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
