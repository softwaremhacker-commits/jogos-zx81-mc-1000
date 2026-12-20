# Escape! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Fox and
the Goat"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Escape!**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 18** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `escape` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte livro + ano + página; *Escape from
Manhattan*, *Escape from Mars* e *Escape from Shazzar*, já
convertidos, são outros jogos, de outras fontes). A pasta
reservada `the-fox-and-the-goat/` foi renomeada para
`escape/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Os robôs prenderam você e tomaram suas armas, mas esqueceram
o **relógio sonar**, que emite som em qualquer frequência.
Ache a **frequência de ressonância** dos guardas robôs e eles
vibram até cair — você tem só **cinco pulsos** por cela.

- Ajuste a frequência de **1 a 100** no mostrador e emita o
  pulso. A dica diz se foi **baixa** ou **alta**, e o relógio
  **vibra** quando você está perto.
- Erro **longe** demais custa 3 de tempo: frequência baixa
  demais **racha o teto** da prisão, alta demais dá **dor de
  cabeça**.
- Cinco pulsos errados fazem os guardas acordarem: perde uma
  das 3 vidas.
- Fuga vale **100 pontos** mais **20 por pulso que sobrar** e
  repõe **3 de tempo**; a cada três celas o guarda é
  **dourado** e vale **+50** extras.
- **Cota: 4 ou 6 fugas** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** a tolerância da frequência encolhe.
- **A** no título muda o nível (fácil / normal / difícil —
  tolerância maior ou menor e tempo menor); **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: cela com os dois guardas e mostrador,
ajuste de 1 em 1 e de 10 em 10, dica baixa/alta com vibração
de proximidade, custo de tempo do erro longe, pontos e bônus
por pulso restante, guarda dourado, tolerância menor na
metade da cota e cota são acréscimos do molde sobre a
descrição pública (relógio sonar, frequência de ressonância
dos guardas, cinco chances, baixa demais derrubando o prédio
e alta demais dando dor de cabeça).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ajusta a frequência de 1 em 1, **A/Z**
  de 10 em 10, **M** emite o pulso. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** ajusta de 1 em 1,
  **cima/baixo** de 10 em 10 e o botão de fogo emite o pulso.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/escape.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `escape.wav` / `escape.cas` | `escape-basic.wav` / `escape-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `escape-mono.wav` / `escape-mono.cas` | `escape-mono-basic.wav` / `escape-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `escape-sg6.wav` / `escape-sg6.cas` | `escape-sg6-basic.wav` / `escape-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `escape` (CG6 gaming) | `$327A` |
| `escape-basic` (CG6 BASIC) | `$3458` |
| `escape-mono` (RG6 gaming) | `$32A1` |
| `escape-mono-basic` (RG6 BASIC) | `$347F` |
| `escape-sg6` (SG6 gaming) | `$3324` |
| `escape-sg6-basic` (SG6 BASIC) | `$3502` |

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

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, ajuste de frequência de 1 e de 10,
vibração de proximidade, pulso baixo rachando o teto, piloto
automático ajustando a frequência e fugindo até cumprir a
cota, metade da cota, guarda dourado, bônus, cinco erros
perdendo vida e derrota no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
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
`src/escape.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
