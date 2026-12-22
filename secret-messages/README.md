# Secret Messages — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 586 da frente ZX 81 - MC 1000.
Uma palavra secreta chega codificada por
deslocamento de César: teste chaves, leia a
palavra decodificada com cada uma e palpite
qual é a mensagem antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Dufurmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico
ZX81 confirmado ainda não convertido:

- **Secret Messages**, programa de codificar
  mensagens para **ZX81 16K**, um dos 8
  programas da **Cassette 3** de **Michael
  Orwin**;
- anunciado em ***Sinclair User*** nº **4**,
  **julho de 1982**, pp. **11-12** (anúncio
  repetido nos números seguintes);
- o corpo do anúncio confere: “Cassette 3 —
  8 programs for 16k ZX81” e “SECRET MESSAGES
  This message coding program is very txlp
  qexi jf.” É material do ZX81, não de
  Spectrum nem de ZX80.

Anti-duplicado: título, slug `secret-messages`
(variantes com e sem hífen) e fonte
revista+edição+página/seção da cassete foram
conferidos nos três catálogos da frente
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas
as pastas `sequencia-*/` — livres. A pasta
reservada `cogitado-dufurmen-apprentice-rat/`
foi renomeada para `secret-messages/` logo ao
decidir o substituto, como reserva imediata, e
as pastas de `sequencia-585/` e
`sequencia-586/` foram reconferidas antes de
finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda o tempo por mensagem:
  25/18/12 segundos), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar teclado e
  joystick na mesma partida.
- A cada mensagem, a palavra secreta (entre 12
  palavras em pt-BR) aparece codificada e são
  sorteados 4 cartões de chave (deslocamentos
  de César, um deles o certo). **O/P** ou
  **A/Z** move o cursor e **M** testa a chave
  (no joystick 1, direções + fogo); o cartão
  passa a mostrar a palavra decodificada com
  aquela chave. São até **3 testes**; a opção
  **PALPITAR** encerra os testes antes.
- No palpite, escolha entre **4 palavras** com
  o cursor e **M**/fogo, ou direto pelas
  teclas **1 a 4** no teclado. **Q** é inerte
  no teclado (é o “baixo” do joystick 1).
- Acerto vale **100 pontos + 25 por teste não
  usado**. Erro — ou o tempo esgotado — custa
  uma vida; são **3 vidas**.
- Na metade da cota, **vida extra**. Cumprir a
  cota paga bônus de **300 + 100 por vida**
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- Do original só sobrevivem o título e a
  descrição do anúncio (“programa de codificar
  mensagens”, com o exemplo codificado “txlp
  qexi jf”); a mecânica de testar chaves de
  César e palpitar a palavra entre 4 opções é
  recriação declarada, no espírito do anúncio.
- Nível (A), cota 6/10 (B), 3 vidas, vida extra
  na metade, bônus 300 + 100/vida, pausa e
  ajuda seguem o padrão da frente.

## Versões e arquivos

Mesmo fonte C (`src/secret-messages.c`), três
versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

- **CG6 colorida**: `secret-messages` +
  `secret-messages-basic`.
- **RG6 fiel preto sobre branco** (`-DMONO`):
  `secret-messages-mono` +
  `secret-messages-mono-basic`.
- **SG6 em blocos, placar em blocos**
  (`-DSG6`): `secret-messages-sg6` +
  `secret-messages-sg6-basic`.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só a lista, o cursor e o HUD
mudam por quadro). `./build.sh` recompila os
seis builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título
`preview-title*.png`, conferidos visualmente.
Ressalva SG6/MAME4droid do padrão da frente:
a SG6 é conferida no harness próprio (smoke),
sem teste em hardware real.

## Testes

Smoke sem pokes em `tests/smoke_z80.py`
(python do venv com `z80` + `pillow`), verde
nas três versões — CG6 94/94, RG6 95/95
(checagem extra preto sobre branco) e SG6
94/94 — cobrindo título, nível, cota, ajuda,
Q inerte, cursor, teste de chave, palpite,
tempo esgotado, metade da cota com vida
extra, bônus, pausa/R/T, cota 10, joystick 1,
derrota e `BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2D6B`,
CG6 BASIC `$2F49`, RG6 `$2D8E`, RG6 BASIC
`$2F6C`, SG6 `$2F03`, SG6 BASIC `$30E1` —
todos abaixo de `$4000`.

Pasta final com exatamente 40 itens, sem
`__pycache__`.
