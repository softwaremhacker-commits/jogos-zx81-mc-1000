# Golf — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Golf** do Sinclair ZX81 (1981,
também vendido como *Fun Golf*, R&R Software): golfe visto
de cima, com o buraco inteiro na tela — fairway, green,
rough, árvores, água e bunkers — para **1 ou 2 jogadores**
alternando as tacadas, em rodada de **9 ou 18 buracos**.
Não há escolha de tacos: cada tacada pede a **direção pelo
relógio** (0 a 12, com decimal; 12 para cima, 3 para a
direita, 6 para baixo, 9 para a esquerda) e a **força de
0 a 100**. No rough a bola não vai tão longe e, no green,
o putt usa o mesmo procedimento. Nenhuma ROM foi baixada
e nenhum código, desenho ou som do original foi copiado;
campo, penalidades e sons foram criados para o hardware
do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 14 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Campo de **30×36 células** gerado a cada buraco (a semente
vem do relógio do jogo, então a rodada muda a cada
partida): saída embaixo, green com bandeira em cima,
fairway com uma curva, lago, dois bunkers e árvores no
mato. Par 3, 4 ou 5 conforme o buraco, com a distância em
jardas no HUD. A seta pontilhada mostra a direção
escolhida a partir da bola da vez (J1 vermelha, J2
amarela na CG6). Entre buracos e no fim, tela de placar
com tacadas, totais, par acumulado e vencedor (ou empate).
O placar do modo de jogo espelha os totais dos dois
jogadores.

Regras desta conversão, declaradas onde as descrições
públicas não detalham:

- A direção aceita **centésimos** (`11.73`), refinamento
  do decimal que o manual do original já permitia; a
  força é inteira, de 0 a 100, e **força 0 é swing de
  treino** (não conta tacada), como no original.
- O alcance máximo da tacada é proporcional ao tamanho do
  buraco (força 100 da saída passa um pouco do green),
  como no manual do *Fun Golf*. Do **mato** o alcance cai
  para 60%, da **areia** para 40%, debaixo de **árvore**
  para 50%; no **green** o putt tem alcance próprio de
  10 células.
- **Água** e **fora do campo**: +1 de penalidade e a bola
  volta ao ponto da tacada. Árvore no trecho de rolagem
  para a bola. A bola emboca se terminar a menos de
  1 célula do buraco ou passar por cima dele já rolando
  devagar. Teto de **12 tacadas** por buraco.
- Quem emboca espera; o outro continua até embocar ou
  atingir o teto. Não há vento nem escolha de tacos,
  como no original.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `golf-zx81.wav/.cas`, `golf-zx81-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `golf-zx81-mono.wav/.cas`, `golf-zx81-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `golf-zx81-sg6.wav/.cas`, `golf-zx81-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — pista
verde, mato verde/azul xadrez, green amarelo, areia
vermelha/amarela, água azul, árvores com copa vermelha.
A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com os terrenos distinguidos por textura (pontos
no mato, xadrez na areia, listras na água, copa cheia nas
árvores). A **SG6** é o campo em blocos sobre fundo preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso placar e
mensagens da versão SG6 vão em letras de bloco. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só,
então células vizinhas podem herdar a cor uma da outra
nas células compartilhadas. O **EMU1000 não renderiza
SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py golf-zx81-sg6`) e
ainda não foi conferida no MAME4droid nem em hardware
real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **1** = 1 jogador/9 buracos, **2** = 2
jogadores/9, **3** = 1 jogador/18, **4** = 2 jogadores/18,
**H** = ajuda, **fogo** do joystick = 1 jogador/9 no modo
joystick. Quem abre pelo fogo joga de joystick (não
misture as direções no meio da tacada).

Na tacada, primeiro a direção, depois a força:

- Digite a direção pelo relógio com decimal se quiser
  (`3`, `11.5`, `11.73`) e aperte **ENTER** (ou espaço).
  Depois digite a força (`0` a `100`) e **ENTER** para
  tacar. **DEL** limpa o que foi digitado.
- Sem digitar: **O/P** giram a direção de 0,10 em 0,10,
  **Q/A** de 1 em 1; na força, **O/P** ajustam de 1 em 1
  e **Q/A** de 5 em 5. No joystick, esquerda/direita e
  cima/baixo fazem o mesmo e o **fogo** confirma cada
  etapa (no modo joystick os dígitos não entram, para não
  colidir com as direções).
- **H** abre a ajuda sem perder o buraco (**M**/fogo
  volta); **T** abandona a rodada e volta ao título.
  Entre buracos, **ENTER**/espaço/fogo abre o próximo; no
  fim da rodada, **1–4** começam outra e **0** volta ao
  título.

## Construção e testes

Fonte único em `src/golf-zx81.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910, desenho
incremental; o campo fica empacotado a 3 bits por célula).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15539 bytes / `$3DB3`, CG6 BASIC
15292 / `$3F91`; mono gaming 15576 / `$3DD8`, mono BASIC
15329 / `$3FB6`; SG6 gaming 15484 / `$3D7C`, SG6 BASIC
15237 / `$3F5A`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões), digitando direção e força
de verdade na matriz: título, ajuda e volta, rodada de
2 jogadores e 9 buracos completa — swing de treino com
força 0, J1 na água com penalidade e devolução da bola,
J2 no mato e na areia com o alcance encurtado conferido,
putt no green com alcance próprio, os dois embocando
buraco a buraco até o placar final com vencedor e placar
espelhado —, novo jogo de 1 jogador e 18 buracos, volta
ao título e joystick (fogo abre, direções ajustam direção
e força, fogo confirma e dispara). O jogador automático lê
bola, buraco e alcance da memória e digita como um jogador
humano. **46/46 verificações em cada versão** (CG6, mono
RG6 e SG6). As prévias saem do framebuffer desse teste.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/golf-zx81.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `golf-zx81.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3DB3`).
- `golf-zx81-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3F91`).
- `golf-zx81-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3DD8`).
- `golf-zx81-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3FB6`).
- `golf-zx81-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3D7C`).
- `golf-zx81-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3F5A`).
- `golf-zx81*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do campo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem, da
  fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.
