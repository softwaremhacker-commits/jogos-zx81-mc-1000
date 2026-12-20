# River Rescue — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Ass and the Lap
Dog"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **River Rescue**, de **Julian North**, de Pontefract, West
  Yorkshire;
- type-in **ZX81** publicado na seção de iniciantes de *Sinclair
  Programs*, **janeiro de 1984, p. 15** (no sumário da edição, a
  seção de iniciantes ZX-81 lista *River Rescue* entre *Clock* e
  *Hoppit*).

O slug `river-rescue` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e sem
hífen, variantes de grafia e a fonte revista + edição + página). A
pasta reservada `the-ass-and-the-lap-dog/` foi renomeada para
`river-rescue/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública do gênero, com
as adaptações declaradas abaixo.

## Como jogar

Você comanda o barco de resgate no rio. Uma pessoa cai da **ponte**
no topo da tela e desce linha a linha; a ponte mostra a marca na
coluna de quem cai e o entalhe na coluna do seu barco. Alinhe o
barco sob a pessoa para pegá-la quando ela chegar à linha do
barco, ou jogue a **boia com corda** para resgatá-la antes: a boia
só alcança quem estiver na mesma coluna do barco, e resgatar ainda
alto vale mais pontos (50 + 10 por linha de altura restante; pegar
no barco vale 50). Se a pessoa cair na água, você perde uma das
**3 vidas**.

- **Cordas: 30** no total, uma a menos a cada boia jogada. Sem
  cordas, resta pegar a pessoa no barco.
- **Cota: 8 ou 12 resgates** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por corda
  restante.
- Na **metade da cota** a correnteza aperta: a queda acelera e a
  pessoa passa a desviar de lado ao cair (o desvio também vale no
  nível difícil).
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade da queda); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem o barco para esquerda/direita, **M**
  joga a boia. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita movem o barco e o botão de fogo
  joga a boia.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/river-rescue.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `river-rescue.wav` / `river-rescue.cas` | `river-rescue-basic.wav` / `river-rescue-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `river-rescue-mono.wav` / `river-rescue-mono.cas` | `river-rescue-mono-basic.wav` / `river-rescue-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `river-rescue-sg6.wav` / `river-rescue-sg6.cas` | `river-rescue-sg6-basic.wav` / `river-rescue-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `river-rescue` (CG6 gaming) | `$2BCB` |
| `river-rescue-basic` (CG6 BASIC) | `$2DA9` |
| `river-rescue-mono` (RG6 gaming) | `$2C0D` |
| `river-rescue-mono-basic` (RG6 BASIC) | `$2DEB` |
| `river-rescue-sg6` (SG6 gaming) | `$2CD3` |
| `river-rescue-sg6-basic` (SG6 BASIC) | `$2EB1` |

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

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q inerte
no teclado, barco preso à sua linha (A/Z não o tiram dela),
movimento O/P, boia errada com consumo de corda, piloto automático
alinhando o barco na marca da ponte e resgatando até cumprir a
cota, metade da cota, bônus, derrota por quedas na água sucessivas
no difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/river-rescue.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.
