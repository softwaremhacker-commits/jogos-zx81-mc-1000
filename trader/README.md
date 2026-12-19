# Trader — MC-1000

Conversão homebrew do clássico do Sinclair ZX81 **Trader**
(Pixel Productions, comercializado pela Quicksilva, 1982,
16K), recriada do zero em C para o **CCE MC-1000** (z88dk,
alvo `+mc1000`), a partir das descrições públicas do jogo.
Nenhuma ROM foi baixada e nenhum código, texto, desenho ou
som do original foi copiado: regras numéricas, textos em
português, desenhos e sons são originais, feitos para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 08 do conjunto **ZX 81 - MC 1000** (repositório
principal único `zx-81-mc-1000`). Não publicado ainda —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Nas resenhas da época (Sinclair User, Personal Computer
News, Computer & Video Games, reunidas no Spectrum
Computing e no Sinclair Library), **Trader** é uma aventura
gráfica em **três partes** de 16K: Trentor, mercador
espacial, começa no porto de **Epsilon** com **1.000
créditos**, precisa comprar um tanque de combustível (60
unidades bastam para o próximo pouso) e investir o resto
em mercadorias — **petroquímico, munch** (comida em
variedades doce e salgada), **sintomunch** (barato e
nutritivo, mas intragável), **boosterspice** (narcótico de
mercado negro, de efeitos imprevisíveis), **ouro** e
**combustível bruto** — para viajar entre as **seis luas
de Meridien** comprando e vendendo a **preços gerados
aleatoriamente**, com um encontro diferente em cada lua:
os Psions de **Psi** humilham o mercador com perguntas, em
**Beta** é preciso lutar contra a gravidade na
aproximação, em **Alpha** calcular o ângulo de chegada e
em **Gamma** fugir da radiação altíssima. O petroquímico é
matéria-prima do Plasitron fabricado em Alpha, e o
combustível bruto é o minério radioativo da superfície de
Gamma. A rota era fixa, sem escolha de destino, e o
objetivo era **voltar a Epsilon com mais créditos do que
começou**; ao fim da viagem única, a pontuação era o
dinheiro ganho.

## Esta versão (adaptações declaradas)

Programa único, em vez das três partes, com a mesma
premissa e as mesmas mercadorias, luas e encontros:

- Começa em **Epsilon com 1.000 créditos e o tanque
  vazio**: compre combustível e carga antes de partir.
- **Destino livre** entre as seis luas (Epsilon, Psi,
  Alpha, Beta, Gamma e Delta — o nome da sexta lua não
  aparece nas resenhas consultadas; Delta é o nome adotado
  aqui), dispostas em anel: a viagem consome 25, 35 ou 45
  unidades de combustível conforme a distância. Tanque de
  90, porão de 50 unidades.
- **Preços variáveis**: cada lua vende barato o que produz
  e compra caro o que não tem (a tela mostra as dicas
  "compra bem" e "vende barato", e o sinal −/+ marca preço
  abaixo/acima do normal da lua). A cada chegada os preços
  variam ±25%, e negociar em quantidade mexe no preço
  local (saturação: comprar muito encarece, vender muito
  barateia).
- **Meta de fortuna**: voltar a **Epsilon com 10.000
  créditos** (carga no porão não conta) em até **60 dias**
  — cada viagem consome um dia. É alcançável em poucas
  rotas boas (o roteiro automático do smoke vence em 6–7
  viagens) e folgado para explorar.
- **Falência**: créditos negativos, ou ficar sem carga e
  sem créditos para comprar o combustível mínimo de saída.
  Taxa de porto de 15 créditos por chegada (Delta não
  cobra).
- **Encontros na primeira visita** a cada lua, como no
  roteiro único do original: quiz de aritmética dos Psions
  em **Psi** (acerto +40, erro −50), pouso contra a
  gravidade em **Beta** (aperte ENTER com o marcador na
  faixa segura; fora dela, reparo e carga perdida),
  cálculo do ângulo de aproximação em **Alpha** (exato
  +30, longe multa), **radiação em Gamma** estragando
  parte da comida do porão a cada chegada, e a **alfândega
  de Epsilon** confiscando boosterspice (ilegal no porto
  principal) com multa de 100.
- Recorde de créditos guardado entre partidas.

## Controles (teclado, entrada digitada)

- **ENTER** começa e confirma; **1–7** escolhe a
  mercadoria na tabela; **C** compra, **V** vende, **F**
  compra combustível do tanque — depois digite a
  quantidade e **ENTER** (**T** = tudo, **DEL** apaga,
  **X** cancela).
- **P** parte: **1–6** escolhe a lua de destino, **X**
  volta. **A** abre a ajuda.
- Nos encontros, digite a resposta e **ENTER**; no pouso
  de Beta, **ENTER** na hora certa.

## Variantes de vídeo

### CG6 colorida (principal)

128×192, 4 cores (CSS=0: verde/amarelo/azul/vermelho),
porta `0x80 = 0x98`. Fundo azul, texto amarelo, lua de
cada porto em cor própria, linha selecionada em vermelho.

Fitas: `trader-cg6.wav`/`.cas` (TLOAD) e
`trader-cg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-cg6.png` (= `preview.png`) e
`preview-title-cg6.png` (= `preview-title.png`).

### Fiel — RG6/HGR monocromática

256×192, 2 cores, porta `0x80 = 0x9E` (CSS=1: branco
sobre preto), coordenadas lógicas 128×192 com cada pixel
lógico valendo 2 px RG6. Combina com o ZX81 preto e
branco: tabela, lua e nave em branco sobre preto.

Fitas: `trader-rg6.wav`/`.cas` (TLOAD) e
`trader-rg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-rg6.png` e `preview-title-rg6.png`.

**SG6 não foi usado**: é um jogo de tabelas e texto
digitado; blocos semigráficos dariam só 8 linhas de letras
grandes, pouco para preços, porão, mensagens e menus na
mesma tela.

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

Mesmo padrão das sequências 01–07:

- **Modo de jogo do MC-1000**: fita principal
  `-subtype=gaming` (TLOAD, origem `0x0100`, entrada
  `0x0200`), página de variáveis `0x0100`–`0x01FF`
  reinicializada na partida, créditos espelhados em
  `MC_SCOREA`/`MC_SCOREB`, IRQ da ROM **não** encadeada.
- **IRQ própria de 368 Hz** só contando ticks; quadro de
  ~30 fps. O marcador do pouso de Beta se move por quadro
  com redesenho incremental da faixa.
- **Matriz completa do teclado direto pelo AY-3-8910**,
  reg7 reescrito a cada varredura (letras, dígitos, ENTER
  e DEL digitados de verdade). Sem joystick: é jogo de
  teclado.
- **Desenho**: `rect` e caractere da fonte 3×5 em
  assembly escrevendo direto na VRAM; redesenhos parciais
  (linha selecionada, caixa de quantidade, resposta) para
  nenhuma tecla se perder entre quadros.
- **Limite duro de 16 KB respeitado**: binários gaming de
  15.623 bytes (CG6) e 15.648 bytes (RG6); `-basic` de
  15.376 e 15.401 bytes. BSS até `0x3E07` (CG6 gaming),
  `0x3E20` (RG6 gaming), `0x3FE5`/`0x3FFE` (basic) — tudo
  abaixo de `0x4000`, cabe na RAM de 16 KB.

## Testes

Smoke tests em emulador Z80 genérico (sem BIOS), simulando
AY, porta `0x80`, IRQ de 368 Hz e digitando na matriz:

- CG6 colorida: **25/25 verificações** —
  `python3 tests/smoke_z80.py trader-cg6 /tmp/trader-cg6.ppm`
- Fiel RG6: **25/25 verificações** —
  `python3 tests/smoke_z80.py trader-rg6 /tmp/trader-rg6.ppm`

O roteiro, igual nas duas versões: título, ajuda,
combustível com DEL corrigindo a quantidade, compra
cancelada com X, comprar e vender; depois um mercador
automático lê preços, porão e créditos da memória e
negocia viagem após viagem — resolvendo o quiz de Psi e o
ângulo de Alpha digitando as respostas — **até voltar a
Epsilon com 10.000+ créditos (fortuna)**; em seguida, novo
jogo viajando vazio entre Epsilon e Psi, pagando
combustível, taxa e a multa do quiz errado de propósito,
**até a falência**; e um terceiro jogo com o pouso de Beta
na faixa segura, Gamma, Delta sem taxa, compra de
boosterspice e confisco na alfândega de Epsilon. As
prévias PNG saem dos próprios testes.

Recompilar: `./build.sh` (usa o z88dk local do projeto do
Freeway, se existir; confere BSS < `$4000` nas quatro
fitas).

## Limites honestos (cortes de escopo declarados)

- **Sem as três partes nem a história do livreto**: os
  encontros viraram os cinco eventos descritos acima, na
  primeira visita a cada lua; não há os alienígenas
  colecionadores de estátuas, os bichos de estimação dos
  Psions nem as telas gráficas animadas do original.
- A rota é livre e a partida, repetível com meta de
  10.000 créditos em 60 dias, em vez da viagem única
  roteirizada com pontuação final do original.
- As fitas foram geradas com `-Cz--fast` (timing rápido,
  para emulador). Para hardware real, recompilar sem esse
  flag.
- Carga por fita, cores exatas, ritmo e leitura de teclado
  ainda não foram testados no MAME4droid do Marcelo — se
  algo sair estranho, uma foto da tela resolve o
  diagnóstico.
