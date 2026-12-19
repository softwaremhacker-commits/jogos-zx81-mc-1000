# Alien Dropout — CCE MC-1000

Conversão homebrew do clássico **Alien-Dropout** (Silversoft,
ZX81 16K, 1982, de Andy Glaister) para o CCE MC-1000, em
implementação original a partir das descrições públicas do
jogo: nenhuma ROM foi baixada e nenhum código, desenho ou som
do original foi copiado. Mariposas, canhão e sons foram criados
para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 09 do conjunto ZX 81 - MC 1000, no lugar do Orbiter
— que é do ZX Spectrum 16K, não do ZX81, e foi movido para
`extras/orbiter-spectrum/` como extra fora do placar ZX81.
Não publicado no GitHub.

## Regras confirmadas nas descrições públicas

Antes de converter, as regras foram conferidas em descrições
públicas (lista de jogos do ZX81, arquivo Sinclair Library,
página do autor Andy Glaister, anúncios de época da Silversoft
na Your Computer/Popular Computing Weekly e descrições do
jogo): Alien-Dropout é ZX81 16K (1982), clone do arcade
*Astro Invader*/*Zygon*:

- A Terra é ameaçada por **mariposas assassinas**. No centro da
  tela fica uma **mariposa gigante** e, de cada lado dela,
  **cinco colunas** (dez "caixas" no total).
- As mariposas pequenas **entram uma a uma** e se acomodam nas
  colunas, em sequência. O jogador deve **atirar nas mariposas
  dentro das caixas antes que elas encham**.
- Quando uma coluna enche, as mariposas dela são soltas e
  **descem sem parar** sobre o canhão laser do jogador,
  **explodindo ao bater no chão**.
- A gigante solta **bombas** e é normalmente **indestrutível**;
  ao abater **200 mariposas pequenas**, ela é **solta** e pode
  ser morta. Destruída, começa uma **nova fase** com mariposas
  mais poderosas.
- **Nível de habilidade de 1 a 6** à escolha do jogador.

Adaptações declaradas (limite duro de 16 KB; valores não
confirmados nas descrições): 6 mariposas por coluna; 10 pontos
por mariposa na caixa ou entrando, 25 pela mergulhadora, 50
por acerto na gigante solta e 1.000 por matá-la (5 acertos);
3 canhões e um extra a cada 5.000 pontos; mergulhadora que
explode no chão junto ao canhão também o destrói; ao morrer,
caixas, placar e contagem dos 200 ficam; o nível 1–6 é
escolhido no título com O/P e acelera entradas, descidas e
bombas, somando-se à fase. Um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `alien-dropout.wav/.cas`, `alien-dropout-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `alien-dropout-sg6.wav/.cas`, `alien-dropout-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `alien-dropout-mono.wav/.cas`, `alien-dropout-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu azul,
mariposas verdes e amarelas nas caixas, mergulhadoras e
gigante vermelhas, canhão amarelo. A **SG6** é a leitura em
blocos sobre fundo preto. A **monocromática RG6** é a fiel,
preto sobre branco, com os mesmos desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso placar e mensagens da versão SG6 vão em
letras de bloco, sem troca de porta no meio do quadro. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só. O
**EMU1000 não renderiza SG6**: a versão foi testada em harness
próprio que decodifica o SG6
(`tests/smoke_z80.py alien-dropout-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie
a máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes de
tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção pelo
`build.sh`.

## Controles

No título, **O/P** escolhe o nível de habilidade (1–6). Quem
começa escolhe o modo: **M** = teclado, **fogo** = joystick
(não misture no meio do jogo).

- Teclado: **O** esquerda, **P** direita, **M** ou **espaço**
  laser.
- Joystick 1: esquerda/direita, fogo laser.

## Construção e testes

Fonte único em `src/alien-dropout.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, desenho
incremental; caixas e gigante na caixa são estáticos e só
redesenham quando mudam, para o SG6 acompanhar o quadro).
`./build.sh` recompila as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com
BSS < `$4000`): CG6 gaming 13981 bytes / `$379D`, CG6 BASIC
13734 / `$397B`; mono gaming 13989 / `$37A5`, mono BASIC
13742 / `$3983`; SG6 gaming 14042 / `$37DA`, SG6 BASIC
13795 / `$39B8`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título e escolha do nível
1–6 com O/P, início por teclado (M) e por fogo (joystick),
O/P move o canhão com limites, laser abate mariposa na caixa
(+10) e entrando, mariposa entra e se acomoda na caixa,
coluna cheia (6) solta as mariposas que descem e explodem no
chão, mergulhadora abatida (+25), gigante indestrutível na
caixa soltando bombas, 200 abates soltam a gigante e matá-la
abre a fase 2 com a contagem zerada, morte pela bomba mantendo
caixas e placar, game over e recomeço, joystick
esquerda/direita/fogo. **36/36 verificações em cada versão**
(CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se o
driver do MAME renderiza o modo). Se algo sair errado, uma
foto da tela ajuda a diagnosticar.
