# Pharaoh's Tomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 34 do conjunto **ZX 81 - MC 1000**.

## Edição ZX81 confirmada

*Pharaoh's Tomb* (Phipps Associates, 1982, Mike Farley) teve edição **ZX81 16K** confirmada em descrições públicas: aventura de texto sem gráficos, com mais de 60 locais e mais de 20 objetos, lançada na mesma fita de *Greedy Gulch* e *Magic Mountain* (a versão ZX Spectrum 48K, com gráficos, veio depois, em 1983). Regras confirmadas: começar no oásis no deserto, empurrar a pedra para abrir a tumba, recolher os tesouros de ouro e depositá-los no oásis por pontos; a sala de fogo logo na entrada queima os fósforos, e carregar gelo junto faz o gelo derreter e salvar os fósforos; o manto mágico deixa invisível para passar a porta guardada (quem é visto é morto); anel mágico; depósito com velas, chave mestra e escada; vela acesa com fósforo; sala dos guardas com alavanca e corrente; ventilador e túnel ventoso; câmara mortuária. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som do original foi copiado — implementação original a partir dessas descrições.

## Como jogar

Mapa único (16×11): oásis a oeste, tumba a leste. Você começa no oásis, com fósforos ao lado e gelo ao norte.

- Recolha os **8 objetos** (5 pontos cada, na primeira vez): fósforos, gelo, manto mágico, anel mágico, vela, chave mestra, escada e ventilador. A vela acende sozinha ao juntar vela + fósforos.
- **Empurre a pedra** da entrada (**M**/fogo ao lado dela) para abrir a tumba. Na **sala de fogo**, fósforos sem gelo queimam (surgem fósforos novos no oásis); com gelo, o gelo derrete e os fósforos se salvam (surge gelo novo ao norte).
- A **porta guardada** só passa invisível, com o manto; sem ele, o guarda fere −25. A **alavanca** da sala dos guardas abre a passagem secreta.
- O **poço** exige a escada (o ventilador fica lá embaixo); o **túnel ventoso** exige o ventilador (sem ele, −10). A **câmara mortuária** exige chave mestra, vela acesa e anel mágico (contra a maldição).
- Carregue no máximo **2 dos 6 tesouros** por viagem e deposite-os no **oásis** (20 pontos cada). Os 6 depositados vencem (+40; total **200**). Vida inicial 100; sem vida, a expedição acaba.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). Mover: **O** esquerda, **P** direita, **I** norte, **Q** sul (ou **5/8/7/6**). **M**/espaço empurra a pedra. **H** ajuda no título, **ENTER** pausa, **T** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Direções movem; fogo empurra a pedra. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/pharaohs-tomb.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `pharaohs-tomb.wav/.cas`, `pharaohs-tomb-basic.wav/.cas` | 11669 / 11422 | $2E95 / $3073 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `pharaohs-tomb-mono.wav/.cas`, `pharaohs-tomb-mono-basic.wav/.cas` | 11757 / 11510 | $2EED / $30CB |
| Blocos SG6 64×48 ($80=$60) | `pharaohs-tomb-sg6.wav/.cas`, `pharaohs-tomb-sg6-basic.wav/.cas` | 12290 / 12043 | $3102 / $32E0 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e o mapa é grosseiro (uma casa = 4×3 elementos). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A aventura de texto vira **aventura gráfica de exploração** em mapa único: sem parser verbo+substantivo, sem descrições de locais, sem salvar partida. Objetos são recolhidos ao entrar na casa; acender a vela, derreter o gelo e abrir portas com o objeto certo acontecem automaticamente.
- O mapa é um desenho próprio e compacto que reúne oásis, pedra, sala de fogo, depósito, porta guardada, sala dos guardas, passagem secreta, poço, túnel ventoso e câmara mortuária; não reproduz os mais de 60 locais originais um a um (labirinto, sala de música, corredor da morte etc. ficam de fora).
- Para não travar a partida como no original, fósforos queimados e gelo derretido reaparecem no oásis/norte, sem pontuar de novo; a vela acesa não apaga ao cruzar a sala de fogo na volta. O limite de 2 tesouros por viagem, a maldição do anel, os danos (guarda −25, vento −10) e a pontuação (8 objetos × 5 + 6 tesouros × 20 + vitória 40 = 200) são a simplificação adotada; o placar original chegava a 1.520 na versão Spectrum.
- Som apenas efeitos curtos pelo AY-3-8910.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (48 verificações cada, verde): título, ajuda, início pelo teclado no oásis, fósforos, pedra bloqueando e empurrada com M, sala de fogo queimando os fósforos sem gelo, fósforos novos, gelo derretendo e salvando os fósforos, porta trancada/túnel ventoso/poço bloqueados sem chave/ventilador/escada, guarda ferindo sem manto, manto/anel/vela acesa/escada, passagem invisível, tesouro, alavanca e passagem secreta, limite de 2 tesouros, depósito no oásis andando, poço com escada até o ventilador, túnel com ventilador, chave mestra, escuro e maldição na câmara mortuária, tesouros dela, últimos tesouros e vitória com 200, morte pelo guarda, pausa, abandono e início/movimento/empurrar a pedra pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
