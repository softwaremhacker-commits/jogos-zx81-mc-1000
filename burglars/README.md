# Burglars — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Conversão para o CCE MC-1000 (modo de jogo, 16 KB) do type-in
**Burglars**, de Andrew Brydon, publicado na revista
**ZX Computing**, edição de dezembro de 1983/janeiro de 1984,
p. 59, sob o cabeçalho "ZX81 GAME", para ZX81 expandido.

## Origem e troca declarada

O cogitado da sequência 341 era a fábula de Esopo
**"The Bear and the Dog"**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas (é fábula,
sem jogo ZX81 localizado). Pela regra da frente, houve
**troca declarada** por um type-in ZX81 confirmado ainda
não convertido: **Burglars** (ZX Computing, dez/1983–jan/1984,
p. 59, Andrew Brydon).

O corpo da edição foi conferido (não só o sumário): o texto
descreve o ladrão representado pelo caractere "O", que anda
pela sala com as teclas de cursor do ZX81, desviando de
cadeiras e mesas para manter o ruído baixo; o cofre é
cercado de pads de pressão, alguns desativados pelo cúmplice
sem dizer quais; é preciso pisar no símbolo sob o cofre para
roubar o loot, depressa, porque o vigia confere a sala de
tempos em tempos. A listagem BASIC da revista **não** foi
copiada; a mecânica foi recriada a partir dessa descrição
pública, com as adaptações declaradas abaixo.

Anti-duplicado: slug `burglars` livre no catálogo
(`CATALOGO-ZX81.md`), em `repo/` e em todas as pastas
`sequencia-*/` (variantes com/sem hífen, título, autor e
revista+edição+página conferidos). Descartados no caminho,
por já convertidos ou por não serem ZX81 no corpo da edição:
Cover the Box (= Shut the Box, já convertido), Fire Brigade/
Fire Escape (já convertido), Ol' Faithful (ZX80) e
Clearance/Generate/Amaze (Spectrum). A pasta reservada
`cogitado-bear-dog/` foi renomeada para `burglars/` só após
confirmar o destino livre.

## Como jogar

Você é o ladrão (vermelho na CG6) que entra pela porta à
esquerda da sala. O cofre amarelo fica no canto direito;
pise no símbolo do loot logo **sob o cofre** para roubá-lo
antes de o vigia voltar (relógio `T` no painel; a porta
pisca nos últimos 10 segundos).

- **O/P/A/Z** (teclado) ou **joystick 1** move o ladrão.
  Quem começa escolhe o controle, sem misturar. No teclado,
  Q é inerte (é o "baixo" do joystick 1).
- **M** (ou fogo do joystick) é a **sonda**: revela os pads
  num raio de 2 casas ao redor do ladrão — pad ativo em
  vermelho, pad desativado em verde — e custa **3 segundos**
  do vigia. As sondas são limitadas por sala.
- Mesas e cadeiras **bloqueiam** a passagem; bater nelas (ou
  na parede/cofre) faz barulho e custa **2 segundos**.
- Sob o tapete há **pads de pressão ocultos**: alguns foram
  desativados pelo cúmplice (pisar é seguro), os ativos
  disparam o alarme e custam uma vida. Sem sondar, é aposta.
- Se o tempo zerar, o vigia chega e você perde uma vida.
- Cada cofre vale **500 pontos + 5 por segundo restante**,
  mais 1 ponto por passo, e soma o valor do loot ao total.
- **A** no título escolhe o nível: FÁCIL (75 s, 12 sondas,
  ~12% de pads ativos), NORMAL (60 s, 9 sondas, ~18%) ou
  DIFÍCIL (45 s, 6 sondas, ~25%).
- **B** no título escolhe a cota: **2 ou 3 cofres**.
- **H** abre a ajuda. **ESPAÇO** pausa (ENTER volta,
  R recomeça, T título).
- 3 vidas; na metade da cota, uma vida extra. Ao cumprir a
  cota, bônus de **300 + 100 por vida** restante.
- Textos em pt-BR sem acentos. Crédito apenas
  "Preparado por Marcelo Coelho Silva."

## Adaptações declaradas

- Sala em grade 20×10 com paredes, janelas e porta do vigia;
  cofre fixo no canto direito e loot sob ele, como no
  original.
- A sonda com M/fogo (raio 2, custa 3 s) é adaptação para
  tornar os pads ocultos jogáveis sem depender só de sorte;
  no original, os pads desativados são desconhecidos e não
  há sonda.
- Bater em móvel/parede custa 2 s (o "manter o ruído baixo"
  do original virando custo de tempo).
- Um caminho seguro serpenteante, sem pads nem móveis, é
  gerado a cada sala para ela ser sempre vencível; fora dele,
  móveis, pads ativos e desativados são sorteados conforme
  o nível.
- Níveis (A), cota de 2/3 cofres (B), 3 vidas, vida extra na
  metade da cota e bônus 300 + 100/vida seguem o padrão da
  frente; o original é uma sala só, com "another go?".
- Valor do loot por cofre cresce a cada sala roubada.

## Versões e fitas

Mesmo fonte C (`src/burglars.c`), três versões visuais, cada
uma em gaming/TLOAD (`-subtype=gaming`) e reserva BASIC:
6 builds, 12 fitas WAV/CAS, com `.bin` e `.map` ao lado.

| Build | Versão | Fitas |
|---|---|---|
| `burglars` | CG6 colorida, gaming | `burglars.wav` / `.cas` |
| `burglars-basic` | CG6 colorida, BASIC | `burglars-basic.wav` / `.cas` |
| `burglars-mono` | RG6 fiel preto sobre branco (`-DMONO`), gaming | `burglars-mono.wav` / `.cas` |
| `burglars-mono-basic` | RG6, BASIC | `burglars-mono-basic.wav` / `.cas` |
| `burglars-sg6` | SG6 em blocos (`-DSG6`), gaming | `burglars-sg6.wav` / `.cas` |
| `burglars-sg6-basic` | SG6, BASIC | `burglars-sg6-basic.wav` / `.cas` |

Compilação: `./build.sh` (z88dk `+mc1000` local do Freeway,
`-Cz--audio -Cz--fast`), que confere `BSS_END < $4000` nos
seis builds.

## Técnica

- Modo de jogo do MC-1000, IRQ própria, matriz de teclado AY
  direta com reg7 reescrito a cada leitura.
- Desenho incremental da sala 20×10 (só células que mudam);
  HUD com placar, cofres/cota, vidas, sala, tempo do vigia,
  sondas e loot acumulado.
- `BSS_END` dos seis builds (todos < `$4000`):
  `burglars` `$3C9C`, `burglars-basic` `$3E7A`,
  `burglars-mono` `$3C3C`, `burglars-mono-basic` `$3E1A`,
  `burglars-sg6` `$3C7E`, `burglars-sg6-basic` `$3E5C`.
- Cuidados com miscompilações do sccz80: sem soma de
  booleanos, sem indexar `unsigned char` com `signed char`,
  sem elemento de array direto em expressão, sem laço com
  `%`/`continue`, sem índice 3D, sem `grid[y*20+x]` direto
  em expressão, sem `mask & (1<<i)` e sem condição composta
  com `&&` nos trechos novos — passos simples e índices em
  variável temporária.

## Previews e testes

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png` (jogo) e
`preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título).

Smoke test sem pokes (`tests/smoke_z80.py`, Python do venv
`/tmp/z80venv`), verde nas três versões:

- CG6: **88/88**
- RG6 (`-DMONO`): **89/89** (checagem extra de preto sobre
  branco)
- SG6 (`-DSG6`): **88/88**

O smoke cobre título, nível (A), cota (B), ajuda (H), início
por teclado e por joystick 1, Q inerte no teclado, barulho
ao bater, sonda, piloto BFS até o loot evitando móveis e
pads ativos (cota cumprida, vida extra na metade, bônus),
pausa ESPAÇO com ENTER/R/T, cota de 3, joystick com baixo
(pat4) e piloto, e derrota pisando nos pads ativos até
zerar as vidas.

## Ressalvas

- Na SG6, o placar e os textos são desenhados em blocos
  64×48, com a mesma mecânica; a leitura é mais grossa que
  nas versões CG6/RG6.
- Sem teste em hardware real nem no MAME4droid registrado;
  a validação é o smoke em emulador Z80 sem pokes e os
  previews acima.
