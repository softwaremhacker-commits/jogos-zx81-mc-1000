# Security Devices — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Peacock and
the Crane"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Security Devices**, autor não localizado por extenso na
  digitalização consultada;
- type-in para **ZX81** na seção ZX-81 de *Sinclair Programs*,
  **outubro de 1983**, **p. 21** (o índice da edição confirma
  título, seção e página; a descrição pública diz que é uma
  rotina em código de máquina para proteger o software de
  usuários indesejados: o programa só roda depois de receber
  um sinal na entrada EAR, com a tecla BREAK desativada e a
  tela aleatória enquanto espera).

Candidatos conferidos e descartados por já convertidos:
Duck Shoot (*Sinclair Programs*, dezembro de 1983, p. 27 —
outra fonte do mesmo título já convertida) e os demais
type-ins da seção ZX-81 das edições de setembro, outubro e
dezembro de 1983 (os restantes eram da seção Spectrum). O
slug `security-devices` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen, variantes de grafia e a fonte
revista + edição + página). A pasta reservada
`the-peacock-and-the-crane/` foi renomeada para
`security-devices/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O original é um **utilitário** de proteção; aqui ele vira
jogo (adaptação declarada). **Piratas** descem pelo circuito
em direção às **4 portas do cofre de discos**. O **guarda**
anda nas fileiras 6–7 diante das portas e dispara o **sinal**
— o mesmo sinal que libera o programa protegido — para
repelir o pirata da sua coluna. Repelir vale **25 pontos**;
a cada cinco piratas, um é **dourado** e vale **+50** extras.

- Pirata que alcança a porta **rouba o disco** e custa uma
  das 3 vidas; ficar **sem tempo** (90 / 75 / 60 conforme o
  nível) também custa vida.
- O sinal gasta **energia** (máximo 10), que recarrega com o
  tempo e a cada pirata repelido.
- **Cota: 12 ou 20 piratas repelidos** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** os piratas **aceleram**.
- **A** no título muda o nível (fácil / normal / difícil —
  piratas mais rápidos e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o utilitário de proteção vira jogo de
defesa do cofre; guarda, piratas, portas, energia do sinal,
pirata dourado, aceleração na metade da cota, cota e bônus
são acréscimos do molde sobre a descrição pública (rotina
que protege o software de usuários indesejados, liberada por
sinal na entrada EAR, com BREAK desativado e tela aleatória).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** guarda esquerda/direita, **A/Z** sobe/
  desce de fileira, **M** dispara o sinal. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita movem o guarda, cima/baixo
  trocam de fileira e o botão de fogo dispara o sinal.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/security-devices.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `security-devices.wav` / `security-devices.cas` | `security-devices-basic.wav` / `security-devices-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `security-devices-mono.wav` / `security-devices-mono.cas` | `security-devices-mono-basic.wav` / `security-devices-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `security-devices-sg6.wav` / `security-devices-sg6.cas` | `security-devices-sg6-basic.wav` / `security-devices-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `security-devices` (CG6 gaming) | `$31BF` |
| `security-devices-basic` (CG6 BASIC) | `$339D` |
| `security-devices-mono` (RG6 gaming) | `$31DC` |
| `security-devices-mono-basic` (RG6 BASIC) | `$33BA` |
| `security-devices-sg6` (SG6 gaming) | `$32BE` |
| `security-devices-sg6-basic` (SG6 BASIC) | `$349C` |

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

- CG6: **84/84**
- RG6: **85/85** (checagem extra de preto sobre branco)
- SG6: **84/84**

O smoke cobre título, A nível, B cota (12 e 20), H ajuda, Q
inerte no teclado, guarda por O/P, fileira por A/Z, sinal
repelindo o pirata inicial, piloto automático alinhando o
guarda à coluna do pirata até cumprir a cota, metade da cota
com aceleração, bônus, derrota parado no difícil (piratas
roubando os discos), pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/security-devices.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
