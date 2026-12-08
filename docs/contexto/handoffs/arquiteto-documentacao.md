# Handoff — Arquiteto de Documentação

- **Projeto:** JackCompiler
- **Repositório:** `slovich/JackCompiler`
- **Responsabilidade:** integração de contexto, consistência documental, rastreabilidade e preparação de transições entre frentes.
- **Atualização:** 08/12/2026
- **Fase consolidada:** homologação dos incrementos B e C do Assembler Hack, publicação da Release CLI 0.55 e preparação de um novo pacote Linux pós-Assembler ainda não publicado.

> As seções 1 a 6 preservam o registro histórico da distribuição Linux CLI
> 0.5 e da preparação proposta para CLI 0.55, com base na comunicação de
> 06/12/2026 e na base documental `docs(8).zip`. A seção 7 consolida a fase
> posterior do Assembler Hack. Os resultados técnicos e as operações Git
> são registrados segundo sua proveniência; não foram reexecutados nem
> verificados diretamente pelo Arquiteto de Documentação.

## 1. Papel e limites

O Arquiteto mantém a coerência entre estado, decisões, documentação
oficial e handoffs. Não implementa código, não executa testes técnicos,
não realiza operações Git e não declara publicação sem evidência do
GitKeeper.

## 2. Encerramento técnico Linux CLI 0.5

O responsável comunicou o encerramento da etapa técnica de preparação,
compilação, empacotamento e homologação da distribuição Linux da CLI 0.5.
O Analista Técnico emitiu parecer **FAVORÁVEL AO ENCERRAMENTO**, conforme
comunicação do responsável. O encerramento não representa conclusão do
desenvolvimento futuro do JackCompiler nem publicação oficial.

### 2.1 Origem e ambiente

- Tag de origem informada: `Versão_CLI_0.5`.
- Commit de origem informado: `23c14ddabaa35d5f1bcd5d05c92c583870867da0`.
- Ubuntu Server 24.04.5 LTS, AMD64/x86-64, em máquina virtual Oracle
  VirtualBox, instalação mínima sem GUI.
- GCC/G++ 13.3.0, CMake 3.28.3 e GNU Make 4.3.
- Configuração Release, `BUILD_GUI=OFF`,
  `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` e
  `BUILD_VMTRANSLATOR_TESTS=ON`.
- O responsável informou que não foi necessário modificar o código-fonte
  para compilar no Linux.

### 2.2 Compilação e testes

Build informado como aprovado. CTest **5/5 PASS**:

1. `comparadorxml_regression_tests`;
2. `vmtranslator_tests`;
3. `vmtranslator_functional_tests`;
4. `vmtranslator_cli_integration`;
5. `assemblypublisher_tests`.

`assemblypublisher_windows_tests` não se aplica à execução Linux. O
executável é ELF 64-bit x86-64, dinamicamente vinculado, sem dependência
dinâmica de Qt. A pugixml 1.16 é vinculada estaticamente. Requisitos ABI
identificados: `GLIBC_2.38` e `GLIBCXX_3.4.32` (também foi registrado
`CXXABI_1.3.9`). A homologação limita-se ao Ubuntu Server 24.04.5 LTS
AMD64/x86-64; não há homologação em outras distribuições.

### 2.3 Pacote produzido e verificado

Nome: `jack-cli-compiler-linux-x64.tar.gz`. Estrutura informada:

```text
jack-cli-compiler-linux-x64/
├── jack_cli
├── README.txt
├── docs/
│   └── manual-cli.md
└── licenses/
    ├── LICENSE
    ├── LICENSE.pt-BR
    └── pugixml-LICENSE.md
```

O responsável informou extração e teste fora da árvore original do
projeto, verificação de permissão de execução, execução de
`./jack_cli --help`, inicialização do menu interativo e comparação dos
hashes SHA-256 antes da compactação e após a extração, com valores
coincidentes. Os valores individuais não foram incluídos na comunicação inicial. O
SHA-256 do arquivo `.tar.gz`, fornecido posteriormente pelo responsável,
é `59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`. O GitKeeper deverá conferir esse valor contra
o arquivo real que será publicado.

A opção 8 usa `JACK_PROJECT_ROOT/tests/inputs` como caminho padrão. O
pacote não inclui `tests/inputs`; fora da árvore original, o usuário pode
fornecer um caminho absoluto externo contendo `validos/` e `invalidos/`.

## 3. Decisões e limites preservados

1. A distribuição atual é exclusivamente `.tar.gz`.
2. Não serão produzidos `.deb`, `.rpm` ou pacotes para Arch Linux nesta
   etapa. A exclusão desses formatos é decisão de escopo, não pendência.
3. Não haverá homologação em outras distribuições Linux. Essa atividade
   está fora do escopo por decisão expressa do responsável.
4. O instalador automatizado permanece aprovado como trabalho futuro,
   separado do pacote atual. `Makefile`, `makeinstall`, alvos `make
   install`, `make uninstall`, `make help` e configuração por `PREFIX`
   não estão implementados/validados como parte desta distribuição.
5. Não será investigada adicionalmente a relação entre a origem da CLI
   0.5 e correções posteriores da frente Assembly Hack / AssemblyPublisher.
   Isso foi expressamente retirado do escopo e não é pendência.
6. O encerramento técnico não equivale à publicação da GitHub Release.

## 4. Histórico documental e Git comunicado

O responsável informou que o GitKeeper comunicou a realização dos
seguintes commits documentais e o push para `origin/main`:

- `fbbe0f34ebb65cabfb7bdbbccce8ac6e30d82db7` —
  `docs: documentar distribuição Linux da CLI 0.5`;
- `9027b8f` — `docs: refinar documentação da CLI Linux 0.5`.

Esses dados são registrados como informação comunicada pelo GitKeeper;
o Arquiteto não verificou diretamente o histórico remoto. A tag
`Versão_CLI_0.5` não foi alterada. Não foi criada nova tag nem GitHub
Release até a comunicação de 06/12/2026.

A base `docs(8).zip` contém um handoff do Analista atualizado em
29/11/2026, que não contempla a etapa Linux concluída em 06/12/2026. O
parecer favorável do Analista é registrado neste handoff conforme a
comunicação do responsável, sem atribuir ao arquivo anterior conteúdo
que ele não contém. Se o Analista produzir um handoff atualizado, ele
poderá complementar a proveniência documental.

## 5. Próxima etapa — preparação da Release CLI 0.55

> **Registro histórico:** no momento desta seção, a publicação ainda estava pendente. A Release CLI 0.55 foi posteriormente publicada; o estado atualizado está na seção 8 deste handoff.

A Release **CLI 0.55** é a publicação agregadora dos pacotes Windows e
Linux. Ela reúne o pacote Windows já publicado na CLI 0.5 e o pacote
Linux cuja origem técnica e homologação permanecem identificadas como
CLI 0.5. A numeração 0.55 identifica a nova Release; não representa
recompilação nem nova homologação do binário Linux.

### 5.1 Assets e proveniência

| Plataforma | Asset | Proveniência/estado documentado |
|---|---|---|
| Windows | Pacote Windows já publicado na CLI 0.5 | O nome, a tag e o hash do asset devem ser confirmados pelo GitKeeper no GitHub. |
| Linux | `jack-cli-compiler-linux-x64.tar.gz` | Distribuição CLI 0.5, homologada no Ubuntu Server 24.04.5 LTS AMD64/x86-64. |

SHA-256 informado para o asset Linux:

`59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`

O valor foi fornecido posteriormente pelo responsável. Não foi
recalculado pelo Arquiteto de Documentação; o GitKeeper deverá calcular
o hash do arquivo efetivo e confirmar a correspondência antes de anexá-lo.

### 5.2 Procedimentos do GitKeeper

Sob autorização explícita do responsável, o GitKeeper deverá:

1. conferir branch, `HEAD`, working tree, staging e remoto;
2. confirmar os commits documentais comunicados e o estado da tag de
   origem `Versão_CLI_0.5`;
3. localizar e identificar o pacote Windows já publicado na CLI 0.5,
   registrando nome, URL, tag e SHA-256 do asset;
4. receber ou localizar o arquivo Linux real, calcular seu SHA-256 e
   compará-lo com o valor informado acima;
5. confirmar a tag de destino da Release CLI 0.55, sem presumir ou criar
   uma tag por inferência;
6. preparar título, descrição e metadados da Release, deixando clara a
   distinção entre a origem técnica CLI 0.5 dos pacotes e a identificação
   agregadora CLI 0.55;
7. indicar explicitamente que a homologação Linux se limita ao Ubuntu
   Server 24.04.5 LTS AMD64/x86-64;
8. publicar somente após autorização explícita do responsável;
9. retornar URL da Release, tag, nomes e hashes dos assets e evidências
   do resultado.

A Release CLI 0.55 não deve ser descrita como publicada antes da
confirmação do GitKeeper. O encerramento técnico Linux CLI 0.5 permanece
concluído e não deve ser reaberto por esta etapa. Não iniciar nesta
publicação a implementação do instalador automatizado nem homologação
em outras distribuições Linux.

## 6. Documentos de referência

- `docs/contexto/estado-atual.md` — fotografia e encerramento técnico.
- `docs/contexto/decisoes-e-pendencias.md` — decisões, escopo e próxima
  etapa.
- `docs/instalacao/instalacao-linux.md` — conteúdo do pacote, requisitos
  e instalador futuro.
- `docs/tecnico/testes.md` — build, CTest e validação após extração.
- `docs/contexto/handoffs/gitkeeper.md` — competências e limites do
  responsável pelo versionamento.

---

**Regra de integridade:** encerramento técnico Linux CLI 0.5 concluído
conforme comunicação do responsável; preparação/publicação da Release
agregadora CLI 0.55 pendente de conferência e autorização. Este handoff
não autoriza commit, tag, release ou push.


## 7. Assembler Hack — consolidação documental em 08/12/2026

### 7.1 Fontes e limites da consolidação

A atualização documental foi preparada com base:

- no handoff atualizado do Analista, especialmente seção 21;
- no handoff do Desenvolvedor, especialmente seções 3 a 7;
- no handoff do Testador, especialmente seções 17 a 19;
- no parecer final do Analista recebido pelo responsável em 08/12/2026;
- na especificação inicial do Assembler Hack;
- na base documental `JackCompiler_documentos_corrigidos.zip`, complementada
  pela árvore de documentos fornecida anteriormente.

Os handoffs do Analista, Desenvolvedor, Testador e demais especialistas
são de responsabilidade de seus respectivos agentes. **Não foram alterados
nesta atualização.** Os únicos handoffs editados por esta frente são:

- `docs/contexto/handoffs/arquiteto-documentacao.md`;
- `docs/contexto/handoffs/auditoria-documental.md`.

O Arquiteto não executou build, testes, inspeção de código em checkout ativo
ou operações Git. Os resultados técnicos são reproduzidos com a proveniência
atribuída aos agentes e ao responsável.

### 7.2 Estado consolidado da frente

- Incremento A: implementação incorporada como base de B/C; parecer
  independente **INCONCLUSIVO para homologação integral**; sem homologação
  isolada registrada.
- Incremento B corrigido: parecer independente **APROVADO** para o snapshot
  SHA-256 `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`;
  homologado pelo responsável em 08/12/2026.
- Incremento C corrigido: parecer independente **APROVADO, COM OBSERVAÇÃO
  RESIDUAL DOCUMENTADA** para o snapshot SHA-256
  `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`;
  homologado pelo responsável em 08/12/2026, com aceitação expressa de
  `OBS-C-002-TOCTOU`.
- C corrigido: Linux build PASS/CTest 8/8; Windows build PASS/CTest 9/9.
  A execução Windows foi realizada pelo responsável e sua transcrição foi
  fornecida ao Testador, sem logs brutos anexados ao pacote do Testador.
- `OBS-C-001` e `OBS-C-002-UNICODE` foram corrigidos e aprovados na
  reavaliação; `OBS-C-003` foi classificado como problema do script auxiliar.

A observação `OBS-C-002-TOCTOU` não foi corrigida nem declarada inexistente.
Os testes de Publisher passaram nos cenários executados, mas não houve
estresse concorrente capaz de demonstrar ausência absoluta da janela
potencial no Publisher Windows. Essa aceitação é decisão do responsável e
deve permanecer visível em documentação e materiais de release.

### 7.3 Limites de evidência a preservar

- CPU Emulator oficial e scripts `.tst`/`.cmp` não foram executados nas
  avaliações independentes A/B/C consolidadas.
- `Pong.hack` oficial não estava disponível para comparação.
- Evidência específica de execução de `DM` e `ADM` não foi localizada no
  handoff do Testador.
- GUI Qt ficou fora do escopo das avaliações do Assembler.
- Falhas físicas reais de disco/flush/fsync/close e estresse TOCTOU suficiente
  não foram executados.
- Cobertura exaustiva de todas as combinações de codificação e da gramática
  não foi demonstrada.
- O ZIP corrigido C não continha todos os fixtures `nand2tetris` necessários
  a `assembler_tests`; os fixtures foram complementados somente na cópia
  isolada de avaliação Linux.

### 7.4 Limpeza documental e estado do repositório

O responsável comunicou que todos os artefatos apontados na análise de
limpeza foram removidos, inclusive o diretório
`JackCompiler_IncrementoC_Windows/`. O Arquiteto não verificou diretamente
a árvore após a limpeza. O diretório `nand2tetris/` permanece como
consideração distinta: contém fixtures usados pelos testes e consta no
`.gitignore`, de modo que a reprodução de `assembler_tests` em clone limpo
precisa de uma estratégia de disponibilização desses arquivos.

A atualização documental foi preparada como pacote de substituição/revisão.
Não foi aplicada ao checkout, não houve commit, push, tag, release ou
publicação de pacote. O estado Git atual permanece a confirmar pelo
GitKeeper.

### 7.5 Documentos atualizados nesta entrega

A entrega documental contempla README, contexto operacional, estado atual,
decisões e pendências, índice dos handoffs, arquitetura, testes,
compilação, manual CLI, guia específico do Assembler e os dois handoffs sob
responsabilidade do Arquiteto. O documento da distribuição Linux CLI 0.5
recebeu esclarecimento de que o pacote é anterior ao Assembler. Os demais
handoffs foram preservados byte a byte.

### 7.6 Próxima transição

Após revisão e aprovação do responsável, o pacote deverá ser encaminhado ao
GitKeeper para comparação com o checkout real, integração preservando
alterações locais, revisão de links e `git diff --check`, inventário dos
fixtures ignorados e conferência do estado Git. A preparação de commit,
tag, release ou push depende de autorização explícita e deve ser tratada
como etapa separada.


## 8. Atualização de continuidade — CLI 0.55 e novo pacote Linux (08/12/2026)

### 8.1. Fontes incorporadas

- handoff atualizado do Desenvolvedor, com a preparação da distribuição
  Linux pós-Assembler e os resultados de build/CTest relatados;
- handoff atualizado do GitKeeper, com a publicação da Release CLI 0.55 e
  a abertura do novo ciclo de versionamento;
- arquivo complementar de relatório de preparação Linux fornecido pelo
  Desenvolvedor.

Os handoffs dos demais agentes não foram alterados. O Arquiteto não executou
build, testes, inspeção de binários ou operações Git.

### 8.2. Estado documental consolidado

A Release CLI 0.55 foi publicada como *pre-release*, tag `Versão_CLI_0.55`,
com assets Windows e Linux reaproveitados da distribuição CLI 0.5, anterior
ao Assembler. O novo TAR.GZ Linux pós-Assembler preparado em 08/12/2026 é
outro artefato, SHA-256
`f854e797837342987f4a0d87b6f2b10a7610ea3fa8704126aad5d93f8124420b`, e não
foi publicado em nova Release.

A nova build Linux foi relatada com CTest 8/8 após restauração local de três
fixtures Nand2Tetris ausentes do checkout. A extração do pacote e a execução
de `--help` e do menu foram verificadas pelo responsável; não há novo teste
funcional do binário extraído com arquivos de entrada.

### 8.3. Divergência de referências Git

O GitKeeper registra `9ba8cf2` como última fotografia comprovada de `main`
sincronizada com `origin/main` no ciclo anterior. O Desenvolvedor informa
que a cópia Linux foi atualizada de `origin/main` para o commit
`3e69cd25045feff4ab4c7e582b23590d67f6bf0b`. Os registros não incluem uma
fotografia posterior consolidada do checkout principal; portanto, não
atribuir a qualquer um desses hashes o estado atual do checkout sem nova
verificação pelo GitKeeper.

### 8.4. Próximas ações documentais e limites

- A documentação de instalação/testes deve distinguir a distribuição CLI 0.5
  histórica, o agregador CLI 0.55 publicado e o novo pacote Linux pós-Assembler
  ainda não publicado.
- Preservar os handoffs dos demais agentes byte a byte.
- Não afirmar nova publicação, tag, commit ou push para o ciclo atual.
- Antes de nova atualização documental após versionamento, solicitar ao
  GitKeeper uma fotografia Git atual e identificar os artefatos efetivamente
  destinados à próxima Release.
