# Stock Market — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 67 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Fortnite**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Fortnite é o jogo da Epic Games (2017), sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido: **Stock Market** (ZX81 1K, anunciado em *Sinclair Programs*, maio/1983 — "Buy and sell your way to millions!"). A descrição pública da edição Timex/Sinclair detalha o núcleo recriado aqui: comprar e vender ações de oito empresas fictícias, administrar um empréstimo bancário e acumular $50.000 sem dívida, com preços semanais por tendência de mercado e momento da semana anterior, histórico de seis semanas com gráfico e falência se a dívida sair do controle. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessas descrições.

## Como jogar

- Você começa com **caixa de $10.000** e **dívida de $5.000** (líquido de $5.000). A tabela mostra as 8 empresas fictícias (ALFA, BETA, GAMA, DELT, ECHO, FOXT, GOLF, HOTE) com preço, variação da semana, quantas ações você tem e o mini-gráfico das últimas 6 semanas.
- **Compre** ações em lotes de 1, 10, 25, 50 ou 100 e **venda** quando o preço subir. Os preços mudam a cada semana com tendência geral do mercado e momento (quem subiu tende a seguir subindo um pouco) — o histórico de 6 semanas ajuda a ler a tendência.
- **Empreste** de $1.000 em $1.000 (dívida máxima de $20.000) para alavancar as compras, mas a dívida paga **2% de juros por semana** e, se passar de $25.000, o banco decreta **falência**. **Pague a dívida** com o caixa quando quiser.
- **Meta:** líquido (caixa + ações − dívida) na meta **e dívida zero** antes do prazo. Níveis (tecla **D** no título): 1 = $25.000 em 52 semanas; 2 = $50.000 em 52; 3 = $50.000 em 36; 4 = $50.000 em 24. No título, **H** abre a ajuda.
- Adaptações declaradas: caixa/dívida iniciais, juros de 2%, limites de empréstimo/falência, níveis de prazo/meta, lotes, nomes das empresas e controles são desta conversão; o núcleo confirmado é o das 8 empresas, empréstimo, meta sem dívida, preços semanais com tendência/momento e histórico de 6 semanas.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **7**/**6** escolhem a empresa (descendo além da última chega-se à linha de ação), **5**/**8** mudam o lote (na linha de ação, mudam a ação: COMPRA, VENDE, PAGA DIVIDA, EMPRESTA, AVANCA SEMANA), **M** executa a ação escolhida. Atalhos diretos: **C** compra, **V** vende, **B** paga a dívida, **E** empresta $1.000, **A** avança a semana, **X** volta ao título.
- **Joystick 1**: comece com o **fogo**; cima/baixo escolhem a empresa (e a linha de ação), esquerda/direita mudam lote/ação e o **fogo** executa. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/stock-market.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só a linha, o HUD ou a ação que mudam são redesenhados —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `stock-market.wav/.cas`, `stock-market-basic.wav/.cas` | 11948 / 11701 | $2FAC / $318A |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `stock-market-mono.wav/.cas`, `stock-market-mono-basic.wav/.cas` | 12183 / 11936 | $3097 / $3275 |
| Blocos SG6 64×48 ($80=$60) | `stock-market-sg6.wav/.cas`, `stock-market-sg6-basic.wav/.cas` | 11824 / 11577 | $2F30 / $310E |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e tabela usam letras de bloco, a empresa escolhida acende em amarelo e o histórico vira pontinhos à direita de cada linha. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (8 empresas fictícias, empréstimo bancário, meta de $50.000 sem dívida, preços semanais com tendência/momento, histórico de 6 semanas com gráfico, falência); valores iniciais, juros, limites, níveis, lotes, nomes e controles são desta conversão, declarados como adaptação.
- A meta é conferida em centenas de dólares (líquido ≥ meta e dívida zero), o que basta para os valores do jogo.
- Som apenas efeitos curtos pelo AY-3-8910. O placar espelhado é o líquido dividido por 10.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (39 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título com gráfico de barras, ajuda, D girando o nível de 1 a 4, começo pelo teclado com caixa/dívida/líquido certos, cursor e lote, compra de 10+10 ações debitando o caixa, venda de volta, empréstimo de $1.000, pagamento da dívida toda, novo empréstimo e avanço de semana com juros e preços novos — tudo sem pokes —, linha de ação com volta, vitória ao bater a meta sem dívida e fim do prazo (caixa/semana postos por poke de cenário, como posicionar um inimigo nos outros smokes do conjunto), jogar de novo, X e começo/cursor nas quatro direções/lote/fogo comprando e vendendo pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
