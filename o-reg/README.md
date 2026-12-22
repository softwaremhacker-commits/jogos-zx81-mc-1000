# O-Reg — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 306 da frente ZX 81 - MC 1000. Jogo de correlação e
regressão: ajuste a reta aos 10 pontos do gráfico e depois
extrapole o valor de Y para X=12.

## Origem e troca declarada

O cogitado da sequência era **The Horse and the Lion** (fábula),
sem edição ZX81 confirmada conhecida. Vale a regra de troca do
brief, com troca declarada: foi convertido um clássico/type-in
ZX81 confirmado ainda não convertido.

O convertido é **O-Reg (Correlation/Regression)**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*, de Tim Hartnell,
Addison-Wesley, 1983, p. 191. Sumário e corpo da edição foram
conferidos na digitalização: o sumário registra "O-Reg
(Correlation/Regression) 191" e o texto da p. 191 descreve um
utilitário que aceita primeiro os dados X (encerrados por 999),
depois os valores Y, calcula subtotais como soma de X e soma de
Y, o coeficiente de correlação de Pearson e a equação linear de
regressão, e permite interpolar/extrapolar a reta informando
novos valores de X (encerrados por 999), com opção de saída para
impressora. Nenhum autor individual do O-Reg foi identificado no
trecho consultado.

Anti-duplicado: `o-reg`/`oreg` e "correlation" sem ocorrência no
catálogo, em `repo/` e nas `sequencia-*/` (o único vizinho,
`oregon-trail`, é outro jogo); o destino `sequencia-306/o-reg/`
estava livre antes de renomear a pasta reservada
`the-horse-and-the-lion/`. Descartados na varredura por serem
Spectrum no corpo da edição, apesar do sumário: Air Drop, Square
Game, Spider e Addresser (*Sinclair Programs*, abril de 1984),
Clobber Castle e Webbed Wonder (dezembro de 1983), Mole Attack,
Cavern Blast e Ghost Monster (agosto de 1984). Sea Rescue
(agosto de 1984, p. 43) é ZX81, mas já convertido na sequência
236. Quase todos os demais programas do livro de Hartnell já
estavam convertidos.

Nada foi copiado: nenhuma ROM, código, arte ou listagem. A
mecânica foi recriada a partir do título e da descrição pública,
com as adaptações abaixo.

## Como jogar

Cada análise sorteia 10 pontos (X de 0 a 9) gerados por uma reta
com ruído, mostrados no gráfico com o coeficiente de correlação
R de Pearson calculado dos pontos.

- **Etapa 1 — a reta:** O/P escolhe o parâmetro (inclinacao M ou
  intercepto B, indicado por `>M`/`>B`), A/Z ajusta (M de 1 em 1,
  B de 2 em 2) e M/fogo calcula o erro médio entre a reta e os
  pontos. Erro dentro da tolerância do nível abre a etapa 2;
  erro alto consome um dos 3 cálculos e mostra o erro obtido.
- **Etapa 2 — extrapolação:** estime Y para X=12 (o marcador no
  canto direito do gráfico). A/Z ajusta de 5 em 5, O/P de 1 em 1,
  M/fogo confirma. Palpite dentro da tolerância completa a
  análise; fora dela, consome um dos 2 palpites, com dica
  "ALTO DEMAIS"/"BAIXO DEMAIS".
- Esgotar cálculos/palpites ou o tempo da análise custa uma
  vida. São 3 vidas.
- **A** no título alterna o nível (fácil/normal/difícil: ruído
  dos pontos, tolerâncias e tempo de 90/75/60 s por análise).
- **B** no título alterna a cota: **4 ou 6 análises**.
- **H** abre a ajuda. ENTER (ou M/ESPAÇO) começa no teclado;
  começar com 9/Y/1/I/Q escolhe o joystick 1, sem misturar
  controles. No joystick: esquerda/direita trocam o parâmetro
  (ou ajustam 1 na extrapolação), cima/baixo ajustam, fogo
  calcula/confirma. Q é inerte no teclado, pois é o "baixo" do
  joystick 1.
- Pausa com ESPAÇO: ENTER volta, R recomeça, T volta ao título.
- Pontos: reta certa vale 120; análise completa soma 100 mais o
  tempo restante. Vida extra ao atingir metade da cota. Cumprir
  a cota soma bônus de 300 + 100 por vida restante.

## Adaptações declaradas

- O original é um utilitário educacional de entrada de dados;
  aqui ele vira jogo: os dados são sorteados, o jogador ajusta
  a reta visualmente e extrapola, com tentativas, tempo, vidas,
  cota, vida extra na metade e bônus — estrutura padrão do
  conjunto.
- A entrada manual de X/Y encerrada por 999, os subtotais
  impressos e a opção de impressora não entram; o coeficiente
  de Pearson é calculado e exibido como R, e a equação da reta
  é o par M/B ajustado pelo jogador.
- Textos em português sem acentos, como no restante do conjunto.

## Versões e fitas

Mesmo fonte C (`src/o-reg.c`) gerando as três versões, cada uma
com a fita principal gaming/TLOAD e a reserva BASIC LOAD+RUN —
6 builds, 12 fitas WAV/CAS, com `.bin` e `.map` de cada build:

| Versão | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|
| CG6 colorida | `o-reg.wav` / `o-reg.cas` | `o-reg-basic.wav` / `o-reg-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `o-reg-mono.wav` / `o-reg-mono.cas` | `o-reg-mono-basic.wav` / `o-reg-mono-basic.cas` |
| SG6 em blocos | `o-reg-sg6.wav` / `o-reg-sg6.cas` | `o-reg-sg6-basic.wav` / `o-reg-sg6-basic.cas` |

Na CG6, fundo azul, pontos amarelos, reta vermelha, ponto sobre
a reta verde. Na RG6, tudo preto sobre branco. Na SG6, tela
cheia em blocos sobre fundo preto, placar também em blocos e
linhas de informação encurtadas (R sem casa decimal).

## Técnica

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com registrador 7 reescrito, desenho
incremental (só células alteradas da grade 20x10), som AY não
bloqueante. Builds com z88dk `+mc1000` local do Freeway,
`-Cz--audio -Cz--fast`, conferindo `BSS_END < $4000`:

| Build | Tamanho | BSS_END |
|---|---|---|
| `o-reg.bin` | 14991 bytes | $3B8F |
| `o-reg-basic.bin` | 14744 bytes | $3D6D |
| `o-reg-mono.bin` | 14912 bytes | $3B40 |
| `o-reg-mono-basic.bin` | 14665 bytes | $3D1E |
| `o-reg-sg6.bin` | 15037 bytes | $3BBD |
| `o-reg-sg6-basic.bin` | 14790 bytes | $3D9B |

## Previews e testes

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png` (jogo, com a reta ajustada
aos pontos) e `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título).

Smoke `tests/smoke_z80.py`, sem pokes, nas três versões, tudo
verde: **CG6 86/86, RG6 87/87** (checagem extra preto sobre
branco) **e SG6 86/86**. Cobre título, ajuda, nível, cota,
início por teclado e por joystick, Q inerte, ajuste da reta,
extrapolação, metade da cota com vida extra, cumprimento da
cota, derrota por tentativas esgotadas, pausa e retorno.

## Ressalvas

- O smoke não prova fita, som, teclado/joystick físicos nem
  temporização real; é emulação sem pokes do binário gaming.
- SG6 é tela cheia em blocos e não mistura texto e blocos célula
  a célula; o EMU1000 não renderiza SG6. Sem teste no MAME4droid
  registrado.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção (`./build.sh`).
- Pasta completa com 40 itens.
