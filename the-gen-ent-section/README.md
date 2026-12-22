# The 'Gen-Ent' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 576 da frente ZX 81 - MC 1000.
A entrada geral da calculadora de ponto flutuante, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, onde o offset fica guardado, de que registro ele vem, onde fica o retorno, com o que ele troca, o papel recursivo de BERG e o que vem depois, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Canyonvillemen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Gen-Ent' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro de **THE 'CALCULATOR' SUBROUTINE**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **CALCULATE** em **199D** chama STK-PNTRS e **GEN-ENT-1** em **19A0** faz **LD A,B** e **LD (BERG),A**, guardando o offset da operação única em **BERG** — ou o parâmetro como contador no uso recursivo da calculadora; **GEN-ENT-2** em **19A4** faz **EXX**, **EX (SP),HL**, **EXX**, guardando o endereço de retorno em **H'L'** e salvando o ponteiro do primeiro literal, entrada usada quando BERG está em uso como contador e não deve ser mexido; em seguida vem **RE-ENTRY** em **19A7**, que fixa STKEND;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-gen-ent-section`, título e fonte livro+ano+parte+seção (GEN-ENT-1/GEN-ENT-2, inícios 19A0/19A4, Parte B) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/` das três faixas, incluindo variantes com e sem hífen (`gen-ent`, `genent`, `gen ent`, `gen-ent-1`, `gen-ent-2`, `19A0`, `19A4` — nenhuma ocorrência) e as pastas paralelas das sequências 575 e 576 — livres. A pasta reservada `cogitado-canyonvillemen-apprentice-rat/` foi renomeada para o slug final logo ao decidir o substituto, como reserva imediata, e as pastas de 575/576 foram reconferidas antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (GEN-ENT-1 começa em 19A0), **GUARDA?** (o offset fica em BERG), **OFFSET?** (vem do registro B), **RETORNO?** (fica em H'L', cartão HL), **TROCA?** (GEN-ENT-2 troca com (SP)), **BERG?** (no uso recursivo, BERG conta as operações) e **SEGUE?** (depois de GEN-ENT-2 vem RE-ENTRY).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (199D/19A4/19A7, STKEND/CHADD/ERRSP, REG A/REG HL/REG DE, DE/BC/SP, (HL)/(DE)/(BC), SOMA/TESTA/IMPRIME, SCANENT/FIRST38/DOUBLEA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Gen-Ent' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 19A0, offset do registro B guardado em BERG, retorno em H'L' via EX (SP),HL em GEN-ENT-2, BERG como contador no uso recursivo, RE-ENTRY em seguida, Parte B). Nos cartões, RE-ENTRY, SCAN-ENT, FIRST-38 e DOUBLE-A aparecem como REENTRY, SCANENT, FIRST38 e DOUBLEA, e H'L' como HL, por largura do cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-gen-ent-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-gen-ent-section.wav` / `.cas` | `the-gen-ent-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-gen-ent-section-mono.wav` / `.cas` | `the-gen-ent-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-gen-ent-section-sg6.wav` / `.cas` | `the-gen-ent-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-gen-ent-section` | `$34EE` |
| `the-gen-ent-section-basic` | `$36CC` |
| `the-gen-ent-section-mono` | `$3511` |
| `the-gen-ent-section-mono-basic` | `$36EF` |
| `the-gen-ent-section-sg6` | `$3692` |
| `the-gen-ent-section-sg6-basic` | `$3870` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da seção, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
