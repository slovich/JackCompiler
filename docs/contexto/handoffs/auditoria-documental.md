# Handoff — Auditoria documental

## Objetivo

Registrar o diagnóstico documental e técnico realizado em 20/11/2026 para orientar a revisão dos documentos oficiais sem substituir a auditoria por suposições.

## Base

- Repositório: `slovich/JackCompiler`.
- Branch: `main`.
- Commit: `db2c2726526160a158a4a2579f9ebf74df7edefa`.
- Working tree: limpa na coleta.
- `origin/main` coincidia com o commit local na coleta.

## Documentos inventariados

Sete arquivos em `docs/`:
- desenvolvimento/uso-de-inteligencia-artificial.md
- instalacao/compilacao.md
- tecnico/arquitetura.md
- tecnico/linguagem-jack.md
- tecnico/testes.md
- usuario/manual-cli.md
- usuario/manual-gui.md

README principal na raiz.

## Achados técnicos

Consultar `../estado-atual.md` para o estado detalhado. Principais pontos:
- CMake declara `jack_core`, `jack_cli` e GUI opcional `compilador`.
- Qt está ligado ao alvo GUI.
- Não há CTest configurado no CMake examinado.
- `JACK_PROJECT_ROOT` é definido para a CLI e consumido pela opção 8.
- Opção 8 executa testes classificados em `validos` e `invalidos`.
- Opção 9 executa processamento em lote com caminho absoluto.
- Inventário: 8 válidos e 9 inválidos.
- GUI executa lexer antes do parser.
- Árvore sintática da GUI é construída a partir do XML.
- Parser constrói `ProgramNode`, rejeita tokens extras após a classe e a rotina de expressão observada associa à esquerda sem níveis separados de precedência.

## Correções candidatas

1. Revisar tabela de diretórios em `docs/instalacao/compilacao.md`.
2. Corrigir tabela de operadores em `docs/tecnico/linguagem-jack.md`.
3. Precisar fluxo de seleção/análise em `docs/usuario/manual-gui.md`.
4. Diferenciar opções 8 e 9 em `docs/usuario/manual-cli.md`.
5. Revisar afirmações de testes e CTest em `docs/tecnico/testes.md`.
6. Conferir dependências e fluxo XML/AST em `docs/tecnico/arquitetura.md`.
7. Avaliar se o README deve mencionar a documentação de contexto.

## Limitações da coleta final

A extração enviada do método GUI terminou após o trecho de sucesso sintático e não mostrou o tratamento final da falha sintática. A extração da opção 9 também terminou antes do final do método de resumo. Esses trechos devem ser consultados se a revisão dos manuais depender deles.

## Situação

Nenhum documento oficial foi alterado nesta auditoria. Os achados são diagnóstico e propostas, não autorização para editar.


---

## Auditoria documental de continuidade — Assembler Hack (08/12/2026)

### 1. Objetivo e escopo

Registrar a revisão de consistência documental após a homologação dos
incrementos B e C do Assembler Hack e a limpeza dos artefatos transitórios
comunicada pelo responsável. Esta auditoria cobre documentação oficial,
registros de contexto e os dois handoffs mantidos pelo Arquiteto. Não inclui
revisão de código, build, execução de testes, auditoria Git ou publicação.

### 2. Fontes examinadas

- `JackCompiler_documentos_corrigidos.zip`, como base da revisão documental
  anterior;
- `compilador(1).zip`, árvore fornecida antes da limpeza, usada para recuperar
  os documentos e os handoffs atuais disponíveis naquela coleta;
- `docs/contexto/handoffs/analista.md`, especialmente seção 21;
- `docs/contexto/handoffs/desenvolvedor.md`, seções 3 a 7;
- `docs/contexto/handoffs/testador.md`, seções 17 a 19;
- parecer final do Analista recebido em 08/12/2026;
- especificação inicial do Assembler Hack;
- confirmação do responsável de que os artefatos indicados para exclusão foram
  removidos, inclusive `JackCompiler_IncrementoC_Windows/`.

A árvore ZIP disponível foi coletada antes da limpeza; portanto, a exclusão
posterior é registrada como declaração do responsável, não como verificação
independente do checkout já limpo.

### 3. Escopo documental atualizado

Foram preparados para atualização os seguintes documentos:

1. `README.md`;
2. `docs/contexto/README.md`;
3. `docs/contexto/estado-atual.md`;
4. `docs/contexto/decisoes-e-pendencias.md`;
5. `docs/contexto/handoffs/README.md`;
6. `docs/contexto/handoffs/arquiteto-documentacao.md`;
7. `docs/contexto/handoffs/auditoria-documental.md`;
8. `docs/tecnico/arquitetura.md`;
9. `docs/tecnico/testes.md`;
10. `docs/instalacao/compilacao.md`;
11. `docs/instalacao/instalacao-linux.md`;
12. `docs/usuario/manual-cli.md`;
13. `docs/assembler-cli.md`.

O documento `docs/instalacao/instalacao-linux.md` recebeu apenas a
qualificação de que o pacote CLI 0.5 é histórico e anterior ao Assembler.
Os documentos `analista.md`, `desenvolvedor.md`, `testador.md`, `gitkeeper.md`,
`revisor.md` e `ux-designer.md` não foram alterados. A responsabilidade de
cada um permanece com seu respectivo agente. Os únicos handoffs alterados
pelo Arquiteto são `arquiteto-documentacao.md` e `auditoria-documental.md`.

### 4. Achados de consistência tratados

- Inclusão da etapa Assembly Hack → `.hack` e do comando `--assemble` no
  README, arquitetura e manual CLI, distinguindo-o de `--translate`.
- Descrição do Assembler integrado ao `jack_core` e ao `jack_cli`, sem Qt e
  sem executável/repositório independente.
- Registro do escopo de entrada individual `.asm`, saída `.hack` no mesmo
  diretório/nome-base, sem diretórios, lote ou recursividade.
- Inclusão de `BUILD_ASSEMBLER_TESTS=ON`, dos testes `assembler_tests` e
  `assembler_cli_integration` e de instruções de conferência CTest.
- Consolidação dos estados A/B/C, dos hashes dos snapshots homologados e da
  proveniência Linux/Windows.
- Distinção entre parecer técnico do Testador e homologação formal do
  responsável; A permanece sem homologação isolada, B e C homologados.
- Preservação explícita de `OBS-C-002-TOCTOU`, aceito pelo responsável, sem
  descrevê-lo como corrigido ou eliminado.
- Registro das limitações CPU Emulator, `Pong.hack`, `DM`/`ADM`, GUI Qt,
  falhas físicas e cobertura exaustiva.
- Registro da dependência de fixtures `nand2tetris` ignorados pelo Git e da
  necessidade de definir como disponibilizá-los em clones limpos.
- Remoção de referência ao inventário transitório `limpeza-artefatos-raiz.md`.
- Distinção do pacote Linux CLI 0.5 histórico em relação ao primeiro release
  oficial pós-Assembler; a proposta CLI 0.55 não é presumida como publicada.

### 5. Limpeza de artefatos transitórios

O responsável confirmou a remoção dos itens recomendados na análise anterior,
incluindo o diretório integral `JackCompiler_IncrementoC_Windows/`, o patch
`revisao-cli055.patch`, `package-linux/`, `README-INCREMENTO-A.txt`, os
relatórios intermediários v2.2/v2.3 e o documento transitório
`docs/contexto/limpeza-artefatos-raiz.md`. A confirmação não foi validada
contra o checkout pós-limpeza pelo Arquiteto.

A pasta `nand2tetris/` não foi classificada como resíduo: contém fixtures
referenciados por `tests/assembler_tests.cpp`, embora esteja no `.gitignore`.
Sua disponibilidade em clones limpos é uma pendência de empacotamento/testes,
não autorização para remoção.

### 6. Integridade dos handoffs

Os handoffs dos agentes especialistas não foram reescritos, resumidos ou
substituídos nesta atualização. O conteúdo técnico e os pareceres permanecem
sob responsabilidade de Analista, Desenvolvedor, Testador e demais agentes.
A consolidação documental referencia esses registros sem modificar suas
conclusões ou proveniência.

### 7. Limitações desta auditoria

- Não houve acesso ao checkout pós-limpeza para confirmar a árvore atual.
- Não houve inspeção de `git status`, branch, `HEAD`, staging, tags ou remoto.
- Não houve build, CTest, testes manuais ou comparação de binários.
- Os resultados do Assembler foram transcritos dos handoffs e da decisão do
  responsável; não foram reexecutados pelo Arquiteto.
- A documentação preparada é uma entrega para revisão/substituição, não prova
  de aplicação no repositório.

### 8. Resultado e encaminhamento

A revisão documental foi preparada e empacotada para conferência do
responsável. Após aprovação, encaminhar ao GitKeeper para comparar cada
arquivo com o checkout, integrar preservando alterações locais, verificar
links, referências removidas e `git diff --check`, e registrar a questão dos
fixtures ignorados. Nenhuma operação Git ou publicação foi autorizada por
esta auditoria.



---

## Auditoria de continuidade — Release CLI 0.55 e pacote Linux pós-Assembler (08/12/2026)

### 1. Fontes examinadas

- `docs(9).zip`, como base documental;
- handoff atualizado do Desenvolvedor (`desenvolvedor(20261208-222417).md`);
- handoff atualizado do GitKeeper (`gitkeeper(20261208-222417).md`);
- relatório complementar de preparação Linux fornecido pelo Desenvolvedor.

### 2. Alterações documentais necessárias

Foram identificados como documentos afetados pela nova etapa:

1. `README.md`;
2. `docs/contexto/README.md`;
3. `docs/contexto/estado-atual.md`;
4. `docs/contexto/decisoes-e-pendencias.md`;
5. `docs/contexto/handoffs/README.md`;
6. `docs/contexto/handoffs/arquiteto-documentacao.md`;
7. `docs/contexto/handoffs/auditoria-documental.md`;
8. `docs/tecnico/testes.md`;
9. `docs/instalacao/compilacao.md`;
10. `docs/instalacao/instalacao-linux.md`;
11. `docs/usuario/manual-cli.md`.

Não foram identificadas mudanças arquiteturais ou funcionais que exijam
revisar `docs/tecnico/arquitetura.md` ou `docs/assembler-cli.md`: a integração
do Assembler e seu uso já estavam documentados na base. Os handoffs dos
demais agentes, relatórios independentes, documentação da linguagem Jack e
manual GUI não foram alterados.

### 3. Consistência factual preservada

- CLI 0.55 foi publicada como *pre-release* com assets provenientes da CLI
  0.5, anterior ao Assembler.
- O novo pacote Linux pós-Assembler foi preparado separadamente e não foi
  publicado em nova Release.
- CTest 8/8 corresponde à execução local relatada pelo Desenvolvedor após
  copiar fixtures Nand2Tetris ausentes do checkout; não é nova avaliação
  independente nem homologação adicional.
- A extração do novo pacote, `--help` e o menu interativo foram verificados;
  não foi relatado teste funcional adicional do executável extraído com
  arquivo de entrada.
- O hash do novo TAR.GZ é distinto dos hashes dos snapshots B/C e do asset
  Linux publicado na CLI 0.55.
- A observação `OBS-C-002-TOCTOU` permanece documentada e aceita para a
  homologação de C; não foi corrigida.

### 4. Divergência de referência Git

O GitKeeper registra `9ba8cf2` como último estado Git comprovado no ciclo da
CLI 0.55. O Desenvolvedor registra `3e69cd25045feff4ab4c7e582b23590d67f6bf0b`
como commit remoto após atualizar a cópia Linux de `origin/main`. Não há
fotografia Git atual do checkout principal que reconcilie os registros. A
documentação não declara branch, `HEAD`, remoto ou working tree atuais; a
verificação deve ser feita pelo GitKeeper antes de operações Git.

### 5. Limites da auditoria

O Arquiteto não executou build, CTest, teste manual, `file`, `ldd`, cálculo
de SHA-256, inspeção do pacote binário ou comandos Git. As evidências de
execução e publicação são atribuídas aos respectivos responsáveis nos
handoffs. O pacote documental é uma proposta de atualização, não prova de
aplicação ao checkout nem autorização para commit/push/tag/Release.
