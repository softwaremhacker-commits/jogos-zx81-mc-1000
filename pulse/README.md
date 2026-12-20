# Pulse — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Three
Bulls and the Lion"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Pulse**, de **Timothy Moore**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **setembro de 1985** (página não localizada no texto
  digitalizado; o corpo da edição foi conferido: a descrição
  diz que foi escrito para o ZX81 de 16K — não é Spectrum
  nem ZX80).

O slug `pulse` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte revista + edição). A pasta
reservada `the-three-bulls-and-the-lion/` foi renomeada para
`pulse/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

Você é um **pulso eletrônico** dentro do computador,
andando sobre um **fio**. Junte **oito bits** para formar um
**byte**, pulando os **bugs** que se aproximam pelo fio,
antes que a **barra elétrica** desça até o fio e eletrocute
você — como no original.

- Bit vale **+10 pontos**; fechar o byte vale **+100**
  (valores do original) e faz a barra voltar ao topo.
- De vez em quando surge um bit **dourado**, que vale
  **+50**. Pular um bug sem tocar nele vale **+25**.
- Bug que alcança você no fio, a barra que chega ao fio (ou
  que você toca no pulo) e encostar no **chip da CPU** na
  ponta direita do fio custam uma das **3 vidas** e zeram o
  byte em curso.
- **Cota: 3 ou 5 bytes** (tecla **B** no título). Cumprir a
  cota dá bônus de 300 pontos, 100 por vida restante e 2 por
  segundo restante.
- Relógio da barra conforme o nível: **75/50/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Na
  **metade da cota** a barra drena o dobro e os bugs
  aceleram ("METADE BARRA X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o fio de 15 colunas com o chip da
CPU na ponta (no original, pular nos microchips também
mata), um bit por vez surgindo no fio, o bit dourado, os
+25 por pular o bug, a barra voltando ao topo ao fechar o
byte, tocar a barra no pulo eletrocutar, perder vida zerar
o byte em curso, os tempos por nível com 3 vidas, a
aceleração na metade da cota e a cota são acréscimos do
molde sobre a descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** anda no fio, **M** ou **A** pula.
  **Z** não faz nada no fio. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** anda no fio, **cima**
  ou o botão de fogo pula; **baixo** não faz nada no fio.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/pulse.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a
fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `pulse.wav` / `pulse.cas` | `pulse-basic.wav` / `pulse-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `pulse-mono.wav` / `pulse-mono.cas` | `pulse-mono-basic.wav` / `pulse-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `pulse-sg6.wav` / `pulse-sg6.cas` | `pulse-sg6-basic.wav` / `pulse-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `pulse` (CG6 gaming) | `$33C3` |
| `pulse-basic` (CG6 BASIC) | `$35A1` |
| `pulse-mono` (RG6 gaming) | `$33DF` |
| `pulse-mono-basic` (RG6 BASIC) | `$35BD` |
| `pulse-sg6` (SG6 gaming) | `$3363` |
| `pulse-sg6-basic` (SG6 BASIC) | `$3541` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na CG6 a placa é azul, o fio e o
bit são verdes, o pulso e o bit dourado são amarelos e a
barra e os bugs são vermelhos. Na SG6, como cada bloco 2×3
tem uma cor só, o bit é o bloco verde, o dourado é amarelo,
o bug é vermelho e o pulso é amarelo com faixa vermelha.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **90/90**
- RG6: **91/91** (checagem extra de preto sobre branco)
- SG6: **90/90**

O smoke cobre título, A nível, B cota (3 e 5), H ajuda, Q
inerte no teclado, andar no fio com O/P, pular com M e com
A e pousar no fio, Z inerte, bit e chip na grade, barra
drenando, piloto automático andando até o bit e pulando os
bugs até fechar bytes e cumprir a cota, metade da cota,
cena surgindo, bônus, barra/bugs tirando as vidas no
difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q inerte no fio e o
fogo pulando).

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
`src/pulse.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
