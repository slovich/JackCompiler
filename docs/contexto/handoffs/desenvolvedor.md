# Handoff do Desenvolvedor — JackCompiler

**Data de atualização:** 08/12/2026 (inclui preparação da distribuição Linux)  
**Projeto:** JackCompiler  
**Repositório:** https://github.com/slovich/JackCompiler  
**Checkout local relatado:** `E:\Projetos\Compiladores\compilador`  
**Papel deste handoff:** continuidade do trabalho do Desenvolvedor responsável por implementação e integração.

---

## 1. Papel e limites deste handoff

Este documento transfere o contexto técnico e operacional necessário para a continuidade do trabalho **do Desenvolvedor** no projeto JackCompiler.

O agente destinatário deve atuar como Desenvolvedor: analisar requisitos e decisões aprovadas, inspecionar o código antes de modificá-lo, implementar incrementos autorizados, preparar entregas reproduzíveis e responder tecnicamente aos pareceres do Testador.

Este handoff **não substitui**:
- o handoff do Arquiteto de Documentação, responsável pela integração e consistência documental;
- o handoff e os relatórios do Testador, que registram a avaliação independente;
- as decisões do responsável pelo projeto.

Não assumir tarefas do Arquiteto de Documentação ou do Testador. Não declarar que uma avaliação independente foi executada pelo Desenvolvedor.

### Regras operacionais

- Não presumir implementação, requisito, decisão ou estado de repositório sem evidência.
- Antes de iniciar atividade dependente do histórico, consultar este handoff e os documentos/relatórios relevantes do projeto.
- Inspecionar a estrutura, o código e os testes vigentes antes de propor alterações.
- Trabalhar incrementalmente, com comandos pequenos e verificáveis.
- O usuário aplica as alterações e compila/testa em seu Windows 11; fornecer comandos claros e aguardar as saídas quando necessário.
- Não afirmar que comandos, builds ou testes foram executados se não foram.
- Não executar operações Git (commit, push, tag, release, reset ou equivalentes) sem autorização explícita.
- Não editar documentos sob responsabilidade do Arquiteto de Documentação por iniciativa própria.
- Não converter uma aprovação técnica do Testador em homologação do responsável, nem o inverso: são registros distintos.
- Quando um incremento chegar à etapa de avaliação, entregar ao Testador um pacote/snapshot identificado; preservar sua independência. Analisar os achados, corrigir somente após decisão/autorização pertinente e solicitar reavaliação quando aplicável.

---

## 2. Projeto e arquitetura — contexto conhecido

JackCompiler é um projeto acadêmico de compilador para a linguagem Jack, no contexto Nand2Tetris/UFMA.

Arquitetura conhecida:
- `core`: núcleo C++ independente de Qt;
- `cli`: interface de linha de comando sem dependência de Qt;
- `src`: GUI em Qt Widgets;
- `tests`: testes automatizados;
- `docs`: documentação do projeto.

Não inferir que análise semântica ou geração de código VM Jack estejam implementadas. A aprovação dos incrementos Assembler descritos neste documento não amplia o escopo do compilador Jack para essas funcionalidades.

Ambiente de desenvolvimento relatado:
- Windows 11;
- C++17;
- MinGW-w64 GCC 13.1.0 em `C:\Qt\Tools\mingw1310_64\bin`;
- CMake 3.30.5 em `C:\Qt\Tools\CMake_64\bin` (não disponível no PATH global);
- checkout em `E:\Projetos\Compiladores\compilador`.

O estado atual do checkout, branch, commits, tags e working tree **não foi verificado neste handoff**. Confirmar antes de qualquer operação que dependa deles.

---

## 3. Assembler Hack — histórico técnico

### 3.1 Incremento A

Escopo conhecido:
- parser, Code e Assembler;
- A-instructions numéricas;
- C-instructions;
- reconhecimento de L-instructions sem resolução de símbolos.

Validação registrada:
- build Windows/MinGW pelo responsável: PASS;
- avaliação Linux independente: CTest 6/6 PASS;
- `Add.asm`, `MaxL.asm`, `RectL.asm` e `PongL.asm` comparados às referências disponíveis e idênticos.

Parecer de homologação técnica integral: **INCONCLUSIVO**, pois faltavam avaliação independente Windows e execução no CPU Emulator oficial.

Observação técnica preservada: `Assembler::assemble()` escreve diretamente no `ostream` e pode deixar saída parcial após erro. A publicação de `.hack` deve proteger o destino; não alterar o contrato público do Assembler sem decisão específica.

### 3.2 Incremento B — resolução de símbolos

Especificação aprovada P-01 a P-07:
- gramática ASCII Hack convencional; primeiro caractere letra, `_`, `.`, `$` ou `:`; caracteres seguintes também podem ser dígitos;
- identificadores case-sensitive;
- rejeitar labels duplicados e colisões com símbolos predefinidos;
- label final permitido;
- referências só podem ser codificadas se o endereço estiver entre 0 e 32767;
- variáveis alocadas em RAM de 16 a 16383; esgotamento deve gerar erro;
- símbolo válido em `@NOME`, não predefinido e não declarado como label, é variável automática;
- primeiro erro interrompe o processamento; diagnóstico informa linha física;
- preservar interfaces públicas do Incremento A sempre que possível;
- tabela de símbolos Hack independente da linguagem Jack;
- equivalências de comp/commutatividade: `DM` equivalente a `MD`; `ADM` equivalente a `AMD`.

Defeito encontrado na primeira avaliação:
- `DEF-B-001`: `compact()` removia espaços internos de identificadores e aceitava `@FOO BAR` como `@FOOBAR`.
- Correção restrita a `core/src/assembler/assemblerparser.cpp` e `tests/assembler_tests.cpp`.

Snapshot corrigido avaliado:
- SHA-256: `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`

Validação independente final:
- Debian 13, GCC 14.2, CMake 3.31.6;
- CTest 6/6 PASS;
- requisitos P-01 a P-07, símbolos predefinidos, variáveis, limites, labels e referências avaliados;
- referências `Add`, `Max` e `Rect` idênticas;
- equivalências `MaxL`/`Max`, `RectL`/`Rect` e `PongL` avaliadas;
- `DEF-B-001` não reproduzido após a correção.

Limitações registradas pelo Testador:
- CPU Emulator oficial não executado;
- avaliação independente Windows não executada para B;
- referência oficial `Pong.hack` não disponível.

**Decisão de homologação do responsável:** em 08/12/2026, o usuário decidiu que o Incremento B pode ser considerado **homologado**. Esta decisão administrativa do responsável sucede a pendência de homologação formal registrada no parecer/handoff do Testador; não altera retroativamente o conteúdo nem o escopo da avaliação independente.

---

## 4. Incremento C — integração do Assembler à CLI

### 4.1 Escopo aprovado

- Integrar Assembler Hack ao executável `jack_cli`; não criar executável separado.
- Manter core C++17 sem Qt e CLI sem Qt.
- Fluxos separados: `--compile`, `--translate` e `--assemble`.
- Uso: `jack_cli --assemble caminho/Programa.asm`.
- Entrada `.asm`; saída `.hack` no mesmo diretório e com o mesmo nome-base.
- Um arquivo por execução; sem recursão ou lote.
- Preservar `--compile`, `--translate`, `--help` e menu interativo.
- Reutilizar `AssemblyPublisher`, evitando duplicação.
- Publicação protegida: montar integralmente antes de publicar; usar temporário; confirmar escrita e fechamento; substituir destino somente após preparação bem-sucedida.
- Em erro de entrada/montagem, não deixar `.hack` parcial quando não havia destino anterior.
- Se já existir destino, preservar o arquivo anterior diante de falha de montagem/gravação/publicação, na medida permitida pelo sistema de arquivos.
- Falha de publicação nunca deve reportar sucesso; limpar temporários.
- Mensagens claras e códigos de saída adequados a scripts.
- Cobrir CLI, caminhos com espaços, erros, destino existente, ajuda, argumentos, falhas injetadas e limpeza de temporários.
- Regressão de Assembler, AssemblyPublisher, VMTranslator, CLI, Comparador XML e demais testes.
- Não alterar GUI, VMTranslator, compilador Jack, semântica, geração VM Jack, batch ou standalone Assembler.

### 4.2 Implementação e artefatos

A implementação original:
- integrou `--assemble` ao `jack_cli`;
- montou em memória e só publicou em caso de sucesso;
- generalizou o publisher com sufixo de backup configurável;
- preservou o padrão VMTranslator `.bak.vmtranslator`;
- adotou `.bak.assembler` para Assembler;
- adicionou suíte de integração da CLI.

Snapshot original:
- `/mnt/data/JackCompiler_IncrementoC_snapshot.zip`
- SHA-256 `0257267b99692cb66dbac4d9a0f5b9587037566412ad8348b2a9094bcf2b6d05`

Patch original:
- `/mnt/data/JackCompiler_IncrementoC.patch`
- SHA-256 `a86d4b9b9f43099f3ec020a160b1dfd969a559d7935ab14ccf0d0672b533b5cb`

Relatório original do Desenvolvedor:
- `/mnt/data/RELATORIO_DESENVOLVEDOR_INCREMENTO_C.md`
- SHA-256 `bb1acb903b1e73483849cb01f73f8122c6187238fd9f28e5f6d30e149ec3bc38`

### 4.3 Achados da avaliação independente original

O Testador avaliou cópias isoladas, sem alterar produção ou executar Git.

Linux Debian 13:
- build PASS;
- CTest 7/7 PASS;
- harness caixa-preta 43/43 PASS;
- `Add`, `MaxL` e `RectL` idênticos às referências disponíveis;
- `PongL` produziu 27.483 instruções; `Pong.hack` oficial não estava disponível.

Windows 11:
- build PASS;
- CTest 8/8 PASS;
- testes de AssemblyPublisher e cenários CLI avaliados;
- falha identificada em `--compile` com caminho Unicode: `std::filesystem::filesystem_error`, exit 3, `Cannot convert character sequence: Illegal byte sequence`.
- A mesma limitação foi reproduzida no snapshot B aprovado, sendo classificada como preexistente ao Incremento C.

Observações registradas:
- `OBS-C-001`: `jack_cli --help extra` aceitava argumentos excedentes e retornava sucesso;
- `OBS-C-002-TOCTOU`: observação estática sobre janela TOCTOU na reserva/abertura do temporário do Publisher Windows;
- `OBS-C-003`: script auxiliar da avaliação Windows apresentava resumo `0 PASS; 0 FAIL`, apesar dos registros individuais e CTest estarem corretos (problema da ferramenta auxiliar).

O relatório independente original deu parecer **APROVADO COM RESSALVAS**.

### 4.4 Correções posteriores

A pedido do responsável, foram corrigidos:
1. `--help` passou a ser aceito somente sem argumentos excedentes; `--help extra` rejeita argumentos adicionais e retorna código 2.
2. O fluxo `--compile` no Windows passou a recuperar argumentos UTF-16, convertê-los para UTF-8 e construir caminhos por `std::filesystem::u8path`, removendo conversões estreitas problemáticas.

Arquivos alterados:
- `cli/src/compilador_vm_cli.cpp`;
- `CMakeLists.txt`;
- `tests/cli_arguments_unicode_integration.cmake` (novo).

Testes do Desenvolvedor em Linux após as correções:
- CTest 8/8 PASS.

Snapshot corrigido:
- `/mnt/data/JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002_snapshot.zip`
- SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`

Patch corrigido:
- `/mnt/data/JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002.patch`
- SHA-256 `391cafe7f6fe18d4d4f79c8f3a1fa26522e0f51b4e6a17a00f9455a0a310fbed`

Relatório de correções do Desenvolvedor:
- `/mnt/data/RELATORIO_DESENVOLVEDOR_CORRECOES_INCREMENTO_C.md`
- SHA-256 `a16d2c69fb0771797c56badf41f6830d02d9ae9029a359028d9744ae2a9490c2`

Build Windows local do responsável:
- configuração CMake com MinGW em `build-cli`: PASS;
- `cmake --build build-cli --target jack_cli -j 4`: PASS (`[100%] Built target jack_cli`).

### 4.5 Reavaliação independente do snapshot corrigido

O Testador reavaliou o snapshot corrigido:

Linux:
- build PASS;
- CTest 8/8 PASS;
- cenários de ajuda, Unicode, `--compile`, `--translate` e `--assemble` PASS.

Windows:
- build PASS;
- CTest 9/9 PASS;
- cenários de ajuda, caminhos/conteúdo Unicode, `--compile`, `--translate` e `--assemble` PASS.

Resultados:
- `OBS-C-001`: corrigido e validado PASS;
- `OBS-C-002-UNICODE`: corrigido e validado PASS;
- `OBS-C-002-TOCTOU`: permanece como observação estática residual sobre a reserva/abertura do temporário do Publisher Windows. O patch Unicode não modificou o Publisher. Os testes de Publisher passaram, mas não foi realizado teste de estresse capaz de demonstrar ausência absoluta da janela TOCTOU.
- `OBS-C-003`: questão da ferramenta auxiliar, não defeito do produto.

Limitações não executadas:
- GUI Qt (`BUILD_GUI=OFF`);
- CPU Emulator oficial e arquivos `.tst`/`.cmp`;
- referência oficial `Pong.hack` ausente;
- falhas físicas reais de disco/flush/fsync/close;
- teste de estresse específico para eliminar a incerteza TOCTOU;
- logs brutos da execução Windows corrigida não foram anexados ao pacote local do Testador; a evidência Windows foi transcrição de console fornecida pelo usuário.

Parecer final do Testador para o snapshot corrigido:
**APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA.**

O parecer é técnico e independente. O Testador não declarou homologação formal, não fez commit/tag/release e não alterou o código de produção.

### 4.6 Decisão de homologação do responsável — 08/12/2026

O responsável decidiu que o Incremento C pode ser considerado **homologado**, aceitando conscientemente a observação residual `OBS-C-002-TOCTOU`.

Registro correto da decisão:
- a homologação é do snapshot corrigido identificado pelo SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`;
- `OBS-C-001` e `OBS-C-002-UNICODE` foram corrigidos e passaram pela reavaliação independente;
- `OBS-C-002-TOCTOU` **não foi corrigida nem considerada inexistente**; permanece como risco/observação técnica documentada, cuja aceitação foi decidida pelo responsável;
- a homologação não significa que GUI Qt, CPU Emulator, falhas físicas de disco ou estresse TOCTOU tenham sido testados;
- a homologação não implica commit, push, criação de tag, publicação de release ou encerramento administrativo por operações Git.

### 4.7 Distinção obrigatória para evitar contradição com o Testador

Não reescrever o parecer do Testador como “aprovado sem ressalvas”. As duas afirmações abaixo coexistem sem contradição:

1. **Parecer do Testador:** Incremento C APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA (`OBS-C-002-TOCTOU`).
2. **Decisão do responsável:** Incremento C HOMOLOGADO, com aceitação explícita da observação residual.

Da mesma forma, o relatório/handoff do Testador pode registrar que a homologação formal estava pendente no momento de sua emissão. Este handoff registra a decisão posterior do responsável, em 08/12/2026. Não alterar nem atribuir ao Testador essa decisão.

---

## 5. Estado consolidado após decisão do responsável

| Incremento | Resultado técnico independente | Estado de homologação pelo responsável |
|---|---|---|
| Assembler A | INCONCLUSIVO para homologação integral | Não há homologação registrada neste handoff |
| Assembler B | APROVADO | **HOMOLOGADO em 08/12/2026** |
| Assembler C | APROVADO, com observação residual documentada | **HOMOLOGADO em 08/12/2026**, aceitando `OBS-C-002-TOCTOU` |

A homologação de B e C é uma decisão do responsável pelo projeto. Ela não altera o parecer técnico, as limitações, os hashes ou a autoria das avaliações independentes.

---

## 6. Situação operacional e próximos passos

- O usuário informou que aplicou o snapshot corrigido do Incremento C no checkout local e compilou o target `jack_cli` com sucesso usando MinGW.
- Não há confirmação neste handoff de que o snapshot B ou C tenha sido commitado, enviado ao remoto, etiquetado ou publicado como release.
- Não executar Git sem autorização explícita.
- O agente Testador anterior encerrou sua participação após entregar um handoff em 08/12/2026. O responsável pretende treinar um novo agente Testador.
- O novo Testador deverá receber o handoff e os relatórios anteriores, trabalhar em cópias isoladas, preservar independência, registrar comandos e resultados efetivamente executados e não realizar alterações no produto ou operações Git.
- A observação `OBS-C-002-TOCTOU` pode ser tratada futuramente em uma atividade técnica própria, se o responsável decidir. Sua aceitação para homologação não equivale a uma ordem de correção nem impede que seja revisitada.

Antes de iniciar um novo incremento:
1. confirmar qual é o escopo autorizado e se existe especificação aprovada;
2. consultar o Arquiteto de Documentação quando a atividade depender de decisões ou documentos de estado que não estejam disponíveis;
3. inspecionar o checkout atual e identificar precisamente a base de código;
4. apresentar diagnóstico e plano antes de alterações de maior impacto;
5. manter separadas implementação, validação do responsável, avaliação independente e homologação.

---

## 7. Referências documentais e artefatos

Documentos/artefatos relevantes mencionados no histórico:
- handoff do Testador entregue em 08/12/2026: `handoff_testador_jackcompiler_atualizado_2026-12-08_incremento_C.md`;
- relatório independente consolidado do Incremento C: `relatorio_independente_incremento_C_consolidado_2026-12-08.md`;
- snapshot B homologado: SHA-256 `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`;
- snapshot C homologado: SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`.

Os nomes acima identificam artefatos relatados no histórico. Não presumir que estejam presentes no checkout atual ou em um diretório local específico sem verificar.


---

## 8. Preparação e validação da distribuição Linux — 08/12/2026

### 8.1 Ambiente reaproveitado

A preparação da distribuição Linux foi realizada no ambiente de release anteriormente utilizado:

- Ubuntu Server 24.04.5 LTS, x86-64;
- GCC/G++ 13.3.0;
- CMake 3.28.3;
- GNU tar 1.35;
- usuário/host de acesso relatado: `slovich@192.168.2.7`;
- checkout: `/home/slovich/JackCompiler-0.5`.

O checkout Linux foi atualizado a partir de `origin/main`. O commit remoto confirmado após a atualização foi:

`3e69cd25045feff4ab4c7e582b23590d67f6bf0b`

A atualização exigiu preservar os arquivos `LICENSE` e `LICENSE.pt-BR` que existiam localmente antes da troca do checkout. O responsável realizou backup com hashes verificados e os arquivos passaram a estar disponíveis no checkout atualizado. O diretório antigo `package-linux/` foi preservado; o pacote anterior não foi sobrescrito.

Não houve commit, push, criação de tag ou publicação de GitHub Release nesta etapa.

### 8.2 Build Release atualizado

Foi criado um diretório de build isolado, sem reutilizar o executável antigo:

```bash
cmake -S . -B build-linux-release-atualizado \
  -DBUILD_GUI=OFF \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_ASSEMBLER_TESTS=ON \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_COMPILER=/usr/bin/c++

cmake --build build-linux-release-atualizado -j 4
```

A configuração CMake e a compilação concluíram com sucesso. Foram construídos `jack_cli`, `jack_core`, `comparadorxml_regression_tests`, `vmtranslator_tests`, `vmtranslator_functional_driver`, `assembler_tests` e `assemblypublisher_tests`.

#### Fixtures externos do Nand2Tetris

A primeira execução do CTest resultou em 7/8, pois o diretório `nand2tetris/` é ignorado pelo Git e não estava presente no checkout Linux. Faltavam os fixtures simbólicos:

- `nand2tetris/projects/6/max/MaxL.asm` — 371 bytes;
- `nand2tetris/projects/6/rect/RectL.asm` — 431 bytes;
- `nand2tetris/projects/6/pong/PongL.asm` — 155712 bytes.

O responsável transferiu esses três arquivos do ambiente Windows para o Ubuntu por meio de um TAR.GZ auxiliar, conferiu seu conteúdo e os extraiu na raiz do checkout. Os arquivos permaneceram como dados locais ignorados pelo Git; não foram incorporados ao produto nem ao pacote distribuído.

Após restaurar os fixtures, foi repetida a suíte:

```bash
ctest --test-dir build-linux-release-atualizado --output-on-failure
```

Resultado final observado:

- 8/8 testes PASS;
- 100% dos testes aprovados;
- tempo total informado pelo CTest: 0,54 s.

Testes aprovados:
1. `comparadorxml_regression_tests`;
2. `vmtranslator_tests`;
3. `vmtranslator_functional_tests`;
4. `vmtranslator_cli_integration`;
5. `cli_arguments_unicode_integration`;
6. `assemblypublisher_tests`;
7. `assembler_cli_integration`;
8. `assembler_tests`.

Esse resultado é a validação local do build Linux atualizado para a preparação do pacote. Não substitui a avaliação independente do Testador nem amplia o escopo de homologação já registrado.

### 8.3 Conteúdo e staging da distribuição

Foi preparado staging isolado em:

`/home/slovich/package-linux-atualizado/jack-cli-compiler-linux-x64/`

Estrutura do pacote:

```text
jack-cli-compiler-linux-x64/
├── jack_cli
├── README.txt
├── docs/
│   ├── manual-cli.md
│   └── assembler-cli.md
└── licenses/
    ├── LICENSE
    ├── LICENSE.pt-BR
    └── pugixml-LICENSE.md
```

Origem dos arquivos:
- executável: `build-linux-release-atualizado/jack_cli`;
- manual geral: `docs/usuario/manual-cli.md`;
- manual do Assembler: `docs/assembler-cli.md`;
- licenças: `LICENSE`, `LICENSE.pt-BR` e `third_party/pugixml/LICENSE.md`;
- `README.txt`: criado especificamente para a distribuição, descrevendo plataforma, conteúdo, extração, modos CLI e a observação residual `OBS-C-002-TOCTOU`.

Os documentos oficiais existentes no repositório não foram alterados para esta tarefa. O pacote não inclui os fixtures locais `nand2tetris/`.

### 8.4 Verificação do executável

O executável do staging foi inspecionado com `file` e `ldd`.

Resultado de `file`:
- ELF 64-bit LSB PIE;
- arquitetura x86-64;
- dinamicamente ligado;
- interpretador `/lib64/ld-linux-x86-64.so.2`.

Dependências dinâmicas resolvidas no Ubuntu:
- `libstdc++.so.6`;
- `libm.so.6`;
- `libgcc_s.so.1`;
- `libc.so.6`;
- `linux-vdso.so.1` e o interpretador ELF do sistema.

Nenhuma dependência Qt foi identificada. Nenhuma dependência dinâmica apareceu como não resolvida.

O README declara que o ambiente de build validado foi Ubuntu Server 24.04.5 LTS e que o funcionamento em outras distribuições Linux não foi homologado.

### 8.5 TAR.GZ produzido

Arquivo gerado:

`/home/slovich/JackCompiler-0.5/package-linux/jack-cli-compiler-linux-x64-atualizado.tar.gz`

- tamanho observado: 467 KB;
- SHA-256 observado:

`f854e797837342987f4a0d87b6f2b10a7610ea3fa8704126aad5d93f8124420b`

O conteúdo do arquivo foi listado com `tar -tzf` e correspondeu à estrutura de staging descrita acima.

O TAR.GZ anterior, `package-linux/jack-cli-compiler-linux-x64.tar.gz`, foi preservado. O novo arquivo foi criado com nome distinto.

### 8.6 Validação do pacote extraído

O TAR.GZ foi extraído em diretório limpo:

`/home/slovich/teste-pacote-jack-atualizado/jack-cli-compiler-linux-x64/`

No conteúdo extraído, o responsável executou:

```bash
./jack_cli --help
```

A ajuda foi exibida corretamente, incluindo os modos:
- `--compile`;
- `--translate`;
- `--assemble`;
- `--help`.

Em seguida, executou `./jack_cli`. O menu principal foi exibido e o programa aguardou a seleção de uma opção. A saída pelo menu foi solicitada ao responsável após a confirmação visual do menu.

Assim, foram observados como PASS:
- extração do TAR.GZ;
- inicialização do executável extraído;
- exibição da ajuda;
- exibição do menu interativo.

Não foi realizado, nessa validação de distribuição, um novo cenário funcional de compilação/tradução/montagem com arquivos de entrada; os testes automatizados da build cobriram as integrações CLI correspondentes.

### 8.7 Transferência para o Windows

O responsável informou que concluiu a cópia do TAR.GZ para a pasta compartilhada `Downloads` do VirtualBox, configurada no host Windows como:

`C:\Users\Raniere\Downloads`

O comando Linux indicado para a cópia foi:

```bash
cp ~/JackCompiler-0.5/package-linux/jack-cli-compiler-linux-x64-atualizado.tar.gz \
  /media/sf_Downloads/
```

O responsável confirmou que a transferência foi concluída. Não há registro de uma segunda verificação criptográfica do arquivo já no Windows; o hash acima corresponde ao arquivo gerado no Ubuntu.

### 8.8 Estado e limites da entrega

**Estado:** preparação e validação local do pacote Linux concluídas em 08/12/2026.

O pacote está pronto para ser encaminhado à etapa de avaliação ou distribuição definida pelo responsável. Isso não equivale a publicação formal de release no GitHub, criação de tag, commit ou push.

A homologação do Incremento C permanece vinculada ao snapshot corrigido de SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`, com aceitação explícita da observação residual `OBS-C-002-TOCTOU`. A preparação do pacote não corrige nem elimina essa observação.

As limitações previamente registradas para a homologação permanecem: GUI Qt fora do escopo da avaliação, CPU Emulator oficial e arquivos `.tst`/`.cmp` não executados, referência oficial `Pong.hack` ausente, falhas físicas reais de armazenamento não simuladas e teste de estresse específico para a janela TOCTOU não realizado.

O hash do TAR.GZ identifica o artefato de distribuição Linux produzido nesta etapa; não deve ser confundido com o hash do snapshot-fonte homologado do Incremento C.

---

**Fim do handoff do Desenvolvedor.**
