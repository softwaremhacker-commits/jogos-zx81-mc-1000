# Space Mines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Bear and the
Travelers"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Space Mines**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81** em *Computer Spacegames* (Usborne,
  **1982**), **pp. 24–25** (sumário e texto conferidos; o
  texto diz: o líder recém-eleito de uma colônia mineira no
  planeta Astron decide a venda de minério aos comerciantes
  intergalácticos, a compra de comida e a compra e venda de
  minas, tentando manter o povo satisfeito e sobreviver aos
  10 anos de mandato).

O slug `space-mines` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte livro + ano + página; `mines-of-saturn`,
`minesweeper` e `sea-mines` são outros jogos). A pasta
reservada `the-bear-and-the-travelers/` foi renomeada para
`space-mines/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você governa a **colônia mineira de Astron** por mandatos de
**10 anos**. A cada ano as minas produzem minério e você toma
**4 decisões em sequência**, confirmando cada uma:

1. **Vender minério** ao preço do ano;
2. **Vender minas** (se precisar de caixa);
3. **Gastar em comida** — a meta é por pessoa e muda com o
   nível; gastar bem acima dela deixa o povo satisfeito,
   gastar abaixo derruba a satisfação;
4. **Comprar minas** com a sobra (teto de 12).

- Ano bem governado vale **+50 pontos**; completar o mandato
  de 10 anos vale **+300** mais um bônus do caixa restante.
- Satisfação alta faz o povo e a produção crescerem;
  satisfação baixa encolhe os dois. Se a satisfação cair
  demais há **revolta**, se o povo cair demais a colônia
  **colapsa** e sem minas, minério nem caixa é **falência** —
  qualquer um custa uma das 3 vidas e o mandato recomeça.
- Um **meteoro** raro pode cortar povo e produção pela metade.
- **Cota: 2 ou 3 mandatos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** a meta de comida sobe e o meteoro
  fica mais provável.
- Cada ano tem tempo para decidir (60/45/35 conforme o
  nível); se zerar, o ano se resolve com o que já foi
  decidido. **A** no título muda o nível (fácil / normal /
  difícil — meta de comida maior, menos tempo e meteoro mais
  provável); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: as 4 decisões em sequência com ajuste
por teclas e confirmação no fogo, preços sorteados por ano,
meta de comida por pessoa conforme o nível, satisfação que
sobe e desce com povo e produção reagindo, meteoro raro,
revolta/colapso/falência custando vida, pontos por ano e por
mandato com bônus do caixa, tempo por ano, comida mais cara
na metade da cota e a cota são acréscimos do molde sobre a
descrição pública (governar a colônia decidindo venda de
minério, compra de comida e compra/venda de minas por 10
anos mantendo o povo satisfeito).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ajusta o valor de pouco em pouco,
  **A/Z** ajusta de muito em muito e **M** confirma a decisão.
  A tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** ajusta de pouco em
  pouco, **cima/baixo** ajusta de muito em muito e o botão de
  fogo confirma a decisão.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/space-mines.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `space-mines.wav` / `space-mines.cas` | `space-mines-basic.wav` / `space-mines-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `space-mines-mono.wav` / `space-mines-mono.cas` | `space-mines-mono-basic.wav` / `space-mines-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `space-mines-sg6.wav` / `space-mines-sg6.cas` | `space-mines-sg6-basic.wav` / `space-mines-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `space-mines` (CG6 gaming) | `$3628` |
| `space-mines-basic` (CG6 BASIC) | `$3806` |
| `space-mines-mono` (RG6 gaming) | `$3649` |
| `space-mines-mono-basic` (RG6 BASIC) | `$3827` |
| `space-mines-sg6` (SG6 gaming) | `$3716` |
| `space-mines-sg6-basic` (SG6 BASIC) | `$38F4` |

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

O smoke cobre título, A nível, B cota (2 e 3), H ajuda, Q
inerte no teclado, ajustar o valor de pouco e de muito,
confirmar a venda de minério rendendo dinheiro, piloto
automático gerenciando a colônia (vende o minério, alimenta o
povo e compra mina com a sobra) até cumprir a cota, metade da
cota, nave dos comerciantes e colônia surgindo, bônus, deixar
o povo sem comida até a revolta perder as vidas no difícil,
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
`src/space-mines.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
