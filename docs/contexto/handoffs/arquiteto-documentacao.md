# Handoff — Arquiteto de Documentação

- **Projeto:** JackCompiler
- **Repositório:** `slovich/JackCompiler`
- **Responsabilidade:** integração de contexto, consistência documental, rastreabilidade e preparação de transições entre frentes.
- **Atualização:** 07/12/2026
- **Fase consolidada:** encerramento técnico da distribuição Linux CLI 0.5 e preparação da Release agregadora CLI 0.55.

> Este handoff consolida a comunicação de encerramento fornecida pelo
> responsável em 06/12/2026 e os documentos da base `docs(8).zip`. Os
> resultados técnicos e as operações Git são registrados segundo sua
> proveniência; não foram reexecutados nem verificados diretamente pelo
> Arquiteto de Documentação.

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
