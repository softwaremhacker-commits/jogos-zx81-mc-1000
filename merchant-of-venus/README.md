# Merchant of Venus — MC-1000

Conversão homebrew do clássico do Sinclair ZX81 **Merchant
of Venus** (Crystal Computing, 1982, 16K), recriada do zero
em C para o **CCE MC-1000** (z88dk, alvo `+mc1000`), a
partir das descrições públicas do jogo. Nenhuma ROM foi
baixada e nenhum código, texto, desenho ou som do original
foi copiado: regras numéricas, textos em português,
desenhos e sons são originais, feitos para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 12 do conjunto **ZX 81 - MC 1000** (repositório
principal único `zx-81-mc-1000`). Não publicado ainda —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Confirmado como jogo de ZX81 16K da Crystal Computing
(1982) na resenha da época da Sinclair User
(https://sinclairuser.com/015/softwre.htm) e na
softografia da Crystal Computing/Design Design
(https://en.wikipedia.org/wiki/Design_Design). Na resenha,
o jogador é contratado por uma corporação para tornar
lucrativo o programa de investimento na reconstrução da
economia de Vênus: decide de sua nave cargueira
(Hi-liner), voando ao redor do planeta, onde investir o
dinheiro do contrato, escolhe qual nave quer e negocia
**máquinas, robôs ou combustível** — o que importa é o
lucro. Outras descrições resumem o mesmo núcleo: comprar
naves, voar entre portos comprando e vendendo mercadorias,
com risco de perder a nave na atracação/pouso.

## Esta versão (adaptações declaradas)

- **Seis portos de Vênus** em anel — Capital, Planalto
  (minas), Cratera (fábricas), Vale (poços de
  combustível), Litoral (suprimentos) e Orbital (robôs) —
  cada um vendendo barato o que produz e comprando caro o
  que não tem (dicas "compra bem"/"vende barato" na tela,
  sinal −/+ para preço abaixo/acima do normal do porto).
- **Cinco mercadorias**: as três das descrições
  (máquinas, robôs, combustível de carga) mais minério e
  suprimentos. Preços variam ±25% a cada chegada, com
  notícias de alta/queda (preço ×2 ou ÷2) e saturação:
  negociar em quantidade mexe no preço local.
- **Contrato**: começa na Capital com **2.000 créditos**,
  40 de combustível e a Hi-liner. **Meta: patrimônio
  (créditos + investimentos) de 20.000 ao voltar à
  Capital em até 50 dias** — cada viagem consome um dia.
  O roteiro automático do smoke vence em 7–8 viagens.
- **Três naves no estaleiro (N)**: Leve (porão 30, tanque
  60, valor 600), Hi-liner (50/90, 1.500) e Pesado
  (85/130, 3.200); troca paga/recebe a diferença e nave
  maior consome mais por viagem (+0/+5/+10).
- **Investimento (I/R)**: invista créditos em qualquer
  porto; a cada viagem eles rendem dividendos de ~10–15%
  do total investido. **R** retira o investimento do
  porto atual de volta ao caixa.
- **Atracação a cada chegada**: aperte ENTER com o
  marcador na faixa segura — bônus de 20; fora dela,
  reparo de 80 e perda de parte da carga (o risco de
  atracação das descrições, sem perder a nave de vez).
- Taxa de porto de 15 créditos por chegada. **Falência**:
  créditos negativos, ou encalhado sem carga e sem
  créditos para o combustível mínimo de saída. Recorde de
  patrimônio guardado entre partidas.

## Controles (teclado, entrada digitada)

- **ENTER** começa e confirma; **1–5** escolhe a
  mercadoria; **C** compra, **V** vende, **F** compra
  combustível do tanque, **I** investe — depois digite a
  quantidade e **ENTER** (**T** = tudo, **DEL** apaga,
  **X** cancela).
- **P** parte: **1–6** escolhe o porto de destino, **X**
  volta. **N** estaleiro (**1–3** troca de nave), **R**
  retira investimento, **A** ajuda.
- Na atracação, **ENTER** com o marcador na faixa segura.

## Variantes de vídeo

### CG6 colorida (principal)

128×192, 4 cores (CSS=0: verde/amarelo/azul/vermelho),
porta `0x80 = 0x98`. Fundo azul, texto amarelo, planeta
em cor própria por porto, linha selecionada em vermelho.

Fitas: `merchant-of-venus-cg6.wav`/`.cas` (TLOAD) e
`merchant-of-venus-cg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-cg6.png` (= `preview.png`) e
`preview-title-cg6.png` (= `preview-title.png`).

### Fiel — RG6/HGR monocromática

256×192, 2 cores, porta `0x80 = 0x9E` (CSS=1: branco
sobre preto), coordenadas lógicas 128×192 com cada pixel
lógico valendo 2 px RG6. Combina com o ZX81 preto e
branco: tabela, planeta e nave em branco sobre preto.

Fitas: `merchant-of-venus-rg6.wav`/`.cas` (TLOAD) e
`merchant-of-venus-rg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-rg6.png` e `preview-title-rg6.png`.

**SG6 não foi usado** (inviável aqui): é um jogo de
tabelas e texto digitado; blocos semigráficos dariam só
8 linhas de letras grandes, pouco para preços, porão,
investimentos e menus na mesma tela. No MC-1000 o A/S é
global na porta `$80`.

## Como carregar (MAME4droid)

1. Copie o `.wav` escolhido para a pasta `roms`, ao lado do
   `mc1000.zip` (nomes em minúsculas, sem sufixo `(1)`).
2. Inicie a máquina vazia até o prompt do BASIC.
3. Abra o menu da máquina em execução (START+COIN), monte e
   rebobine a fita em Gerenciador de Arquivos → Cassette.
4. Digite `TLOAD`, depois aperte Play em Controle da Fita e
   aguarde. A tela parada depois do `TLOAD`, antes do Play,
   é o esperado: a máquina está escutando a fita.
5. Reserva: monte o `.wav` `-basic`, digite `LOAD`, aperte
   Play, depois digite `RUN`. Rebobine antes de qualquer
   nova tentativa.

## Motor

Mesmo padrão das sequências 01–11:

- **Modo de jogo do MC-1000**: fita principal
  `-subtype=gaming` (TLOAD, origem `0x0100`, entrada
  `0x0200`), página de variáveis `0x0100`–`0x01FF`
  reinicializada na partida, créditos espelhados em
  `MC_SCOREA`/`MC_SCOREB`, IRQ da ROM **não** encadeada.
- **IRQ própria de 368 Hz** só contando ticks; quadro de
  ~30 fps. O marcador da atracação se move por quadro com
  redesenho incremental da faixa.
- **Matriz completa do teclado direto pelo AY-3-8910**,
  reg7 reescrito a cada varredura (letras, dígitos, ENTER
  e DEL digitados de verdade). Sem joystick: é jogo de
  teclado.
- **Desenho**: `rect` e caractere da fonte 3×5 em
  assembly escrevendo direto na VRAM; redesenhos parciais
  (linha selecionada, caixa de quantidade) para nenhuma
  tecla se perder entre quadros.
- Sem soma de comparações booleanas no fonte.
- **Limite duro de 16 KB respeitado**: binários gaming de
  15.441 bytes (CG6) e 15.466 bytes (RG6); `-basic` de
  15.194 e 15.219 bytes. BSS até `0x3D51` (CG6 gaming),
  `0x3F2F` (CG6 basic), `0x3D6A` (RG6 gaming) e `0x3F48`
  (RG6 basic) — tudo abaixo de `0x4000`, cabe na RAM de
  16 KB.

## Testes

Smoke tests em emulador Z80 genérico (sem BIOS), simulando
AY, porta `0x80`, IRQ de 368 Hz e digitando na matriz:

- CG6 colorida: **27/27 verificações** —
  `python3 tests/smoke_z80.py merchant-of-venus-cg6 /tmp/mov-cg6.ppm`
- Fiel RG6: **27/27 verificações** —
  `python3 tests/smoke_z80.py merchant-of-venus-rg6 /tmp/mov-rg6.ppm`

O roteiro, igual nas duas versões: título, ajuda,
combustível com DEL corrigindo a quantidade, compra
cancelada com X, comprar e vender máquinas, investir 300
e retirar, estaleiro (descer para a Leve com reembolso e
voltar à Hi-liner); depois um mercador automático lê
preços, porão e créditos da memória e negocia viagem após
viagem — atracando na faixa segura a cada chegada —
**até voltar à Capital com patrimônio de 20.000+
(vitória digitada, 7–8 viagens)**; em seguida, novo jogo
viajando vazio entre Capital e Planalto **até a
falência**; e um terceiro jogo investindo 500, viajando
ao Vale para receber **dividendos**, voltando e retirando
o investimento. As prévias PNG saem dos próprios testes.

Recompilar: `./build.sh` (usa o z88dk local do projeto do
Freeway, se existir; confere BSS < `$4000` nas quatro
fitas).

## Limites honestos (cortes de escopo declarados)

- Os portos, preços, naves além da Hi-liner, dividendos e
  a meta de 20.000 em 50 dias são desenho desta conversão
  a partir das descrições públicas; não reproduzem tabelas
  nem telas do original, que não foram consultadas.
- A atracação cobra reparo e carga, sem a perda total da
  nave citada em algumas descrições.
- As fitas foram geradas com `-Cz--fast` (timing rápido,
  para emulador). Para hardware real, recompilar sem esse
  flag.
- Carga por fita, cores exatas, ritmo e leitura de teclado
  ainda não foram testados no MAME4droid do Marcelo — se
  algo sair estranho, uma foto da tela resolve o
  diagnóstico.
