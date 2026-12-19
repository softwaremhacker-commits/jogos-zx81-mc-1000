# QS Defenda — CCE MC-1000

Conversão homebrew do clássico **QS Defenda** (Quicksilva,
ZX80/ZX81, 1981; nasceu *QS Defender* e foi renomeado) para o
CCE MC-1000, em implementação original a partir das descrições
públicas do jogo: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Naves, superfície e sons
foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 08 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## Regras confirmadas nas descrições públicas

Antes de converter, as regras foram conferidas em descrições
públicas (MobyGames, análise detalhada do jogo no site
fruitcake.plus.com e anúncio de época da Quicksilva). Elas
divergem do *Defender* de arcade — e de uma página recente que
atribui ao QS Defenda radar e resgate de humanoides: as três
fontes acima concordam que **não há radar, não há humanoides
para resgatar e não há volta de rumo**. Esta conversão segue
essa descrição:

- Tiro lateral com **rolagem constante num sentido só**, sobre a
  **superfície planetária em movimento**. O defensor sobe, desce,
  atira e usa o **thrust** para acelerar o avanço; sem thrust a
  rolagem segue na velocidade base, nunca para nem inverte.
- **Um único tipo de alienígena**, em **ondas** cada vez mais
  cheias, até **oito na tela** ao mesmo tempo. **100 pontos** por
  alienígena abatido.
- Até **seis mísseis do defensor** e **quatro mísseis
  alienígenas** na tela; **míssil do jogador não destrói míssil
  alienígena** (eles se cruzam).
- **Nove naves**. Ao ser atingido, a tela apaga por uns segundos
  e o jogo recomeça com a tela limpa e uma nave a menos, na mesma
  onda e com o mesmo placar. Perdidas as nove, a partida acaba
  (no original voltava-se ao BASIC; aqui volta ao título).
- Placar e contagem de naves na tela, como no anúncio de época.

Adaptações declaradas (limite duro de 16 KB): a cota de cada
onda é de 8 + 2 por onda acima da primeira, com no máximo
2 + onda alienígenas simultâneos (teto de 8, atingido na onda
6); alienígena que escapa pela esquerda reentra pela direita,
para a onda só limpar abatendo a cota; bater na superfície
também derruba a nave; sem seleção de dificuldade, como no
clássico. Um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `qs-defenda.wav/.cas`, `qs-defenda-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `qs-defenda-sg6.wav/.cas`, `qs-defenda-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `qs-defenda-mono.wav/.cas`, `qs-defenda-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu azul,
superfície verde com crista amarela, defensor amarelo,
alienígenas e mísseis deles vermelhos. A **SG6** é a leitura em
blocos sobre fundo preto, no espírito dos blocos do ZX81 já
coloridos. A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com os mesmos desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos** (a mistura é fiação CoCo/Dragon). Por isso
placar e mensagens da versão SG6 vão em letras de bloco, sem troca
de porta no meio do quadro. Cada célula de caractere do SG6 (2×3
blocos) tem uma cor só. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py qs-defenda-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela
fica parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware real
pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do
joystick 1).

- Teclado: **Q** sobe, **A** desce, **P** thrust (segurar
  acelera o avanço), **M/espaço** míssil.
- Joystick 1: cima/baixo, **direita** é o thrust, fogo dispara
  o míssil.

## Construção e testes

Fonte único em `src/qs-defenda.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz, matriz
lida direto pelo AY-3-8910, desenho incremental — entidades apagam
com o céu e só a faixa da superfície redesenha a cada quadro,
pois ela rola). `./build.sh` recompila as três versões nas duas
fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS < `$4000`):
CG6 gaming 11117 bytes / `$2C6D`, CG6 BASIC 10870 / `$2E4B`;
mono gaming 11113 / `$2C69`, mono BASIC 10866 / `$2E47`;
SG6 gaming 11092 / `$2C54`, SG6 BASIC 10845 / `$2E32`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado (M) e por
fogo (joystick), rolagem constante sem thrust, Q/A sobe/desce,
thrust acelerando e voltando à base ao soltar, míssil disparando
e abatendo (+100) com teto de 6, alienígena atirando com teto de
4, míssil cruzando míssil sem destruir, escapado reentrando,
onda cheia com 8 na tela, onda limpa subindo, morte apagando a
tela e recomeçando com uma nave a menos, colisão com a
superfície, game over e recomeço, joystick cima/baixo/thrust/
fogo. **34/34 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.
