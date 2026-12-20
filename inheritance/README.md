# Inheritance — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 84 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Civilization VII** (Firaxis/2K,
2025) — não há edição ZX81 dele (saiu para plataformas
modernas; o *Civilization* de 1K para digitar do
TS1000/ZX81 já foi convertido na sequência 59 deste
conjunto). O substituto é **Inheritance** (Simon W.
Hessel, Hessel Software, 1981/82), confirmado para o
**ZX81** de 16K (anúncio na *Sinclair User* e lista de
jogos do ZX81) e ainda não convertido (slug
`inheritance` ausente dos 332 títulos do repositório e
reservado nesta sequência). Recriação original a partir
da descrição pública, sem ROM, código ou arte copiados.

## O jogo

Duas partes, como no original: na primeira, transforme
**10.000 em 100.000 em 26 semanas** investindo na bolsa
e na bolsa de metais, com cassino e corridas pelo
caminho; cumprida a meta, você herda a **mansão e a
fábrica de refrigerantes** e precisa achar a **fórmula
secreta**, entre incêndios, greves e fraudes, e voltar
ao escritório para produzir e vencer. Adaptações
declaradas: quatro ativos (**AÇÕES, OURO, PRATA,
COBRE**) com preços que sobem e descem num ciclo de
mercado, compra e venda de **metade** da posição/caixa
por toque, apostas de 500 (cassino paga o dobro,
corridas pagam quatro vezes), meta por habilidade
(**60.000/100.000/150.000**, tecla **A** no título gira
1–3), liquidação das posições ao herdar, **3 pistas**
espalhadas pela mansão antes de a fórmula poder ser
pega, evento custando 3.000 a cada 40 passos
(incêndio/greve/fraude), limite de 300 passos na
mansão e bônus de 50.000 ao produzir com a fórmula.
Sem cumprir a meta em 26 semanas, sem herança.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; no
  mercado, **A**/**Z** escolhem a linha, **P** compra,
  **O** vende e **M** confirma (cassino, corridas ou
  avançar a semana; num ativo, compra); na mansão,
  **O**/**P**/**A**/**Z** andam e **M** produz no
  escritório com a fórmula.
- **Joystick 1**: o **fogo** começa e confirma;
  **direita** compra, **esquerda** vende,
  **sobe/desce** escolhem a linha e andam na mansão
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda e **A** gira o nível.
  **T** volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `inheritance.wav/.cas` | `inheritance-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `inheritance-mono.wav/.cas` | `inheritance-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `inheritance-sg6.wav/.cas` | `inheritance-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco numa
linha só, pode haver clash de cor do MC6847 entre
vizinhos e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a cada
varredura, desenho incremental — só a linha alterada do
mercado e a casa da mansão que muda) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6
`$3580`/`$375E`, RG6 `$35A3`/`$3781`, SG6
`$35DE`/`$37BC` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível/meta no
título, ajuda, compra/venda/cassino no mercado, meta e
herança da mansão, 3 pistas e fórmula por BFS,
produção e vitória, derrota em 26 semanas sem investir,
e herança completa pelo joystick, com Q=baixo) e gera
os previews PNG: **24/24 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
