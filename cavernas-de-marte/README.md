# Cavernas de Marte — CCE MC-1000

Conversão homebrew do adventure brasileiro **Cavernas de Marte**
(Ciberne Software, 1985, Sinclair ZX81/TK) para o CCE MC-1000,
em implementação original: nenhuma ROM foi baixada e nenhum
código, texto, desenho ou som do original foi copiado. O mapa
de 12 salas, os textos em português, o parser, os desenhos em
blocos e os sons foram criados para o hardware do MC-1000 a
partir da descrição pública do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 05 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Ano 2185: sua nave pousou em Marte e as cavernas guardam o
**núcleo de energia** de uma civilização perdida. Desça (**B**)
e explore 12 salas — entrada, túnel, câmara de cristais, rio
subterrâneo, abismo, laboratório antigo, depósito, ninho da
criatura, templo, reator e o cofre — digitando comandos em
português no prompt. O **oxigênio** (120) cai a cada comando e
a cada movimento; a nave recarrega na superfície e há um
**cilindro** reserva no depósito. Salas escuras pedem a
**lanterna**. Um **guardião de metal** protege o núcleo (só o
**laser** do túnel derruba; sem arma, ele revida −20 de vida)
e um **morcego marciano gigante** bloqueia o templo e rouba
seu ar a cada turno no ninho. A porta do cofre abre com a
**chave verde** do rio. Vença voltando à superfície e digitando
**ESCAPAR** com o núcleo e pelo menos **2 dos 3 tesouros**
(cristal, ídolo e o baú do cofre); a bateria eterna do reator
vale pontos extras e a fruta do ninho recupera vida. Pontuação:
100 por tesouro, 200 pelo núcleo, 50 por criatura e pela
bateria, mais o oxigênio restante na fuga; recorde na tela de
título. Oxigênio ou vida a zero encerram a expedição.

Parser (verbo + objeto, artigos ignorados, prefixos aceitos —
PEGAR/PEGA, EXAMINAR/EXAMINA): **N S L O C B** ou
NORTE/SUL/LESTE/OESTE/CIMA/BAIXO e IR; **PEGAR, LARGAR,
EXAMINAR/OLHAR, INVENTARIO** (ou I), **USAR** (cilindro/fruta),
**COMER, ATACAR, ABRIR PORTA, AJUDA, ESPERAR, ESCAPAR/FUGIR**.
Cada sala é desenhada em blocos no painel superior, com
estalactites, cristais, rio, porta, criaturas, brilho dos
itens e as letras das saídas; o registro de texto rola abaixo.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `cavernas-de-marte.wav/.cas`, `cavernas-de-marte-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `cavernas-de-marte-mono.wav/.cas`, `cavernas-de-marte-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: o Cavernas de Marte é adventure de texto,
então a **fiel monocromática RG6** reproduz a leitura do ZX81,
com a caverna em blocos brancos sobre preto. A **paralela
colorida CG6** usa fundo azul, texto amarelo, paredes da
caverna em blocos vermelhos (solo marciano), cristais amarelos
e criaturas e rio verdes. SG6 não foi usado: no MC-1000 de
fábrica o A/S é **global** na porta `$80`, sem misturar texto
com blocos, e as letras de bloco do SG6 caberiam só umas 8
linhas por tela, pouco para um adventure; os blocos da caverna
vão em CG6. (Além disso, o EMU1000 só renderiza SG4.)

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de
novo.

As fitas foram geradas com `--fast` (para emulador); em hardware
real pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Adventure textual é jogo de **teclado** (sem joystick): **ENTER**
começa e confirma cada comando, **DEL** apaga a última letra.
Digite o comando no prompt `>` e aperte ENTER — por exemplo
`B`, `PEGAR LANTERNA`, `ATACAR GUARDIAO`, `ESCAPAR`. `AJUDA`
lista os verbos a qualquer momento.

## Construção e testes

Fonte único em `src/cavernas-de-marte.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz completa 8×6 lida direto pelo AY-3-8910 com reg7
reescrito a cada varredura, pontuação espelhada nas variáveis
do modo de jogo). `./build.sh` recompila as duas versões nas
duas fitas. Binários de 15,4–15,6 KB, BSS terminando em
`$3E0A`/`$3E21` (gaming) e `$3FE8`/`$3FFF` (BASIC) — cabe na
máquina de 16 KB nas duas fitas.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro digitado tecla a tecla nas duas versões): título
e porta de vídeo, 8 linhas da matriz varridas sem violação de
direção do AY, ENTER começa, descer e pegar lanterna, laser,
cristal e chave, laboratório com o guardião bloqueando o
núcleo, atacar com o laser e pegar o núcleo, cilindro de
oxigênio, morcego derrotado, ídolo, bateria, porta trancada e
aberta com a chave, tesouro do cofre, elevador à superfície e
**ESCAPAR com vitória** (769 pontos), recorde, recomeço, AJUDA,
comando inválido, INVENTARIO e morte por falta de oxigênio.
**37/37 verificações em cada versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado no aparelho — isso só o teste no
MAME4droid do Marcelo confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

Limites conhecidos: mapa fixo de 12 salas e 10 itens (o
original tinha um repertório próprio, não reproduzido); parser
de duas palavras, sem acentos (fonte 3×5 própria) e sem
sinônimos além dos listados; um jogador; sem salvar partida.
