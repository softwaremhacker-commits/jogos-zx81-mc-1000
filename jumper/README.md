# Jumper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 368 da frente ZX 81 - MC 1000. Você é o
saltador: pule entre seis plataformas sobre a lava,
pegando as estrelas, sem pousar na plataforma do
pássaro e sem cair fora das plataformas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Raven and
the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula; a
busca achou apenas *The Raven* do Spectrum e *The Rats*
(Spectrum/C64). Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Jumper**, de **Luuk Hilhorst**, type-in **ZX81 1K**
  em BASIC, na seção **“The 1K Corral”**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1984**, página **129**;
- o índice de type-ins da revista registra o programa
  como `[G/1/B]` (jogo, ZX81, BASIC) — ou seja, há
  edição ZX81 confirmada, não é coluna de Spectrum.

Anti-duplicado: slug `jumper`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `jumper`/`jump` — livres (*Barrel Jump*, *Log
Jump* e *Jumping Jackrabbit* são outros jogos, já
convertidos). Candidatos descartados: Cover the Box (é
o Shut the Box já convertido), Fire Brigade do sumário
(no corpo é Fire Escape, já convertido), Stopwatch (é
ZX80 no corpo da edição), Chomp (é o Dodgem Chomp já
convertido), Circle e Conversion (colidem com títulos
já convertidos) e Helicopter/House Name File
(vizinhos de já convertidos). A pasta reservada
`cogitado-raven-rat/` foi renomeada para `jumper/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** escolhe a força do salto (**FORCA 1** a
  **FORCA 4**, em plataformas, ou **ESPERA**), **A/Z**
  escolhe a direção (esquerda/direita) e **M** (ou fogo)
  salta. No joystick 1, as direções e o fogo fazem o
  mesmo. A linha de mensagem mostra força e direção
  (ex.: `FORCA 2 DIR`).
- **6 plataformas** de alturas sorteadas sobre a lava,
  cada uma com uma **estrela** de 50 a 150 pontos.
  Pousar na plataforma pega a estrela dela.
- Plataforma mais de **2 acima** da atual não é
  alcançada: o salto falha, você fica onde está e o
  turno passa. Cair fora das plataformas (força demais
  para o lado) é cair na lava e perder uma vida.
- O **pássaro** fica sobre uma plataforma e muda de
  plataforma a cada salto ou espera — um passo para o
  lado, ou para qualquer plataforma no nível difícil.
  Pousar na plataforma dele custa uma vida. **Espera**
  passa a vez para o pássaro sair do caminho.
- **Meta:** pegar as estrelas da meta antes de acabar o
  prazo em saltos. Fácil: 3 estrelas em 14 saltos;
  normal: 4 em 11; difícil: 5 em 9. Estourar o prazo
  custa uma vida. Fechar a rodada vale 500 mais 10 por
  salto restante.
- **Cota:** 2 rodadas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; as
  linhas de informação mostram estrelas/meta
  (`ESTRELAS 2/3`) e prazo/plataforma/direção
  (`SALTOS11 P1 ESQ`).

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; a
  mecânica detalhada do type-in não consta das
  descrições públicas consultadas, então o salto foi
  recriado do título: 6 plataformas de alturas
  sorteadas, força de 1 a 4 plataformas, estrela por
  plataforma, pássaro que muda de plataforma a cada
  salto, espera, meta de estrelas com prazo em saltos,
  cota de 2/3 rodadas, níveis, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/jumper.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jumper.wav` / `jumper.cas` | `jumper-basic.wav` / `jumper-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jumper-mono.wav` / `jumper-mono.cas` | `jumper-mono-basic.wav` / `jumper-mono-basic.cas` |
| SG6 em blocos | `jumper-sg6.wav` / `jumper-sg6.cas` | `jumper-sg6-basic.wav` / `jumper-sg6-basic.cas` |

Na CG6, céu azul, plataformas verdes, estrelas,
saltador e textos amarelos, pássaro e lava vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `jumper` | `$3557` |
| `jumper-basic` | `$3735` |
| `jumper-mono` | `$34F7` |
| `jumper-mono-basic` | `$36D5` |
| `jumper-sg6` | `$34E6` |
| `jumper-sg6-basic` | `$36C4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  saltador que lê plataformas, alturas, estrelas e a
  posição do pássaro, salta para a estrela alcançável
  mais perto sem pousar no pássaro e espera quando não
  há salto seguro — fecha a cota de 2 rodadas pelo
  teclado e uma rodada pelo joystick 1, além de espera,
  estrela, pausa, cota 3 e derrota saltando com força 4
  até cair na lava ou no pássaro:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
