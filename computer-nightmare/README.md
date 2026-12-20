# Computer Nightmare — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Olive Tree
and the Fig Tree"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Computer Nightmare**, ideia de **Brendon Kavanagh**;
- type-in para **ZX81** em *Creepy Computer Games* (Usborne,
  **1983**), **p. 3** (sumário e texto da edição conferidos: a
  listagem principal do livro é para o ZX81, com linhas
  marcadas para as outras máquinas; a descrição pública diz,
  em substância, que o jogador dormiu no teclado e o
  computador acordou atirando números e insultos, cabendo
  igualar os números que aparecem na tela — o placar começa
  em 300, sobe ao acertar e desce ao errar, chegar a 500
  vence e cair a zero escraviza o jogador).

O slug `computer-nightmare` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen e a fonte livro + ano + página;
`nightmare-park` é outro jogo). A pasta reservada
`the-olive-tree-and-the-fig-tree/` foi renomeada para
`computer-nightmare/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O **computador acordou** e mostra um **número de 1 a 9** em
destaque, com insultos por faixa de placar. **Digite o número
igual** antes de a janela de tempo fechar.

- O placar começa em **300** (barra na tela). Acertar soma
  **2× o número** — o líquido do original (−10 por rodada e
  +10+2N no acerto); errar ou deixar o tempo esgotar tira
  **10 pontos e uma das 3 vidas**.
- **Cota: 12 ou 20 acertos** (tecla **B** no título), ou
  passar de **500 pontos**, como no original. Cumprir a cota
  dá bônus de 100 pontos por vida restante e 2 por unidade
  de janela restante. Cair a **zero** (ou perder as vidas)
  escraviza: "ESCRAVO DO PC!".
- Janela por número: 100/70/45 quadros conforme o nível
  (fácil / normal / difícil), apertando aos poucos conforme
  os acertos passam. Na **metade da cota** a janela encurta e
  o **número pisca** ("METADE: PISCA"). **A** no título muda
  o nível; **H** mostra a ajuda.
- Os insultos ("MICROS MANDAM!", "HUMANOS BURROS!", "ROBO
  PRESIDENTE!", "COMPUTADOR MANDA", "SOU MELHOR!") são
  vertidos ao pt-BR por faixa de placar e aparecem em metade
  dos números, como no original; abaixo de 60 vem "SEM
  ESPERANCA!" e acima de 440, "URK! SOCORRO!".
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a janela de tempo por nível, a
resposta imediata pela tecla do dígito, a escolha girável
com confirmação (caminho do joystick), as 3 vidas, o piscar
na metade da cota e a cota são acréscimos do molde sobre a
descrição pública (igualar os números que aparecem, placar
de 300 rumo a 500, zero escraviza, insultos por faixa).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** a **tecla do dígito (1–9)** responde na hora;
  **O/P** ou **A/Z** gira a escolha mostrada e **M** confirma.
  A tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** (e cima/baixo, que
  também giram) gira a escolha e o botão de fogo confirma.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/computer-nightmare.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `computer-nightmare.wav` / `computer-nightmare.cas` | `computer-nightmare-basic.wav` / `computer-nightmare-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `computer-nightmare-mono.wav` / `computer-nightmare-mono.cas` | `computer-nightmare-mono-basic.wav` / `computer-nightmare-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `computer-nightmare-sg6.wav` / `computer-nightmare-sg6.cas` | `computer-nightmare-sg6-basic.wav` / `computer-nightmare-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `computer-nightmare` (CG6 gaming) | `$29D6` |
| `computer-nightmare-basic` (CG6 BASIC) | `$2BB4` |
| `computer-nightmare-mono` (RG6 gaming) | `$29F6` |
| `computer-nightmare-mono-basic` (RG6 BASIC) | `$2BD4` |
| `computer-nightmare-sg6` (SG6 gaming) | `$2AE0` |
| `computer-nightmare-sg6-basic` (SG6 BASIC) | `$2CBE` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (12 e 20), H ajuda, Q
inerte no teclado, girar a escolha com O/P e A/Z, confirmar
acerto com M, alvo válido marcado na grade, janela por nível,
piloto automático digitando o número certo até cumprir a
cota, metade da cota, cena do número surgindo, bônus, digitar
número errado de propósito até perder as vidas no difícil,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/computer-nightmare.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
