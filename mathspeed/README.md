# Mathspeed — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 262 era **"The Lion and the Wild Ass"**, fábula de
Esopo. Nas buscas não foi localizada edição ZX81/TS1000 confirmada desse
título — só a fábula, também grafada "The Wild Ass and the Lion". Houve,
portanto, **troca declarada** por um type-in ZX81 confirmado e ainda não
convertido:

- **Mathspeed**, de **Ray Elder**, type-in para **ZX81 e ZX Spectrum** em
  **Home Computing Weekly nº 19**, **12 de julho de 1983**, **p. 37**
  (registro `830712,019,37,Mathspeed,Ray Elder,ZX81 & ZX Spectrum` no
  índice de type-ins compilado a partir das edições da revista; o corpo da
  edição nº 19 não foi aberto diretamente nesta conversão, e a máquina vem
  desse índice).
- Slug `mathspeed` conferido livre no catálogo
  `CATALOGO-ZX81.md`, em `repo/` e em todas as `sequencia-*/`, incluindo
  variantes com/sem hífen e a fonte revista+edição+página. A pasta reservada
  `the-lion-and-the-wild-ass/` foi renomeada para `mathspeed/` só depois
  dessa confirmação.
- Nenhuma ROM, código, arte ou listagem foi copiada; a mecânica foi recriada
  a partir do título/tema, com as adaptações declaradas abaixo.

## Como jogar

Uma conta de aritmética aparece no topo e quatro cartões de resposta em
2×2 embaixo, com uma barra de tempo drenando. Mova o cursor até o cartão
com o resultado certo e marque antes de a barra acabar.

- Acerto: **50 pontos + bônus de tempo** (até +50, conforme a barra).
- Erro ou tempo esgotado: **custa uma vida**. São **5 vidas**; vida extra
  a cada **4 acertos**.
- **Cota (B): 8 ou 12 acertos.** Na metade da cota o tempo de cada conta
  encurta (janela a 3/4) e os números crescem.
- Bônus ao cumprir a cota: **+300** e **+100 por vida restante**.
- **A** alterna o nível: **fácil** (soma e subtração, janela longa),
  **normal** (+ multiplicação) e **difícil** (+ divisão exata, números
  maiores, janela curta).
- **H** abre a ajuda; **ESPAÇO** pausa (na pausa, **ENTER** volta,
  **R** recomeça, **T** volta ao título).
- Adaptações declaradas: cartões 2×2 com cursor, pontuação 50+tempo,
  5 vidas com vida extra a cada 4 acertos, cota 8/12, metade da cota
  encurtando o tempo e níveis por operação — estrutura do conjunto, não da
  listagem original.
- Controles: quem começa escolhe o controle, sem misturar durante a
  partida. Teclado: **O/P** esquerda/direita, **A/Z** sobe/desce,
  **M** marca. Joystick 1: direções e fogo. **Q é inerte no teclado**
  (corresponde ao "baixo" do joystick 1). Textos em pt-BR sem acentos.

## Versões e fitas

Mesmo fonte C (`src/mathspeed.c`) gerando três versões, cada uma com build
principal gaming/TLOAD (`-subtype=gaming`) e reserva BASIC — 6 builds,
12 fitas WAV/CAS (`-Cz--audio -Cz--fast`), `.bin` e `.map` por build,
z88dk `+mc1000` local do Freeway:

| Versão | Principal | Reserva |
|---|---|---|
| CG6 colorida | `mathspeed` | `mathspeed-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `mathspeed-mono` | `mathspeed-mono-basic` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `mathspeed-sg6` | `mathspeed-sg6-basic` |

`build.sh` confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
|---|---|
| mathspeed | $2CA2 |
| mathspeed-basic | $2E80 |
| mathspeed-mono | $2CCA |
| mathspeed-mono-basic | $2EA8 |
| mathspeed-sg6 | $2DC3 |
| mathspeed-sg6-basic | $2FA1 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (só cartões/HUD/barra que mudam são redesenhados). CG6 com
quadro azul, textos amarelos e conta/cartão marcado em vermelho; RG6
preto sobre branco; SG6 tela inteira em blocos, placar incluído.

## Previews e smoke

Seis previews conferidos visualmente: `preview-title.png` / `preview.png`
(CG6), `preview-title-mono.png` / `preview-mono.png` (RG6) e
`preview-title-sg6.png` / `preview-sg6.png` (SG6).

Smoke `tests/smoke_z80.py`, **sem pokes**, verde nas três versões:

- CG6: **92/92**
- RG6: **93/93** (checagem extra de preto sobre branco)
- SG6: **92/92**

O roteiro cobre título, porta de vídeo, AY reg7, A nível, B cota, H ajuda,
início no teclado, estado inicial (cota, vidas, conta, cursor, cartões,
resposta no cartão certo, janela por nível), movimentos O/P/A/Z, Q inerte,
piloto automático marcando o cartão certo até metade e cota, vida extra,
bônus, derrota por erros no difícil, tempo esgotado custando vida, pausa
ENTER/R/T, cota alternativa 12 e joystick cumprindo a cota (inclusive Q
como baixo).

Ressalvas: o smoke não prova fita, som, teclado/joystick físicos nem
temporização em hardware real; a SG6 é global (tela inteira em blocos) e o
EMU1000 não renderiza SG6; as fitas com `-Cz--fast` podem exigir
recompilação sem a opção para hardware real.

## Arquivos

Pasta com 40 itens: este README, `build.sh`, `src/mathspeed.c`,
`tests/smoke_z80.py`, 6 previews e, por build, executável, `.bin`, `.cas`,
`.map` e `.wav`. Nada foi publicado no GitHub; catálogo, `repo/` e anexos
não foram tocados.
