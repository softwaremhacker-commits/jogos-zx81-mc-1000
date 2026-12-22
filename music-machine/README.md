# Music Machine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 321 da frente ZX 81 - MC 1000. Toque o órgão grave
de seis teclas no ritmo: as notas caem nas colunas e é
preciso tocar a tecla certa, no tom certo, quando a nota
cruza a zona.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Travellers and
the Bear”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Music Machine**, de **Jason Fitchew**, type-in **ZX81**;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **32**;
- o corpo da edição confere a mecânica: o programa usa os
  comandos FAST e SLOW do ZX81 para gerar uma escala musical
  grave pelo alto-falante da TV; a escala fica nas teclas
  **1 a 6**, em tom de órgão de cripta à meia-noite, e a
  revista sugere sintonizar um pouco fora da estação para o
  zumbido de fundo e subir o volume.

Anti-duplicado: slug `music-machine`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Music (?) de
Tim Hartnell, já convertido, é outro programa). Candidato
descartado na mesma edição: City Bomber, que no corpo da
revista é para o Spectrum. A pasta reservada
`cogitado-travellers-bear/` foi renomeada para
`music-machine/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 músicas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a tecla do órgão (1 a 6), **A** põe o tom
  **agudo**, **Z** volta ao tom **grave** e **M** (ou fogo)
  toca a tecla. No joystick 1, esquerda/direita escolhem a
  tecla, cima/baixo trocam o tom e o fogo toca. **Q** é
  inerte no teclado, pois é o “baixo” do joystick 1.
- As notas da música caem, uma de cada vez, numa das seis
  colunas. Toque quando a nota estiver na **zona** (fileiras
  6 a 8, junto às teclas): acerto vale **10**, e no centro
  da zona vale **+5**. Nota **vermelha** é grave e pede tom
  grave; nota **verde** é aguda e pede tom agudo.
- Tocar fora da zona, na tecla errada ou no tom errado, ou
  deixar a nota passar, é **erro**. Passar do limite de erros
  da música custa uma vida e vem a música seguinte.
- **Nível (A):** fácil 10 notas por música, até 5 erros e
  queda lenta; normal 12 notas, 4 erros; difícil 14 notas,
  3 erros e queda rápida. Notas agudas aparecem a cada
  5/4/3 notas conforme o nível. Fechar a música vale
  **100 + 10 por erro** abaixo do limite.
- **Cota:** 3 músicas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, músicas/cota e vidas; as linhas
  de informação mostram tecla e tom e notas restantes/erros.

## Adaptações declaradas

- O utilitário musical do original virou jogo de ritmo, com
  três melodias próprias, notas caindo nas seis colunas,
  zona de toque, tom grave/agudo, erros, pontos, vidas,
  níveis e cota — acréscimos do padrão da frente para
  partida solo curta. Do original vêm o órgão de seis teclas
  graves (1 a 6) e o clima de cripta; o zumbido FAST/SLOW
  virou tom do AY-3-8910, um período grave por tecla e a
  metade no tom agudo.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/music-machine.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `music-machine.wav` / `music-machine.cas` | `music-machine-basic.wav` / `music-machine-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `music-machine-mono.wav` / `music-machine-mono.cas` | `music-machine-mono-basic.wav` / `music-machine-mono-basic.cas` |
| SG6 em blocos | `music-machine-sg6.wav` / `music-machine-sg6.cas` | `music-machine-sg6-basic.wav` / `music-machine-sg6-basic.cas` |

Na CG6, fundo azul, guias das colunas e nota aguda verdes,
tecla escolhida e textos amarelos, nota grave vermelha. Na
RG6, desenhos pretos sobre fundo branco (nota grave em cruz
e aguda em barra se distinguem pela forma). Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `music-machine` | `$3074` |
| `music-machine-basic` | `$3252` |
| `music-machine-mono` | `$3058` |
| `music-machine-mono-basic` | `$3236` |
| `music-machine-sg6` | `$3079` |
| `music-machine-sg6-basic` | `$3257` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tecla, nota e tom, move a tecla, ajusta o tom e toca na
  zona — fecha a cota de 3 músicas pelo teclado e uma música
  pelo joystick 1, além de nota errada, tom agudo/grave, Q
  inerte, pausa, cota 5, difícil e derrota por erros demais:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
