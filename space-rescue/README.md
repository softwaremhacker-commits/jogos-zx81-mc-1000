# Space Rescue — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 69 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **The Elder Scrolls V: Skyrim**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Skyrim é o RPG da Bethesda (2011, Windows, PlayStation 3, Xbox 360 e sucessores), sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido: **Space Rescue** (Macronics, ZX81, 1981, na fita *Space Invaders / Space Rescue*; ficha no Centre for Computing History: "descer à superfície de um planeta para pegar as pessoas isoladas e voltar à estação espacial"). Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Você pilota a nave de resgate que parte da **estação** no topo da tela. A **gravidade** puxa a nave para baixo o tempo todo; os propulsores empurram para cima, esquerda e direita, e o freio retro amortece a velocidade — tudo consumindo **combustível**.
- **Desça e pouse suave na plataforma** vermelha onde espera o astronauta: pouso duro, ou tocar o solo fora da plataforma, destrói a nave. Pousando, o astronauta embarca (**+100**) e a nave reabastece.
- **Decole e volte à estação**: atracar no centro dela entrega o astronauta (**+200** mais bônus pelo combustível restante) e uma nova plataforma aparece em outro lugar.
- **Asteroides** cruzam a tela em faixas — tocar um destrói a nave. São **3 vidas**; **6 resgates** completam o nível e os asteroides ficam mais rápidos.
- No título, **A** gira o nível de dificuldade (1–3: asteroides mais rápidos e menos combustível) e **H** abre a ajuda. **T** volta ao título durante o jogo.
- Adaptações declaradas: a descrição pública fixa o núcleo (descer, pegar as pessoas isoladas, voltar à estação); física com gravidade/propulsores/freio, plataforma de pouso, asteroides, combustível, vidas, placar, níveis e controles são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K** propulsor para cima (também decola pousado), **S** acelera a descida, **A/O** esquerda, **L/P** direita, **M** freio retro.
- **Joystick 1**: comece com o **fogo**; direções pilotam (baixo acelera a descida) e o **fogo** é o freio retro. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/space-rescue.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — só nave, asteroides e HUD são redesenhados —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `space-rescue.wav/.cas`, `space-rescue-basic.wav/.cas` | 10136 / 9889 | $2898 / $2A76 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `space-rescue-mono.wav/.cas`, `space-rescue-mono-basic.wav/.cas` | 10180 / 9933 | $28C4 / $2AA2 |
| Blocos SG6 64×48 ($80=$60) | `space-rescue-sg6.wav/.cas`, `space-rescue-sg6-basic.wav/.cas` | 10035 / 9788 | $2833 / $2A11 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e mensagens vão em letras de bloco. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (23 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, nível A girando 1–2–3–1, ajuda, começo pelo teclado, as quatro direções e o consumo de combustível, e um **piloto automático em malha fechada** (lê posição/velocidade e aperta as teclas, sem pokes) que pousa na plataforma, embarca o astronauta e atraca na estação completando resgates de verdade, pelo teclado e pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
