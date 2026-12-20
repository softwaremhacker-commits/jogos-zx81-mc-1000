# Suicidal Fighter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Farmer and the
Stork"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Suicidal Fighter**, de **Edward Stratton**, de Eastleigh,
  Hampshire;
- type-in para o **ZX81 de 1K** (programa de iniciantes) publicado
  em *Sinclair Programs*, **maio de 1984, p. 49**.

Descrição pública da página da revista, em substância: o jogador
controla o "+" alinhando-o com as balas que vêm e, já na linha de
fogo, atira para dispersá-las; no original, **Z** e **C** movem
para esquerda/direita e **M** atira.

O slug `suicidal-fighter` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e sem
hífen, variantes de grafia e a fonte revista + edição + página). A
pasta reservada `the-farmer-and-the-stork/` foi renomeada para
`suicidal-fighter/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você é o **"+"** na linha de baixo do campo, sob a **trincheira**
inimiga no topo da tela. Uma bala desce linha a linha; a trincheira
mostra a marca na coluna da bala e o entalhe na coluna do seu "+".
Entre na **linha de fogo** — alinhe o "+" na mesma coluna da bala —
e atire para dispersá-la: dispersar ainda alto vale mais pontos
(50 + 10 por linha de altura restante). Tiro fora da coluna da bala
erra. Se a bala chegar à linha de baixo sem ser dispersada, você
perde uma das **3 vidas**, alinhada ou não.

- **Tiros: 40** no total, um a menos a cada tiro. Sem tiros, não há
  como dispersar a bala.
- **Cota: 10 ou 16 balas dispersadas** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 2 por
  tiro restante.
- Na **metade da cota** o fogo aperta: a bala desce mais rápido e
  passa a derivar de lado ao descer (a deriva também vale no nível
  difícil).
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade da descida); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem o "+" para esquerda/direita (adaptação
  das teclas Z/C do original ao molde da frente), **M** atira. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita movem o "+" e o botão de fogo
  atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/suicidal-fighter.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e a
fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `suicidal-fighter.wav` / `suicidal-fighter.cas` | `suicidal-fighter-basic.wav` / `suicidal-fighter-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `suicidal-fighter-mono.wav` / `suicidal-fighter-mono.cas` | `suicidal-fighter-mono-basic.wav` / `suicidal-fighter-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `suicidal-fighter-sg6.wav` / `suicidal-fighter-sg6.cas` | `suicidal-fighter-sg6-basic.wav` / `suicidal-fighter-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `suicidal-fighter` (CG6 gaming) | `$2B7F` |
| `suicidal-fighter-basic` (CG6 BASIC) | `$2D5D` |
| `suicidal-fighter-mono` (RG6 gaming) | `$2BBE` |
| `suicidal-fighter-mono-basic` (RG6 BASIC) | `$2D9C` |
| `suicidal-fighter-sg6` (SG6 gaming) | `$2C8E` |
| `suicidal-fighter-sg6-basic` (SG6 BASIC) | `$2E6C` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (sem redesenhar a tela inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três versões,
tudo verde:

- CG6: **82/82**
- RG6: **83/83** (checagem extra de preto sobre branco)
- SG6: **82/82**

O smoke cobre título, A nível, B cota (10 e 16), H ajuda, Q inerte
no teclado, "+" preso à sua linha (A/Z não o tiram dela),
movimento O/P, tiro errado com consumo de munição, piloto automático
alinhando o "+" na marca da trincheira e atirando até cumprir a
cota, metade da cota, bônus, derrota por balas sucessivas chegando
embaixo no difícil, pausa com ESPAÇO/ENTER/R/T e partida completa
pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/suicidal-fighter.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.
