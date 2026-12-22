# 6 Shooter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 537 da frente ZX 81 - MC 1000. O alvo salta de
linha do outro lado da cerca: espere ele entrar na mira e
dispare. Seis tiros por tambor, e é preciso acertar pelo
menos quatro para fechar a série.

## Origem e troca declarada

O cogitado reservado da sequência era **“Nestuccamen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é nome de conto/fábula, sem jogo
ZX81 localizado nas buscas. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **6 Shooter**, de **Larry Dighera**, type-in **ZX81**;
- revista ***SYNC***, vol. 2, n. 2, edição de
  **março/abril de 1982**, página **46**;
- o corpo da edição confere a mecânica: o atirador fica à
  esquerda e o alvo, à direita, salta para uma linha
  aleatória; qualquer tecla dispara a bala, e o acerto
  depende de o alvo estar na mira quando o tiro sai — no
  centro ele se desintegra, nas bordas há ricochete. Tiros
  e acertos aparecem no rodapé, após seis tiros é preciso
  recarregar, e antes de jogar escolhe-se o nível de
  habilidade (no original, de 0 difícil a 10 fácil).

Anti-duplicado: slug `6-shooter`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia (“6 shooter”, “six shooter”, “6shooter”)
— livres. Sharp Shooter, Star Shooter e Shooter já existem,
mas são outros jogos, de outras fontes. Candidatos
descartados na busca: Aqua Attack (já convertido como
Aqua-Attack, Sinclair Programs de maio de 1983), Horserace
(variante do Horse Race já convertido) e House of Horrors
(SYNC v2 n5, mas só ZX80 no corpo da edição). A pasta
reservada `cogitado-nestuccamen-apprentice-rat/` foi
renomeada para `6-shooter/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 séries), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O atirador fica à esquerda, com a mira fixa na linha
  central da cena, marcada pelos pontos amarelos. O alvo
  salta para uma linha aleatória a cada intervalo do nível
  (50/34/20 quadros no fácil/normal/difícil, um pouco mais
  rápido a cada série feita). A linha de informação avisa
  **ALVO NA MIRA!** ou **ESPERA A MIRA**.
- **M** (ou fogo no joystick 1) atira: a bala atravessa a
  cena e o alvo fica congelado durante o voo. Alvo na linha
  central é **centro, +150**; uma linha acima ou abaixo é
  **ricochete, +75**; fora disso, errou.
- O tambor tem **6 tiros**. Acertar **4 ou mais** fecha a
  série (+200) e recarrega; acertar menos custa uma vida e
  recarrega do mesmo jeito. São 3 vidas; na metade da cota
  ganha-se uma vida extra.
- **Cota:** 2 séries (padrão) ou 3. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, séries/cota e vidas; as linhas de
  informação mostram tiros do tambor e acertos
  (`T2/6 ACERTOS 1`) e o aviso da mira.

## Adaptações declaradas

- O nível de habilidade 0–10 do original virou os três
  níveis da frente (A), que mudam o ritmo do salto do alvo;
  o ritmo acelera um pouco a cada série feita.
- A meta de 4 acertos em 6 por série, a cota de 2/3 séries,
  vidas, pontos (centro 150, ricochete 75, série 200) e
  bônus são acréscimos do padrão da frente para partida
  solo curta. Do original vêm o atirador à esquerda, o alvo
  saltando de linha à direita, o disparo no tempo certo, o
  centro e o ricochete, os seis tiros e a recarga.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/6-shooter.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `6-shooter.wav` / `6-shooter.cas` | `6-shooter-basic.wav` / `6-shooter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `6-shooter-mono.wav` / `6-shooter-mono.cas` | `6-shooter-mono-basic.wav` / `6-shooter-mono-basic.cas` |
| SG6 em blocos | `6-shooter-sg6.wav` / `6-shooter-sg6.cas` | `6-shooter-sg6-basic.wav` / `6-shooter-sg6-basic.cas` |

Na CG6, céu azul, atirador e alvo vermelhos, chapéu, mira e
textos amarelos, cactos, cerca e chão verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `6-shooter` | `$2D5D` |
| `6-shooter-basic` | `$2F3B` |
| `6-shooter-mono` | `$2CFB` |
| `6-shooter-mono-basic` | `$2ED9` |
| `6-shooter-sg6` | `$2E07` |
| `6-shooter-sg6-basic` | `$2FE5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  linha do alvo e só atira com ele na mira (e fora dela, para
  o erro e para a derrota) — fecha a cota de 2 séries pelo
  teclado e uma série pelo joystick 1, além de erro,
  ricochete/centro, recarga, metade da cota com vida extra,
  pausa, cota 3 e derrota por séries perdidas:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
