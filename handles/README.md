# Handles — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 605 da frente ZX 81 - MC 1000. Seis personagens de
rádio PX trocaram os apelidos entre si: adivinhe quem é quem
antes de acabarem as tentativas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Commercecitymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas de 2026-12-22. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Handles**, jogo comercial **ZX81 16K** da **Pooter
  Games**;
- resenhado no corpo da revista ***Sinclair Programs***,
  edição de **novembro de 1984**, páginas **29–30**;
- o corpo da edição confere a mecânica: seis personagens são
  mostrados na tela, cada um com nome real, mas usando no
  rádio PX um apelido (“handle”) trocado com os dos outros;
  cabe ao jogador adivinhar o apelido de cada um; depois de
  quatro rodadas, o original diz de quais personagens o
  jogador mais gosta e faz uma breve análise de caráter.

Anti-duplicado: slug `handles`, título e fonte
revista+edição+página foram conferidos nos catálogos das
faixas A/B/C, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia — livres. As
edições de setembro, outubro e novembro de 1984 da
*Sinclair Programs* foram mineradas no corpo (o sumário
mistura colunas e vários títulos aparentemente ZX-81 são
Spectrum): os demais ZX81 dessas edições já estavam
convertidos. A pasta reservada
`cogitado-commercecitymen-apprentice-rat/` foi renomeada
para `handles/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da resenha, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 4 rodadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe o personagem (**ANA**, **BRUNO**, **CARLA**,
  **DIEGO**, **ELISA**, **FABIO**), **A/Z** escolhe o apelido
  chutado (**AGUIA**, **FALCAO**, **LOBO**, **RAPOSA**,
  **TIGRE**, **URSO**) e **M** (ou fogo) confirma o chute. No
  joystick 1, as direções e o fogo fazem o mesmo. A linha de
  informação mostra o par chutado (ex.: `BRUNO=LOBO?`).
- Os apelidos foram **trocados entre os seis**: ninguém ficou
  com o próprio apelido. Acerto **trava o par** (+100 pontos)
  e aquele apelido sai de circulação; erro gasta uma
  tentativa. Chutar personagem já achado ou apelido já usado
  não gasta tentativa.
- **Tentativas por rodada:** 18/14/10 conforme o nível.
  Achar os seis fecha a rodada (+300 mais 20 por tentativa
  restante); ficar sem tentativas custa uma vida.
- **Cota:** 3 rodadas resolvidas (padrão) ou 4 — as quatro
  rodadas do original. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; as linhas de
  informação mostram rodada e tentativas (`ROD 1 TENT 13`) e
  o par chutado.

## Adaptações declaradas

- Nomes e apelidos próprios em português, sem acentos, como
  no padrão da frente; a análise de caráter do original após
  quatro rodadas virou a cota de 3/4 rodadas resolvidas.
- Ninguém com o próprio apelido, acerto travando o par,
  tentativas por nível, vidas, pontos e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original vêm
  os seis personagens, os apelidos de rádio PX trocados entre
  si e as quatro rodadas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/handles.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `handles.wav` / `handles.cas` | `handles-basic.wav` / `handles-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `handles-mono.wav` / `handles-mono.cas` | `handles-mono-basic.wav` / `handles-mono-basic.cas` |
| SG6 em blocos | `handles-sg6.wav` / `handles-sg6.cas` | `handles-sg6-basic.wav` / `handles-sg6-basic.cas` |

Na CG6, céu azul, prédios e mesa vermelhos, antena, ondas e
textos amarelos, cartões certos amarelos e por achar verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `handles` | `$316B` |
| `handles-basic` | `$3349` |
| `handles-mono` | `$310B` |
| `handles-mono-basic` | `$32E9` |
| `handles-sg6` | `$30FD` |
| `handles-sg6-basic` | `$32DB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que chuta
  sistematicamente personagem a personagem, pulando apelidos
  já travados — fecha a cota de 3 rodadas pelo teclado e uma
  rodada pelo joystick 1, além de erro com o próprio apelido,
  acerto que trava, pausa, cota 4 e derrota sem tentativas:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
