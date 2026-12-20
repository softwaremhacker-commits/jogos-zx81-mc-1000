# Strategy Football — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da sequência 133 do conjunto ZX 81 - MC 1000.
Nada publicado no GitHub.

## Troca declarada

O cogitado era **Simon Says** (brincadeira de comandos). Não há
edição ZX81/TS1000 confirmada nas fontes consultadas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers,
zx81stuff): a Sinclair Library lista Simon Says só para
ZX Spectrum 48K (Touchmaster Ltd, 1984) e o livro "Games for
Your Timex Sinclair 2000" (Spectrum) traz outro Simon Says;
o Simon eletrônico de memória já foi convertido no conjunto
(`simon-zx81/`).

Substituto confirmado: **Strategy Football**, da Timex
Computer Corporation para o Timex/Sinclair 1000 (ZX81),
1983 — catalogado no Timex/Sinclair Computers e na lista de
jogos do ZX81. O slug `strategy-football` estava livre no
catálogo, no `repo/` e na sequência 133 (conferido antes de
fixar o substituto e de novo antes de escrever).

## Mecânica (descrição pública)

Futebol americano de chamadas de jogada, para 1 jogador
contra o computador ou 2 jogadores frente a frente. No
ataque chama-se passe longo, passe curto, corrida por
dentro, corrida por fora, punt ou chute (field goal); na
defesa escolhe-se a formação (aqui: blitz, cobertura,
linha ou zona), que casa melhor ou pior com a jogada
chamada. Pontuação completa: touchdown, field goal e
safety, com descidas (4 para avançar 10 jardas),
interceptação, fumble, passe incompleto, sack, perda da
bola nas quartas descidas, touchback e saída de bola após
pontuar.

## Adaptações declaradas

- Regras recriadas de descrições públicas, em C original;
  sem ROM, código, arte ou textos copiados.
- Textos em pt-BR sem acentos (limite da fonte).
- Relógio em jogadas por quarto (curto 8, normal 12,
  longo 16), 4 quartos, troca de posse no intervalo.
- Touchdown vale 7 (ponto extra automático); field goal
  vale 3, com chance conforme a distância; safety vale 2.
- Empate ao fim do 4º quarto: prorrogação de morte súbita
  (primeiro que pontuar vence).
- Campo horizontal com formações dos dois times, linha de
  scrimmage, linha da primeira descida e animação da bola
  até a nova jarda; em 1 jogador, o computador ataca pelo
  time B e o jogador chama a defesa.
- No SG6, sem os pontos das linhas de jarda (a cor é por
  byte e listraria o campo); placar e menu em blocos.

## Controles

- Título: **A** jogadores (1/2), **Z** duração
  (curto/normal/longo), **2** som, **H** ajuda,
  **M**/ENTER começa no teclado; fogo do joystick 1
  começa no joystick. Não misture teclado e joystick
  (Q é o baixo do joystick 1, não tecla de jogo).
- Jogo (teclado): **1** passe longo, **2** passe curto,
  **3** corrida dentro, **4** corrida fora, **5** punt,
  **6** chute; na defesa, **1** blitz, **2** cobertura,
  **3** linha, **4** zona. **D** desiste, **:** pausa.
- Jogo (joystick 1): esquerda/direita escolhe a jogada ou
  defesa, fogo confirma; esquerda+direita pausa/volta.

Modo de jogo do MC-1000, IRQ própria de tick, teclado lido
direto da matriz pelo AY-3-8910 (registrador 7 reescrito a
cada varredura), desenho incremental sem flicker.

## Versões e builds

Três versões, cada uma com a fita principal (gaming,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS (com `.bin`/`.map` ao lado).

| Build | BSS_END |
|---|---|
| `strategy-football` (CG6 colorida) | $2BEB |
| `strategy-football-basic` | $2DC9 |
| `strategy-football-mono` (RG6 fiel, preto sobre branco) | $2CB1 |
| `strategy-football-mono-basic` | $2E8F |
| `strategy-football-sg6` (SG6 em blocos, tela toda) | $2E13 |
| `strategy-football-sg6-basic` | $2FF1 |

Todos com BSS_END < $4000 (cabem em 16 KB). `./build.sh`
recompila os seis com o z88dk `+mc1000` local do projeto
do Freeway e confere o limite.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`,
conferidos visualmente (mono preto sobre branco).

## Smoke

Smoke Z80 sem pokes (`tests/smoke_z80.py`, mesmo roteiro
nas três versões): **37/37** na CG6, **37/37** na RG6 e
**37/37** na SG6 — título e opções, ajuda, início no
teclado, passe/corrida resolvidos, punt trocando a posse,
defesas contra o computador, chute, relógio andando,
pausa, desistência, volta ao título, partida inteira curta
até o fim, início e escolha/confirmação no joystick,
pausa por esquerda+direita e AY sem violação de direção.

O smoke não prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid real são teste de Marcelo;
o SG6 não tem teste em hardware e o EMU1000 não renderiza
SG6.
