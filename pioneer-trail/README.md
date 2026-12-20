# Pioneer Trail — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 46 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Atic Atac → Pioneer Trail

O título pedido para esta posição da sequência 46 era **Atic Atac**, mas não se confirmou edição ZX81 dele em descrições públicas: Atic Atac (Ultimate Play The Game, 1983) consta para ZX Spectrum 48K e BBC Micro, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra a lista do repositório do conjunto, sem repetir nenhum dos 180 anteriores nem os outros da sequência 46 — Chuckie Egg, Lunar Jetman e Bruce Lee): **Pioneer Trail**.

**Pioneer Trail** consta como edição ZX81 16K em descrições públicas da época (Quicksilva): com a família numa carroça coberta puxada por dois cavalos velhos e apenas 700 dólares para suprimentos, atravessar 2000 milhas até o Oregon em 40 semanas; decidir quanto comprar de bois, comida, balas, roupas e suprimentos; testar os rifles atirando em insetos antes de partir; a cada etapa escolher parar no forte, caçar ou seguir viagem, e quanta comida comer (ração de 1 a 10); enfrentar viajantes, índios, mau tempo, doenças, ferimentos e trocas; 21 níveis de habilidade (0 a 20). As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Loja inicial**: com **700 dólares** e os dois cavalos velhos, compre **bois** (D40 cada), **comida** (D10 por 50), **balas** (D10 por 50), **roupas** (D10) e **peças** (D10). Sem comida não se parte; sem bois a viagem é lenta demais para as 40 semanas.
- **Treino**: antes de partir, acerte **3 insetos** com a mira para testar os rifles — cada acerto melhora o rendimento da caça depois. Se o tempo acabar, parte-se mesmo assim.
- **Viagem**: semana a semana a carroça avança conforme bois, cavalos e saúde. Ao fim de cada semana escolha **seguir viagem**, **caçar** (búfalo vira comida, gasta balas), regular a **ração de 1 a 10** (ração maior consome mais comida e recupera a saúde; fome derruba a saúde) ou **parar no forte** quando um estiver perto (a cada 500 milhas) para comprar mais.
- **Eventos**: doença (roupas protegem), tempestade, índios (balas espantam; sem balas, levam comida), quebra (peças consertam), rio cheio, troca com viajante e morte de animal.
- **Fim**: chegar às **2000 milhas** vence, com bônus por dinheiro, comida, saúde, semanas restantes e nível. Saúde a zero, ficar sem animais ou a **semana 40** (inverno) encerra a viagem. No título, **D** escolhe o nível de habilidade de 0 a 20, de 5 em 5 (eventos mais frequentes e duros). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **7**/**6** sobe/desce nos menus, **5** vende ou diminui, **8** compra ou aumenta; **M** ou espaço confirma, parte e atira; direções movem a mira no treino e na caça. **H** ajuda no título, **D** nível, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções navegam nos menus e movem a mira, fogo confirma, parte e atira. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/pioneer-trail.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental apagando só as posições antigas das entidades, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `pioneer-trail.wav/.cas`, `pioneer-trail-basic.wav/.cas` | 15006 / 14759 | $3B9E / $3D7C |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `pioneer-trail-mono.wav/.cas`, `pioneer-trail-mono-basic.wav/.cas` | 15088 / 14841 | $3BF0 / $3DCE |
| Blocos SG6 64×48 ($80=$60) | `pioneer-trail-sg6.wav/.cas`, `pioneer-trail-sg6-basic.wav/.cas` | 15435 / 15188 | $3D4B / $3F29 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (700 dólares, dois cavalos velhos, 2000 milhas em 40 semanas, compras de bois/comida/balas/roupas/suprimentos, treino nos insetos, escolhas de forte/caça/seguir, ração de 1 a 10, eventos de viajantes/índios/tempo/doença e níveis 0 a 20); os preços, quantidades por compra, velocidade por boi, consumo por ração, efeitos numéricos dos eventos, o búfalo da caça, fortes a cada 500 milhas, o nível de 5 em 5 e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (43 verificações cada, verde): título, ajuda, D girando o nível, início pelo teclado na loja com 700, compras de bois/comida/balas/roupas/peças e venda, partida para o treino, três insetos acertados, semana de viagem avançando milhas e consumindo comida, ração subindo e descendo, caça ao búfalo virando comida e gastando bala, forte abrindo a loja e comprando comida, pausa pelo ENTER, vitória nas 2000 milhas, recomeço, treino sem acertos partindo mesmo assim, inverno na semana 40, X e início/compra/partida/mira/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
