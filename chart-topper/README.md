# Chart Topper (ZX81) para o MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 342 da frente ZX 81 - MC 1000. Você é o empresário de uma
banda pop: faça shows, divulgue, feche contrato com gravadora, lance
singles e álbuns e leve o disco à posição 1 das paradas antes do
prazo da carreira — sem gastar mais do que tem em caixa, ou é
demitido na hora.

## Origem e troca declarada

O cogitado da sequência era a fábula de Esopo **"The Wolf and the
Bear"**, que não tem edição ZX81/TS1000 confirmada nas buscas: é
fábula, sem jogo ZX81 localizado. Substituto escolhido, com a troca
declarada aqui e no cabeçalho do fonte: **Chart Topper** (grafado
"Charttopper" no sumário), de **Mike Hyams**, type-in da revista
**ZX Computing**, edição de **agosto/setembro de 1985, página 56**.
O corpo da edição foi conferido: a página abre na seção "ZX80/81" e
a descrição editorial apresenta um jogo de estratégia de empresário
de banda — gastar mais do que tem causa demissão imediata, shows em
pub/clube pagam na noite, é preciso um número mínimo de apresentações
antes de lançar single ou álbum, sem contrato com gravadora não há
receita dos discos, ofertas ruins podem prender a banda a percentual
baixo, os primeiros lançamentos tendem a flopar e o megaestrelato
pode levar ao número um.

Anti-duplicado: título e slug `chart-topper` livres no catálogo, em
`repo/` e em todas as `sequencia-*/`, conferidas as variantes com e
sem hífen (`charttopper`, `topper`) e a fonte revista+edição+página;
a única pasta `*chart*` existente é `alphabet-chart`, jogo distinto.
Descartados na investigação, por já convertidos ou por não serem
ZX81 no corpo da edição: Paintpad e Clearance (Spectrum no corpo),
Ol' Faithful (ZX80), Cover the Box (= Shut the Box, já convertido),
Fire Brigade (= Fire Escape no corpo), Alphabet Sort (já convertido
como Alphabetical Sorting), Horserace (= Horse Race) e Old
Forty-Niner (= Forty Niner). A pasta reservada `cogitado-wolf-bear/`
foi renomeada para `chart-topper/` só após confirmar o destino livre.

Sem ROM, código, arte ou listagem copiados: a mecânica foi recriada
do título e da descrição pública, com as adaptações abaixo.

## Como jogar

- Título: **A** nível (fácil/normal/difícil = prazo de 52/40/30
  semanas por carreira), **B** cota (2 ou 3 números 1), **H** ajuda,
  **ENTER** joga no teclado; qualquer direção/fogo do joystick 1
  começa no joystick. Quem começa escolhe o controle, sem misturar.
- No jogo: **O/P** escolhe a ação, **A/Z** a intensidade (0 a 4),
  **M** executa. No joystick 1: esquerda/direita escolhem a ação,
  cima/baixo a intensidade, fogo executa. **Q é inerte no teclado**
  (é o "baixo" do joystick 1).
- Ações: **SHOW** (rende caixa e fãs), **DIVULGA** (custa 200 a 1000,
  ganha fãs e hype), **CONTRATO** (percentual de royalties de 5% a
  9%, exige base de fãs), **SINGLE** (custa 800 a 1600; exige 3 shows
  e contrato), **ALBUM** (custa 2500 a 4500; exige 2 singles) e
  **SEMANA** (deixa a semana passar).
- Cada ação executada fecha a semana: despesas de 150, royalties se o
  disco estiver até a posição 50, e a posição sobe conforme fãs e
  hype (que decai). Ação recusada não fecha a semana. Gastar além da
  caixa, fechar a semana no vermelho ou estourar o prazo custa uma
  vida (demissão/prazo). São 3 vidas; a metade da cota dá vida extra.
- Chegar à posição 1 fecha a carreira e conta para a cota; cumprir a
  cota dá bônus de 300 pontos mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** título.
- Textos em pt-BR sem acentos. Crédito apenas "Preparado por Marcelo
  Coelho Silva." / "MARCELO COELHO SILVA".

## Adaptações declaradas

Semana por ação com as seis ações acima; intensidade 0–4; caixa
inicial 2000, fãs iniciais 100, posição 99 (fora das paradas) a 1;
custos e ganhos simplificados; entrada nas paradas calculada por
fãs, hype e intensidade; royalties semanais proporcionais à posição
e ao percentual do contrato; despesas semanais fixas; cota de 2 ou 3
números 1 (tecla B); prazo por nível (tecla A); falência/demissão ao
gastar além da caixa ou fechar a semana no vermelho; 3 vidas, vida
extra na metade da cota, bônus 300 + 100/vida; cena de palco/plateia
recriada nos três modos de vídeo do MC-1000.

## Versões e fitas

Mesmo fonte C (`src/chart-topper.c`), três variantes de vídeo, cada
uma em gaming/TLOAD (`-subtype=gaming`) e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin` e `.map` de cada build.

| Build | Vídeo | Carga | Fitas |
|---|---|---|---|
| `chart-topper` | CG6 colorida | gaming/TLOAD | `.wav` / `.cas` |
| `chart-topper-basic` | CG6 colorida | reserva BASIC | `.wav` / `.cas` |
| `chart-topper-mono` | RG6 fiel preto sobre branco (`-DMONO`) | gaming/TLOAD | `.wav` / `.cas` |
| `chart-topper-mono-basic` | RG6 fiel preto sobre branco (`-DMONO`) | reserva BASIC | `.wav` / `.cas` |
| `chart-topper-sg6` | SG6 em blocos (`-DSG6`) | gaming/TLOAD | `.wav` / `.cas` |
| `chart-topper-sg6-basic` | SG6 em blocos (`-DSG6`) | reserva BASIC | `.wav` / `.cas` |

## Técnica

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura,
desenho incremental da cena 20×10. Compilação com o z88dk `+mc1000`
local do Freeway, `-Cz--audio -Cz--fast`, pelo `build.sh`, que falha
se `BSS_END >= $4000`.

| Build | `.bin` | `BSS_END` |
|---|---|---|
| `chart-topper` | 14547 bytes | `$39D3` |
| `chart-topper-basic` | 14300 bytes | `$3BB1` |
| `chart-topper-mono` | 14451 bytes | `$3973` |
| `chart-topper-mono-basic` | 14204 bytes | `$3B51` |
| `chart-topper-sg6` | 14437 bytes | `$3965` |
| `chart-topper-sg6-basic` | 14190 bytes | `$3B43` |

Todos os `BSS_END < $4000`.

## Previews e testes

6 previews gerados pelo smoke e conferidos visualmente:
`preview.png`, `preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png` (título e jogo nas três variantes; RG6 preto
sobre branco; SG6 em blocos).

Smoke test `tests/smoke_z80.py`, sem pokes, verde nas três versões:
CG6 **95/95**, RG6 **96/96** (checagem extra preto sobre branco) e
SG6 **95/95** — título, A/B/H, início por teclado, Q inerte, show,
single recusado sem shows, contrato, divulgação, lançamento, piloto
automático até a posição 1 duas vezes (metade da cota com vida
extra, bônus), pausa ENTER/R/T, cota alternativa, joystick 1 com
piloto até o topo e derrota por demissão gastando além da caixa.

Ressalvas: o SG6 é placar em blocos de baixa resolução, como no
padrão da frente; as fitas usam `-Cz--fast`; o smoke simula o Z80 e
não prova hardware real, fita, som nem teclado físico, e não houve
teste no MAME4droid nesta conversão.

Pasta final completa com 40 itens, sem `__pycache__`.
