# Danger in the Flower Bed — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Two
Frogs"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —,
por isso ele foi substituído, conforme a regra da frente,
por um type-in ZX81 confirmado ainda não convertido.

- **Danger in the Flower Bed**, de **David Miller**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **setembro de 1985** (página não localizada no texto
  digitalizado; o corpo da edição foi conferido: a descrição
  diz que foi escrito para o ZX81 de 16K — não é Spectrum
  nem ZX80).

O slug `danger-in-the-flower-bed` estava livre no catálogo,
no `repo/` e em todas as pastas `sequencia-*/` (conferido
antes de fixar, com e sem hífen e a fonte revista +
edição). A pasta reservada `the-two-frogs/` foi renomeada
para `danger-in-the-flower-bed/` só depois de confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

Você é uma **mariposa** pairando à esquerda do canteiro,
vigiando os **ovos** que pôs no solo. Os **mosquitos**
descem pela direita; derrube-os com um **jato de pólen**
antes que pousem e roubem os ovos — como no original
(nele, antes que 11 pousassem).

- Mosquito derrubado vale **+10 pontos**; de vez em quando
  surge um mosquito **dourado**, que vale **+50**.
- Mosquito que pousa rouba **1 dos 4 ovos** visíveis no
  canteiro; roubados os 4, você perde uma das **3 vidas**.
  O fim da noite (relógio zerado) também custa uma vida.
- **Cota: 12 ou 20 mosquitos** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Relógio da noite conforme o nível: **75/50/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Na
  **metade da cota** os mosquitos descem e surgem mais
  rápido ("METADE RAPIDO!"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o canteiro de 16×9 com 4 ovos
visíveis (4 roubados custam uma vida, em vez dos 11 pousos
do original), um jato de pólen por vez, o mosquito dourado,
o relógio da noite por nível com 3 vidas, a aceleração na
metade da cota e a cota são acréscimos do molde sobre a
descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **A/Z** sobe e desce, **M** dispara o jato
  de pólen. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** move a mariposa, o botão
  de fogo dispara o jato.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/danger-in-the-flower-bed.c`) gera
três versões de vídeo, cada uma com a fita principal em
modo de jogo (TLOAD) e a fita reserva em BASIC (`LOAD` +
`RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `danger-in-the-flower-bed.wav` / `.cas` | `danger-in-the-flower-bed-basic.wav` / `.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `danger-in-the-flower-bed-mono.wav` / `.cas` | `danger-in-the-flower-bed-mono-basic.wav` / `.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `danger-in-the-flower-bed-sg6.wav` / `.cas` | `danger-in-the-flower-bed-sg6-basic.wav` / `.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `danger-in-the-flower-bed` (CG6 gaming) | `$31BD` |
| `danger-in-the-flower-bed-basic` (CG6 BASIC) | `$339B` |
| `danger-in-the-flower-bed-mono` (RG6 gaming) | `$31DB` |
| `danger-in-the-flower-bed-mono-basic` (RG6 BASIC) | `$33B9` |
| `danger-in-the-flower-bed-sg6` (SG6 gaming) | `$313A` |
| `danger-in-the-flower-bed-sg6-basic` (SG6 BASIC) | `$3318` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na CG6 o jardim é verde, a mariposa
e o pólen são amarelos e os mosquitos são vermelhos. Na
SG6, como cada bloco 2×3 tem uma cor só, a mariposa e o
dourado são amarelos e o mosquito é vermelho sobre o fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (12 e 20), H ajuda, Q
inerte no teclado, subir/descer com A/Z, jato com M, ovos e
mariposa na grade, noite drenando, piloto automático
alinhando a mariposa e derrubando mosquitos até cumprir a
cota, metade da cota, cena surgindo, bônus, pousos e
amanhecer tirando as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q descendo e o fogo disparando).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/danger-in-the-flower-bed.c`, `tests/smoke_z80.py`, os
6 previews e, para cada um dos 6 builds, executável,
`.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
