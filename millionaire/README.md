# Millionaire — CCE MC-1000

Simulação de bolsa/negócios em implementação original para o
CCE MC-1000, sequência 20 do conjunto ZX 81 - MC 1000.
Não publicado no GitHub — entrega local apenas.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou nesta sessão (três falhas seguidas do serviço de
> busca, como já ocorrera na sequência 19), então a edição
> ZX81 do Millionaire e as regras reais dela **não foram
> confirmadas** — nada foi presumido pelo nome além do tema
> bolsa/negócios indicado na tarefa, e nenhum substituto pôde
> ser confirmado pela mesma razão. O que está implementado é
> uma simulação de bolsa original (regras abaixo), em código,
> textos, desenhos e sons 100% originais; nenhuma ROM foi
> baixada e nenhum código ou arte de qualquer original foi
> copiado. **Pendência antes de publicar:** confirmar a
> edição ZX81 e as regras dela; se diferirem, ajustar as
> regras ou trocar o título, declarando a troca.

## O jogo

Você começa com **10.000 créditos** e tem **60 dias** para
chegar a um **patrimônio líquido de 100.000** (caixa + ações
− dívida) — o "milionário" da sessão.

- **Seis empresas** (FERRO, BANCO, PETRO, TECNO, AGRO e
  OURO), cada uma com preço inicial e volatilidade próprios.
  Todo fechamento, cada preço anda aleatoriamente dentro da
  volatilidade da empresa.
- **O jornal da manhã** anuncia um fato de uma empresa —
  contrato novo, lucro recorde, exporta mais (alta de
  25–50% no fechamento) ou greve, prejuízo, fiscalização
  (queda de 20–40%) — somado ao passeio aleatório. Ler o
  jornal e posicionar-se antes de fechar o dia é o coração
  do jogo: comprar tudo na alta anunciada e vender no dia
  seguinte compõe rápido (o roteiro automático do smoke
  bate a meta entre os dias 10 e 15); ficar comprado numa
  queda anunciada, principalmente com dívida, quebra.
- **Corretagem de 1%** (mínimo 1) na compra e na venda.
- **Dividendos de 2%** do valor das ações a cada 10 dias.
- **Empréstimo bancário** de 5.000 por vez, até 20.000 de
  dívida, com **juros de 1% ao dia** sobre a dívida,
  descontados do caixa no fechamento. Pagar a dívida usa o
  caixa disponível.
- **Desdobramento 2:1** se um preço passar de 400 (preço
  cai pela metade, ações dobram). Preço mínimo 2.
- **Falência** se o patrimônio líquido zerar; **fim do
  prazo** ao fechar o 60º dia sem bater a meta. Recorde de
  patrimônio guardado entre partidas.

Adaptações declaradas: como a edição ZX81 não foi
confirmada, todas as regras acima são desta versão —
empresas, valores, jornal, meta e prazo são originais, sem
pretensão de reproduzir regras de um original específico.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `millionaire.wav/.cas`, `millionaire-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática RG6** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `millionaire-rg6.wav/.cas`, `millionaire-rg6-basic.wav/.cas` | `preview-rg6.png`, `preview-title-rg6.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `millionaire-sg6.wav/.cas`, `millionaire-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, tabela amarela, empresa selecionada e quedas em
vermelho, altas e gráfico em verde. A **RG6** é a fiel ao
ZX81, preto sobre branco, com o mesmo gráfico de 16 dias da
empresa selecionada. A **SG6** é a leitura em blocos sobre
fundo preto, com HUD e tabela em letras de bloco (8 linhas:
dia/patrimônio/caixa, jornal em "SOBE/CAI HOJE" e as seis
empresas); sem gráfico nem mensagens na tela do pregão, por
espaço.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título,
ajuda e HUD da versão SG6 vão em letras de bloco. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só,
então objetos vizinhos podem herdar a cor um do outro nas
células compartilhadas. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py millionaire-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassette); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `-Cz--fast` (timing rápido, para
emulador); em hardware real pode ser preciso regenerar sem
essa opção pelo `build.sh`.

## Controles

Jogo de teclado (entrada digitada, sem joystick):

- **ENTER** começa e confirma; **A** abre a ajuda (no título
  e no pregão).
- **1–6** escolhe a empresa; **C** compra, **V** vende —
  depois digite a quantidade e **ENTER** (**T** = tudo o
  que dá/o que tem, **DEL** apaga, **X** cancela).
- **N** fecha o dia (preços novos, juros, dividendos e
  jornal novo); **E** empréstimo de 5.000; **D** paga a
  dívida com o caixa; **Q** encerra a sessão.

## Construção e testes

Fonte único em `src/millionaire.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz completa lida direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura, patrimônio
espelhado nos registradores de placar do modo de jogo).
Sem soma de comparações booleanas em C (o sccz80
miscompila esse padrão).

Limite duro de 16 KB respeitado — BSS abaixo de `$4000` nas
seis fitas (conferido pelo `build.sh`):

- CG6: binário gaming de 14.182 bytes, BSS até `$3866`;
  `-basic` de 13.935 bytes, BSS até `$3A44`.
- RG6: gaming de 14.197 bytes, BSS até `$3875`;
  `-basic` de 13.950 bytes, BSS até `$3A53`.
- SG6: gaming de 12.758 bytes, BSS até `$32D6`;
  `-basic` de 12.511 bytes, BSS até `$34B4`.

Smoke tests em emulador Z80 genérico (sem BIOS), simulando
AY, porta `$80` e IRQ de 368 Hz, digitando na matriz — o
mesmo roteiro nas três versões, **24/24 verificações em
cada uma**:

```
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py millionaire /tmp/millionaire.ppm
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py millionaire-rg6 /tmp/millionaire-rg6.ppm
~/workspace/projects/mc1000-rom-analise/.venv/bin/python \
    tests/smoke_z80.py millionaire-sg6 /tmp/millionaire-sg6.ppm
```

O roteiro: título, ajuda e volta, pregão com caixa/dia
conferidos, compra digitada com DEL corrigindo a
quantidade, venda de tudo com T, empréstimo e pagamento,
ajuda durante o pregão voltando ao pregão; depois um
investidor automático lê o jornal da memória (empresa e
direção anunciadas) e joga a **sessão completa até a meta
de 100.000**; em seguida, empréstimo máximo com tudo nas
quedas anunciadas até a **falência**; Q encerra a sessão e
fechar 60 dias sem investir encerra pelo **prazo**. As
prévias PNG (título e pregão de cada versão) saem dos
próprios testes e foram conferidas visualmente.

Recompilar: `./build.sh` (usa o z88dk local do projeto do
Freeway, se existir; confere BSS < `$4000` nas seis fitas).

## Limites honestos

- **Edição ZX81 não confirmada** (busca pública
  indisponível na sessão): regras originais desta versão,
  pendência de confirmação/troca declarada no topo.
- A notícia do jornal sempre se confirma na direção
  anunciada (a magnitude varia); não há boato falso nem
  venda a descoberto.
- Na versão SG6, a tela do pregão não mostra mensagens nem
  o gráfico de 16 dias, e o jornal vira "SOBE/CAI HOJE".
- Carga por fita, cores exatas, ritmo e leitura de teclado
  ainda não foram testados no MAME4droid do Marcelo — se
  algo sair estranho, uma foto da tela resolve o
  diagnóstico.
