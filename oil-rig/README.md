# Oil Rig — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Bat and the
Birds"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Oil Rig** (no sumário da edição, *Oilrig*), de **Paul
  Greathead**;
- type-in **ZX81 16K** publicado na seção ZX-81 de
  *Sinclair Programs*, **novembro de 1984, p. 49**. A descrição
  pública diz que, numa plataforma de petróleo no Mar do Norte, o
  operário escorrega sem parar no convés oleoso e tem de pular os
  buracos para não cair, sobrevivendo o máximo possível.

O slug `oil-rig` estava livre no catálogo, no `repo/` e em todas
as pastas `sequencia-*/` (conferido antes de fixar, com e sem
hífen — `oilrig` —, variantes de grafia e a fonte revista +
edição + página). A pasta reservada `the-bat-and-the-birds/` foi
renomeada para `oil-rig/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O operário escorrega sozinho para a direita pelo convés da
plataforma. Pule os **buracos** do convés e chegue à bandeira no
fim de cada travessia antes de o tempo acabar. Travessia vale 50
pontos + 1 por segundo restante; **barril** apanhado no convés
vale 25 e **mancha de óleo** faz o próximo vão vir depressa.

- Cair num buraco ou deixar o tempo esgotar custa uma das
  **3 vidas**.
- **Cota: 8 ou 12 travessias** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  segundo restante.
- Na **metade da cota** surge um buraco a mais, o deslize
  acelera e o tempo da travessia aperta.
- **A** no título muda o nível (fácil / normal / difícil —
  tempo da travessia de 20 / 15 / 10 segundos e deslize mais
  rápido, com 3 buracos no difícil); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **M** ou **A** pula (dois vãos), **O** freia,
  **Z** freia forte e **P** acelera o deslize. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** cima ou botão de fogo pula, esquerda freia,
  baixo freia forte e direita acelera.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/oil-rig.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `oil-rig.wav` / `oil-rig.cas` | `oil-rig-basic.wav` / `oil-rig-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `oil-rig-mono.wav` / `oil-rig-mono.cas` | `oil-rig-mono-basic.wav` / `oil-rig-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `oil-rig-sg6.wav` / `oil-rig-sg6.cas` | `oil-rig-sg6-basic.wav` / `oil-rig-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `oil-rig` (CG6 gaming) | `$2C7A` |
| `oil-rig-basic` (CG6 BASIC) | `$2E58` |
| `oil-rig-mono` (RG6 gaming) | `$2C9D` |
| `oil-rig-mono-basic` (RG6 BASIC) | `$2E7B` |
| `oil-rig-sg6` (SG6 gaming) | `$2CAF` |
| `oil-rig-sg6-basic` (SG6 BASIC) | `$2E8D` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (cenário uma vez por travessia; a cada
deslize ou pulo, só a faixa do convés e o operário).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **86/86**
- RG6: **87/87** (checagem extra de preto sobre branco)
- SG6: **86/86**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, buracos
e barris no convés, deslize automático, Q inerte no teclado,
freio/impulso por O/P/Z, pulo por M, piloto automático pulando
os buracos até cumprir a cota, metade da cota, bônus, derrota
freiando até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive o
"baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/oil-rig.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
