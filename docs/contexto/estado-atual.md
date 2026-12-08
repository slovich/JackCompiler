# Estado atual do JackCompiler

> Documento histórico atualizado em 08/12/2026. As seções iniciais preservam a fotografia de 20/11/2026 e não representam o checkout atual. O estado funcional mais recente do Assembler está consolidado na seção final com base nos handoffs dos agentes e na decisão comunicada pelo responsável. Branch, `HEAD`, working tree, staging, tags e remotos não foram verificados nesta atualização; o GitKeeper deverá confirmá-los antes de qualquer operação Git.

## Identificação

- Projeto: JackCompiler.
- Repositório: `https://github.com/slovich/JackCompiler`.
- Branch examinada: `main`.
- Branch remota: `origin/main`.
- Commit: `db2c2726526160a158a4a2579f9ebf74df7edefa`.
- Mensagem: `docs: restore README and refine build documentation`.
- Estado reportado pelo Git na coleta de 20/11/2026: `main...origin/main`, sem alterações locais.
- Contexto acadêmico: disciplina de Compiladores, Engenharia da Computação, UFMA.
- Linguagem de implementação: C++17.
- Interface gráfica: Qt Widgets.
- Sistema de build: CMake.

## Estrutura de alvos

O `CMakeLists.txt` declara:

- `jack_core`: biblioteca estática com lexer, parser, AST e geradores XML.
- `jack_cli`: aplicação de terminal vinculada a `jack_core`, sem dependência Qt.
- `compilador`: aplicação GUI criada quando `BUILD_GUI` está habilitado; depende de Qt Widgets e Qt Xml.
- `BUILD_GUI` tem valor padrão `ON`.
- O CMake procura Qt 6 ou Qt 5, componentes Widgets e Xml, quando a GUI está habilitada.
- `JACK_PROJECT_ROOT` é definido como macro de compilação para `jack_cli`, com valor igual a `CMAKE_CURRENT_SOURCE_DIR`.

Não há, no CMake examinado, `enable_testing()`, `include(CTest)`, `add_test()` ou `BUILD_TESTING`. Portanto, não há integração CTest configurada nesse arquivo.

## Funcionalidades confirmadas

### Lexer
A interface pública verificada de `AnalisadorLexico` é:

`bool analisar(std::vector<Token>& tokens, std::string& erro) const;`

### Parser e AST
A interface pública verificada do parser é:

`SyntaxResult analisar();`

O resultado diferencia sucesso e falha (`SyntaxSuccess` / `SyntaxFailure`). Em caso de sucesso, o parser constrói um `ProgramNode` e transfere para ele a classe analisada. O método também rejeita tokens remanescentes após o fim da classe.

A inspeção de `compileExpression()` confirmou construção binária acumulando o lado esquerdo, com associatividade à esquerda e sem níveis separados de precedência para os operadores binários.

`registrarErro()` preserva a primeira falha sintática registrada. Não foi identificada recuperação sintática nas evidências examinadas.

### XML
Os geradores do core retornam `std::string`:
- `GeradorXmlLexico::gerar(const std::vector<Token>&)`
- `GeradorXmlSintatico::gerar(const ProgramNode&)`

As interfaces examinadas não dependem de tipos Qt.

### GUI
No método `on_pushButton_selecionar_clicked()`:
1. limpa estado e resultados sintáticos anteriores;
2. verifica se há arquivo selecionado;
3. abre e lê o arquivo;
4. executa análise léxica;
5. em caso de falha léxica, informa o erro e encerra o fluxo;
6. em caso de sucesso, atualiza tokens, resumo, código e habilita exportação lexical;
7. executa análise sintática;
8. no sucesso, guarda a AST, gera XML sintático, atualiza a visualização XML e constrói a árvore;
9. habilita a aba sintática e a exportação sintática.

A árvore sintática da GUI é construída lendo o XML sintático com `QXmlStreamReader` e preenchendo um `QStandardItemModel`. Portanto, a visualização hierárquica é derivada do XML, não construída diretamente percorrendo a AST.

### CLI — opção 8: testes funcionais classificados
`Application::executarTestes()`:
- usa `JACK_PROJECT_ROOT/tests/inputs` como diretório padrão;
- aceita outro diretório; caminhos relativos são resolvidos em relação à raiz do projeto;
- exige os subdiretórios `validos` e `invalidos`;
- enumera arquivos regulares `.jack` diretamente em cada pasta;
- ordena os caminhos;
- executa análise léxica e, se esta passar, análise sintática;
- considera aprovado um arquivo de `validos` quando ambas as análises passam;
- considera aprovado um arquivo de `invalidos` quando a análise léxica ou a sintática falha;
- contabiliza aprovados, reprovados e erros de execução.

Inventário observado em `tests/inputs`:
- `validos`: 8 arquivos `.jack`.
- `invalidos`: 9 arquivos `.jack`.

### CLI — opção 9: processamento em lote
`Application::testarArquivosEmLote()` solicita caminho absoluto e chama `TestadorLote::executar()`.

O `TestadorLote`:
- exige caminho absoluto;
- valida existência e diretório;
- considera arquivos regulares com extensão exata `.jack` diretamente no diretório, sem recursão;
- ordena os arquivos;
- distingue arquivos encontrados de arquivos efetivamente processados;
- trata erros de leitura, léxicos e sintáticos separadamente;
- só executa análise sintática quando a análise léxica passa;
- apresenta o primeiro erro identificado em cada etapa conforme o comportamento implementado.

A opção 9 não usa a classificação prévia `validos`/`invalidos`.

## Inventário documental observado

Na coleta de 20/11/2026 foram listados sete arquivos sob `docs/`:

- `docs/desenvolvimento/uso-de-inteligencia-artificial.md`
- `docs/instalacao/compilacao.md`
- `docs/tecnico/arquitetura.md`
- `docs/tecnico/linguagem-jack.md`
- `docs/tecnico/testes.md`
- `docs/usuario/manual-cli.md`
- `docs/usuario/manual-gui.md`

O README principal está na raiz. `docs/contexto/` não apareceu na listagem dessa coleta; este pacote propõe criá-la sem alterar ou mover a documentação existente.

## Atualização após a etapa de geração de código VM

**Data de referência:** 21/11/2026.

Esta seção atualiza a fotografia documental inicial de 20/11/2026 com os resultados apresentados nos relatórios de validação da SymbolTable, do VMWriter e do VMCodeGenerator.

### Componentes implementados

| Componente | Estado registrado |
|---|---|
| Lexer | Implementado |
| Parser | Implementado |
| AST | Implementada |
| SymbolTable | Implementada; validação comportamental aprovada em 8/8 cenários |
| VMWriter | Implementado; validação comportamental aprovada em 14/14 cenários |
| VMCodeGenerator | Implementado e validado no escopo definido |
| Geradores XML | Implementados |
| Integração CLI/VM | Validada nos cenários apresentados |

### Validação funcional do Project 11

O encerramento da etapa de geração de código VM registrou os seguintes resultados:

- Seis programas oficiais compilados com sucesso: Seven, ConvertToBin, Square, Average, Pong e ComplexArrays.
- Seis programas com funcionalidades principais validadas no escopo dos testes.
- Seis diretórios processados.
- Onze arquivos VM gerados.
- 2.396 linhas de código VM submetidas à inspeção textual.

Os resultados foram obtidos em testes envolvendo o VM Emulator desktop e o emulador online oficial do Nand2Tetris.

### Limitações e ressalvas conhecidas

**Square — redimensionamento:** o redimensionamento pelas teclas X e Z não funcionou. O mesmo comportamento foi reproduzido utilizando o compilador oficial no mesmo emulador. Não há evidência suficiente para atribuir essa ocorrência ao JackCompiler.

**VM Emulator desktop:** foram observadas inconsistências na interação por teclado. A causa não foi determinada. As características do ambiente utilizado permanecem registradas no relatório de validação, sem atribuição causal à JVM, ao Java ou ao sistema operacional.

**`pointer 0`:** a hipótese de perda de contexto em chamadas encadeadas de métodos permanece como registro investigativo histórico, sem defeito confirmado.

### Alcance da aprovação

A etapa de geração de código VM foi encerrada com aprovação nos cenários apresentados. Não foram identificadas correções obrigatórias com base nas evidências disponíveis.

A aprovação não representa prova exaustiva de correção para todas as construções da linguagem Jack. Permanecem fora do alcance da validação a cobertura integral da linguagem, a ausência de regressões em programas não testados e a exaustividade dos cenários de chamadas, objetos, arrays e strings.

Os resultados do emulador online foram relatados pelo desenvolvedor e não reproduzidos pessoalmente pelo Testador nesta conversa. Essa origem deve ser preservada ao citar tais evidências.

### Referências de validação

Os resultados acima estão fundamentados nos seguintes registros:

- Relatório de validação da SymbolTable — 20/11/2026.
- Relatório de validação técnica do VMWriter — 20/11/2026.
- Parecer final de validação do VMCodeGenerator e integração CLI/VM — etapa encerrada.

Esta atualização substitui a classificação anterior de geração VM como funcionalidade não implementada. A fotografia inicial de 20/11/2026 permanece preservada como registro histórico, mas não representa o estado posterior à conclusão da etapa de geração VM.

## Formalização da frente UX Designer

**Data de referência:** 22/11/2026.

Foi formalizada uma frente especializada de UX Designer, responsável pelo estudo e pela especificação da experiência de uso da interface gráfica do JackCompiler.

Seu escopo compreende:

- organização visual da interface;
- navegação e hierarquia das informações;
- fluxos de interação;
- estados visuais e feedback ao usuário;
- responsividade;
- integração visual de funcionalidades disponibilizadas pelo `jack_core`, quando sua disponibilidade estiver confirmada.

A atuação do UX Designer é de estudo e especificação. Não inclui implementação de código de produção, alteração da arquitetura do núcleo ou da CLI, nem aprovação autônoma de decisões visuais.

As propostas produzidas por essa frente não devem ser interpretadas como funcionalidades implementadas ou decisões aprovadas. Após aprovação do responsável pelo projeto, as especificações devem ser encaminhadas ao Analista, que ficará responsável por formalizar requisitos e critérios de aceitação para as etapas posteriores.

Esta formalização registra uma organização de trabalho do projeto. **Não documenta alteração implementada na GUI**, nem confirma que as oportunidades de melhoria identificadas pelo UX Designer já tenham sido incorporadas ao software.


## Atualização de estado — Comparador XML e regressão funcional

**Data de referência:** 28/11/2026.

Esta seção atualiza a fotografia histórica de 20/11/2026 e os registros
posteriores de geração VM. O estado de branch, commit e working tree
continua sujeito à conferência do GitKeeper no checkout vigente.

### Comparador XML

O Comparador XML foi implementado no `jack_core` e integrado ao menu
interativo da CLI. Os principais arquivos registrados são:

- `core/include/jack/xml/comparadorxml.h`;
- `core/src/xml/comparadorxml.cpp`;
- `cli/include/jack/cli/application.h`;
- `cli/src/application.cpp`;
- `third_party/pugixml/`, com pugixml 1.16.

A dependência é disponibilizada pelo alvo estático `jack_pugixml` e
vinculada privadamente ao `jack_core`. Os tipos pugixml não são expostos
na interface pública do comparador. A opção CMake
`BUILD_XML_COMPARATOR_REGRESSION_TESTS`, desativada por padrão, habilita
o alvo `comparadorxml_regression_tests` e seu registro no CTest.

A comparação é estrutural e oferece duas modalidades:

- XML léxico, com raiz esperada `<tokens>`;
- XML sintático, com raiz esperada `<class>`.

São considerados a hierarquia e a ordem dos elementos, atributos e
conteúdo textual. A ordem textual dos atributos não é significativa.
Somente whitespace estrutural entre elementos pode ser ignorado; o
conteúdo textual dos nós terminais é preservado integralmente.
Comentários, declaração XML e instruções de processamento são
desconsiderados. DTD efetivo é rejeitado e recursos externos não são
resolvidos.

A interface final da CLI disponibiliza:

- **opção 10 — Comparar XML léxico**;
- **opção 11 — Comparar XML sintático**.

Cada operação solicita o caminho do XML de referência e o caminho do
XML gerado. Os arquivos podem estar em diretórios distintos e não
precisam compartilhar nomes. A proposta anterior de comando externo
`compare-xml`, comparação por diretórios e processamento em lote foi
substituída pela interface interativa aprovada pelo responsável; essas
alternativas não constituem pendências.

As exportações da CLI sugerem nomes distintos: `Nome_lexico.xml` e
`Nome_sintatico.xml`, evitando colisão entre os documentos.

### Validação registrada em 28/11/2026

- DEF-XML-01 — nomes distintos dos XML exportados: aprovado.
- DEF-XML-02 — distinção entre DTD efetivo e a sequência textual em
  comentário/CDATA: aprovado.
- Testes automatizados: quatro casos de regressão reunidos no alvo
  `comparadorxml_regression_tests`; CTest apresentou 1/1 teste aprovado.
- Avaliação funcional do comparador: opções 10 e 11, equivalência de
  ArrayTest, caminhos com espaços, arquivos inexistentes, diretório no
  lugar de arquivo, XML malformado, raiz incompatível, retorno ao menu,
  repetição das exportações e falha real de permissão de leitura foram
  aprovados nos cenários reportados.
- Distribuição Windows: pacote com `jack_cli.exe` e
  `libwinpthread-1.dll` executado em outro Windows 11 sem Qt, CMake ou
  MinGW instalados. A aprovação se limita ao ambiente testado.
- Regressão VM W-12: seis projetos oficiais compilados, com 11 arquivos
  Jack processados e 11 arquivos VM gerados. Os seis programas tiveram
  resultado funcional positivo no escopo observado. Square movimentou-se,
  mas não redimensionou; o mesmo comportamento havia sido reproduzido
  com o compilador oficial e não foi classificado como defeito confirmado
  do JackCompiler.
- W-13: falha real de permissão de leitura identificada para o XML
  gerado; o mesmo cenário não foi demonstrado para o XML de referência.

A proveniência dos testes Windows deve ser preservada conforme o
handoff do Testador: os cenários W-00 a W-13 foram executados pelo
responsável e apresentados ao Testador por transcrições, saídas e
evidências, que fundamentaram o parecer consolidado. Não atribuir
automaticamente a execução direta ao Testador.

### Portabilidade da CLI Windows

A configuração do CMake aplica `-static-libgcc` e
`-static-libstdc++` exclusivamente ao alvo `jack_cli`, em builds Windows
com compilador GNU/MinGW. A dependência `libwinpthread-1.dll` permanece
externa e deve acompanhar o executável. O procedimento de release exige
inspecionar as flags de link, as DLLs importadas e testar o pacote em
Windows independente sem MinGW disponível.

### Situação de implementação e publicação

O handoff atualizado do Desenvolvedor declara concluídas a
implementação do Comparador XML, as correções DEF-XML-01/02, a
readequação da interface e a avaliação independente, sem pendência de
código identificada para essa fase.

O mesmo handoff registra que não foram realizados commit, tag, release
ou push. Essa informação descreve a etapa reportada e não substitui a
conferência do estado Git atual. Antes da publicação, o GitKeeper deve
verificar branch, HEAD, working tree, diff e staging, separar as
alterações por escopo e solicitar autorização conforme o protocolo do
projeto.


## Atualização de estado — VMTranslator Parte 1 e Parte 2 (29/11/2026)

Esta atualização complementa a fotografia anterior e registra o estado
documentado após a conclusão da integração final da VMTranslator. Ela
não substitui a verificação do checkout, da branch ou das referências
Git pelo GitKeeper.

### Funcionalidade disponível

O núcleo `jack_core` contém os componentes `VMParser`,
`AssemblyCodeWriter` e `VMTranslator`, responsáveis por interpretar
comandos da linguagem VM, emitir Assembly Hack e coordenar a tradução
de uma unidade. A CLI disponibiliza o fluxo não interativo
`--translate`, separado do fluxo `--compile` (Jack → VM).

A entrada de `--translate` pode ser:

- um arquivo `.vm` individual; ou
- um diretório cujos arquivos `.vm` diretamente contidos formam uma
  única unidade de tradução.

A coleta em diretórios é não recursiva e considera a extensão `.vm` em
minúsculas. Os arquivos são ordenados deterministicamente pelo nome
nativo. A pré-análise global ocorre antes da emissão, permitindo
verificar definições e referências entre arquivos.

### Bootstrap, saída e publicação

- Arquivo individual: Bootstrap desativado, inclusive para um arquivo
  chamado `Sys.vm`.
- Diretório: Bootstrap ativado somente quando `Sys.vm` existe
  diretamente no nível superior; ocorrência em subdiretório não ativa
  Bootstrap.
- Arquivo individual: gera `<nome-base>.asm` no mesmo diretório.
- Diretório: gera `<nome-do-diretório>.asm` dentro do próprio diretório.
- A publicação reutiliza `AssemblyPublisher`. Erros de leitura, parsing,
  pré-análise ou emissão interrompem o fluxo antes da publicação; os
  cenários avaliados de falha preservam o destino anterior.

O fluxo Jack → VM (`--compile`) foi preservado nos cenários de regressão
avaliados. A geração VM Jack → VM e a tradução VM → Assembly Hack são
funcionalidades distintas.

### Avaliação e encerramento do Incremento 06

O Testador avaliou o snapshot
`source(7)_incremento06_cli_integracao(2).zip`, SHA-256
`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.

Resultados registrados:

- Build e CTest Linux independentes: **5/5 PASS**.
- CTest Windows: **6/6 PASS**, conforme transcrição fornecida pelo
  responsável; não foi execução Windows direta do Testador.
- Matriz CLI-06-01 a CLI-06-17: aprovada, com ressalva de plataforma em
  CLI-06-15.
- Project 08: **6/6 PASS**.
- Regressão Project 07: **5/5 PASS**.
- Caminhos Unicode e espaços no Windows: validados pelo responsável.
- Project 07 e Project 08 foram executados em emulador Hack independente,
  não no Hack CPU Emulator oficial; resultados comparados com os
  arquivos `.cmp` oficiais.

O parecer independente é **APROVADO COM RESSALVAS**. A ressalva
CLI-06-15 significa que o fault injection integrado à CLI foi
reproduzido em Linux, mas não repetido no Windows; os testes nativos do
AssemblyPublisher passaram no CTest Windows. As evidências Windows e a
validação de caminhos Unicode foram fornecidas pelo responsável. A
mensagem de console Windows apresentou acentuação corrompida, sem
impedir a tradução ou publicação.

O responsável decidiu expressamente pelo **encerramento formal do
Incremento 06 em 29/11/2026**, restrito ao snapshot e ao escopo avaliados.
A decisão preserva as ressalvas e não certifica alterações posteriores.

### Situação Git

O handoff do Desenvolvedor registra que não houve commit, tag, release
ou push nesta etapa. Essa informação deve ser tratada como estado
relatado da fase, não como verificação do checkout atual. A situação
vigente deve ser conferida pelo GitKeeper antes de qualquer publicação.

### Referências

- `docs/contexto/handoffs/desenvolvedor.md`, seção 21.
- `docs/contexto/handoffs/testador.md`, seções 13 a 16.
- Relatório independente do Incremento 06 em
  `docs/contexto/handoffs/relatorios/`.

## Atualização posterior — AssemblyPublisher e conformidade da Assembly Hack (29/11/2026)

Esta seção registra uma atividade posterior ao encerramento formal do
Incremento 06. Ela não reabre nem altera retroativamente o encerramento
registrado acima, que permanece limitado ao snapshot
`source(7)_incremento06_cli_integracao(2).zip`.

### Correções posteriores

A revisão de versionamento identificou lacunas na implementação POSIX
original do `AssemblyPublisher`: ausência de rollback automático após
falha na segunda movimentação, criação de temporário sem reserva
exclusiva demonstrada e vulnerabilidade a sobrescritas concorrentes nos
caminhos de destino e backup. A avaliação independente da primeira
correção (v1) ainda identificou os defeitos `DEF-POSIX-01`,
`DEF-POSIX-02` e `DEF-POSIX-03`; por isso, a v1 não foi considerada
suficiente.

A estratégia v2 passou a restringir a publicação POSIX com garantia
forte ao Linux. Nessa plataforma, utiliza `renameat2(...,
RENAME_NOREPLACE)` nas movimentações relevantes, busca nomes alternativos
para backups ocupados e cria o temporário com `open()` e
`O_CREAT | O_EXCL`, mantendo o descritor aberto durante a escrita. O
fluxo realiza `write()`, trata `EINTR`, executa `fsync()` do arquivo e
fecha o descritor. Sistemas POSIX não Linux falham explicitamente com
`ENOTSUP`, sem fallback de publicação considerado inseguro.

A v2.1 corrigiu uma chave excedente em `cli/src/compilador_vm_cli.cpp`,
sem alterar a estratégia do `AssemblyPublisher`. A v2.2 corrigiu a forma
Assembly Hack emitida para `add`; a v2.3 corrigiu também `and` e `or`.
As formas emitidas na v2.3 são:

| Operação VM | Assembly Hack emitida |
|---|---|
| `add` | `M=D+M` |
| `and` | `M=D&M` |
| `or` | `M=D|M` |

### Candidata v2.3 e evidências

A candidata avaliada foi
`JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`,
SHA-256
`26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.
A comparação direta v2.2 × v2.3 identificou quatro arquivos de
código/teste modificados, sem remoção de arquivos. Os arquivos de
produção `cli/include/jack/cli/assemblypublisher.h` e
`cli/src/assemblypublisher.cpp` permaneceram byte a byte idênticos entre
v2.2 e v2.3.

O Testador executou build e CTest Linux independentes: **5/5 PASS**,
incluindo `assemblypublisher_tests`. A tradução dos cinco programas do
Project 07 e a execução dos scripts `.tst` na IDE online oficial do
Nand2Tetris também resultaram em **5/5 PASS**, com Diff Tables
coincidentes com os arquivos `.cmp`. A execução Windows dos cinco
programas e as evidências da IDE online foram fornecidas pelo
responsável e analisadas pelo Testador; não equivalem a build/CTest
Windows independentes do Testador.

O responsável realizou build Windows com MinGW GCC 13.1.0, mas a
configuração então utilizada não registrou testes (`No tests were
found`), pois a opção de habilitação da suíte não estava ativa. Esse
resultado não é aprovação nem reprovação de CTest Windows. Em uma fase
anterior, a v2.1 teve CTest Windows 6/6 informado pelo responsável; essa
evidência pertence àquela versão e não substitui a validação
independente da v2.3.

### Parecer e estado de validação

O parecer independente da v2.3 é **INCONCLUSIVO para o pacote
completo**. As correções `add`, `and` e `or` foram confirmadas nos
cenários avaliados; não foi identificado novo defeito de produção nessa
frente. A inconclusão decorre das validações ainda pendentes do
`AssemblyPublisher` e da plataforma Windows.

Os testes dinâmicos extensos do `AssemblyPublisher` executados na v2.1
não foram repetidos na v2.3. Não atribuir automaticamente à v2.3 os
resultados específicos daquela matriz. Permanecem pendentes o build e
CTest Windows/MinGW independentes, a regressão dinâmica Windows do
`AssemblyPublisher` e a decisão sobre repetir ou vincular formalmente à
v2.3 as evidências dinâmicas POSIX anteriores.

Permanecem também as limitações explicitadas para a estratégia POSIX:

- após o fechamento do descritor temporário e antes da publicação, um
  agente com permissão de escrita no diretório pode substituir o
  pathname temporário; a estratégia pressupõe diretório de publicação
  confiável e controlado pelo usuário/processo;
- não há `fsync()` explícito do diretório pai após a renomeação, portanto
  não se promete durabilidade da entrada do diretório após queda de
  energia;
- a implementação POSIX não Linux não foi validada em macOS/BSD e
  retorna `ENOTSUP` por decisão explícita de não oferecer fallback
  inseguro.

A candidata v2.3 permanece uma candidata à revisão, não uma versão
homologada integralmente. Os handoffs consultados não registram commit,
tag, release ou push associados a essa candidata. O estado Git atual
continua dependendo de verificação pelo GitKeeper.

### Referências de rastreabilidade

- Handoff do Desenvolvedor: `docs/contexto/handoffs/desenvolvedor.md`,
  seção 32.
- Handoff do Testador: `docs/contexto/handoffs/testador.md`, seção
  “Nova fase — Avaliação independente AssemblyPublisher / VMTranslator
  v2.3”.
- Pacote candidato v2.3: SHA-256
  `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.


## Atualização — homologação da distribuição Linux CLI 0.5

> Fotografia documental anterior ao encerramento do empacotamento em
> 06/12/2026. As pendências de extração e execução independente registradas
> nesta seção foram posteriormente superadas; consultar “Encerramento
> técnico — distribuição Linux CLI 0.5 (06/12/2026)” ao final deste arquivo.
>
> Registro documental preparado com base nas informações e saídas
> fornecidas pelo responsável em 05/12/2026. A integração no checkout e
> a situação de publicação devem ser verificadas pelo agente GitKeeper.

### Referência de homologação

- Versão de distribuição: CLI 0.5.
- Commit de referência informado: `23c14ddabaa35d5f1bcd5d05c92c583870867da0`.
- Sistema: Ubuntu Server 24.04.5 LTS (Noble Numbat), AMD64/x86-64.
- GCC/G++: 13.3.0.
- CMake: 3.28.3.
- Configuração: `BUILD_GUI=OFF`,
  `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` e
  `BUILD_VMTRANSLATOR_TESTS=ON`.
- Build: aprovado conforme informação do responsável.
- CTest: 5/5 PASS, com `comparadorxml_regression_tests`,
  `vmtranslator_tests`, `vmtranslator_functional_tests`,
  `vmtranslator_cli_integration` e `assemblypublisher_tests`.

### Características do binário

O executável `build-linux-release/jack_cli` foi identificado como ELF
64-bit x86-64. A inspeção de versionamento de símbolos indicou máximos
`GLIBC_2.38`, `GLIBCXX_3.4.32` e `CXXABI_1.3.9`. No ambiente examinado,
a GLIBC instalada era 2.39 e a libstdc++ disponibilizava até
`GLIBCXX_3.4.33`.

A saída de `ldd` apresentou `libstdc++.so.6`, `libm.so.6`,
`libgcc_s.so.1`, `libc.so.6`, `/lib64/ld-linux-x86-64.so.2` e
`linux-vdso.so.1`. Não foi apresentada dependência dinâmica do Qt. A
pugixml 1.16 está configurada como biblioteca estática privada de
`jack_core`.

### Distribuição e pendências

Foi definido o formato `.tar.gz`, com nome
`jack-cli-compiler-linux-x64.tar.gz`, sem pacote `.deb` nesta etapa. A
instalação local padrão prevista é `~/.local/`; a instalação global
opcional é `/usr/local/` e requer privilégios administrativos.

A implementação do `Makefile` e do script `makeinstall`, incluindo
instalação, remoção, ajuda e `PREFIX`, permanece pendente. Também não
foram incorporadas nesta homologação evidências de inventário final do
arquivo compactado, extração em diretório limpo ou execução independente
após extração. Não declarar esses procedimentos como disponíveis até
serem implementados e testados.

Os requisitos ABI identificados não certificam compatibilidade com
outras distribuições Linux. O ambiente homologado e os limites estão
detalhados em `docs/instalacao/instalacao-linux.md`; os resultados de
teste estão registrados em `docs/tecnico/testes.md`.

A referência de commit informada não comprova, por si só, a existência
de tag, release ou publicação. Essa situação deve ser confirmada pelo
agente GitKeeper, sem inferência a partir deste registro documental.


## Encerramento técnico — distribuição Linux CLI 0.5 (06/12/2026)

> Atualização baseada na comunicação de encerramento fornecida pelo
> responsável pelo projeto em 06/12/2026. Os resultados de build, CTest,
> empacotamento e execução após extração são registrados com a proveniência
> comunicada; não foram reexecutados pelo Arquiteto de Documentação.

### Identificação e origem

- Distribuição: JackCompiler CLI 0.5 para Linux.
- Tag de origem informada: `Versão_CLI_0.5`.
- Commit de origem informado: `23c14ddabaa35d5f1bcd5d05c92c583870867da0`.
- Ambiente: Ubuntu Server 24.04.5 LTS, AMD64/x86-64, em máquina virtual
  Oracle VirtualBox, instalação mínima sem interface gráfica.
- Ferramentas: GCC/G++ 13.3.0, CMake 3.28.3 e GNU Make 4.3.
- Configuração: Release, `BUILD_GUI=OFF`, com
  `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` e
  `BUILD_VMTRANSLATOR_TESTS=ON`.
- O responsável informou que o código-fonte não precisou ser modificado
  para viabilizar a compilação Linux.

### Build, testes e características

A compilação foi informada como concluída com sucesso. O CTest registrou
**5/5 PASS**: `comparadorxml_regression_tests`, `vmtranslator_tests`,
`vmtranslator_functional_tests`, `vmtranslator_cli_integration` e
`assemblypublisher_tests`. `assemblypublisher_windows_tests` não se aplica
a execução Linux.

O executável é ELF 64-bit x86-64, dinamicamente vinculado, sem dependência
dinâmica do Qt. A pugixml 1.16 está vinculada estaticamente. Os requisitos
ABI identificados permanecem `GLIBC_2.38` e `GLIBCXX_3.4.32` (além de
`CXXABI_1.3.9`, conforme inspeção anteriormente registrada). A CLI e o
`jack_core` são independentes do Qt; a GUI do projeto continua utilizando
Qt Widgets.

A distribuição foi homologada exclusivamente no Ubuntu Server 24.04.5
LTS AMD64/x86-64. Não será realizada homologação em outras distribuições
por decisão de escopo do responsável. Os requisitos ABI não devem ser
interpretados como certificação de compatibilidade universal.

### Pacote binário entregue para a etapa de publicação

O responsável informou a produção do arquivo
`jack-cli-compiler-linux-x64.tar.gz`, com a seguinte estrutura:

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

O pacote foi extraído e testado fora da árvore original do projeto. Foram
relatadas a verificação da permissão de execução, a execução de
`./jack_cli --help`, a inicialização do menu interativo e a comparação
dos hashes dos arquivos antes da compactação e após a extração, com
valores coincidentes. O SHA-256 do arquivo `.tar.gz`, fornecido
posteriormente pelo responsável, é:

`59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`

O valor foi comunicado pelo responsável e ainda deverá ser conferido pelo
GitKeeper contra o arquivo real que será anexado à Release.

A opção 8 do menu mantém o caminho padrão derivado de
`JACK_PROJECT_ROOT`; fora da árvore de origem, o usuário pode fornecer
um caminho absoluto externo com as subpastas `validos/` e `invalidos/`.
`tests/inputs` não foi incluído no pacote, conforme decisão comunicada.

### Decisões de escopo e trabalhos futuros

- A distribuição atual é exclusivamente `.tar.gz`.
- A produção de `.deb`, `.rpm` e pacotes para Arch Linux ou outras
  distribuições foi descartada para esta etapa.
- A ausência desses formatos é uma decisão de escopo, não uma pendência
  técnica.
- O instalador automatizado continua aprovado como trabalho futuro,
  separado da distribuição atual. A implementação de `Makefile` e
  `makeinstall`, com `make install`, `make uninstall`, `make help` e
  controle por `PREFIX`, não integra o pacote homologado e não deve ser
  descrita como disponível.
- Não será feita investigação adicional sobre a relação entre a origem
  da CLI 0.5 e as correções posteriores da frente Assembly Hack /
  AssemblyPublisher; essa verificação foi expressamente definida como
  fora do escopo e não é pendência desta entrega.

### Parecer técnico e publicação

O responsável comunicou que o Analista Técnico emitiu parecer
**FAVORÁVEL AO ENCERRAMENTO DA ETAPA TÉCNICA DE PREPARAÇÃO, COMPILAÇÃO,
EMPACOTAMENTO E HOMOLOGAÇÃO LINUX DA CLI 0.5**. O encerramento técnico
não equivale à publicação oficial.

Segundo informação transmitida pelo responsável com base no retorno do
GitKeeper, as atualizações documentais foram publicadas em `origin/main`
por meio dos commits `fbbe0f34ebb65cabfb7bdbbccce8ac6e30d82db7`
(`docs: documentar distribuição Linux da CLI 0.5`) e `9027b8f`
(`docs: refinar documentação da CLI Linux 0.5`). Esses identificadores e
o push são registrados como informação comunicada pelo GitKeeper; não
foram verificados diretamente pelo Arquiteto nesta atualização.

A tag `Versão_CLI_0.5` não foi alterada. Não foi criada nova tag nem
GitHub Release até a data da comunicação. A preparação e publicação da
Release constituem a próxima etapa, sob responsabilidade do responsável
e do GitKeeper.

### Proveniência e limites deste registro

O handoff do Analista incluído na base documental consultada está
atualizado até 29/11/2026 e não contém esta etapa Linux. O parecer
favorável de encerramento é, portanto, registrado aqui conforme a
comunicação do responsável em 06/12/2026, sem atribuir ao handoff anterior
conteúdo que ele não contém. Uma versão atualizada do handoff do Analista
poderá complementar a rastreabilidade quando for disponibilizada.

Esta atualização não altera o código-fonte, a configuração de build, a
tag existente ou o estado de publicação. Ela consolida o encerramento
técnico informado e prepara a transição documental para a publicação.


## Preparação da Release CLI 0.55 — atualização de 07/12/2026

A identificação CLI 0.55 corresponde à nova Release agregadora dos
pacotes Windows e Linux. Ela reúne o pacote Windows já publicado na CLI
0.5 e o pacote Linux cuja origem técnica permanece CLI 0.5, com
homologação restrita ao Ubuntu Server 24.04.5 LTS AMD64/x86-64. A
identificação da Release não altera a tag de origem, o commit de
referência nem o parecer de homologação do binário Linux.

O SHA-256 informado pelo responsável para
`jack-cli-compiler-linux-x64.tar.gz` é:

`59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`

O hash é registrado como dado comunicado pelo responsável; sua
correspondência com o asset efetivo deverá ser confirmada pelo GitKeeper
antes da publicação. Não há, neste registro, hash ou nome de arquivo
confirmado para o pacote Windows, nem confirmação de que a Release CLI
0.55 já tenha sido criada ou publicada.

A próxima etapa documental e operacional é preparar a Release CLI 0.55,
conferindo o pacote Windows já publicado na CLI 0.5, o pacote Linux
homologado, os hashes dos assets e a tag de destino. A publicação depende
de autorização explícita do responsável.

## Atualização de estado — Assembler Hack e preparação do primeiro release oficial (08/12/2026)

> **Nota de atualização:** esta seção registra o estado anterior à publicação da CLI 0.55 e à preparação do novo pacote Linux. Para o estado posterior, prevalece a seção “Atualização posterior — Release CLI 0.55 e novo pacote Linux pós-Assembler”.

Esta seção prevalece sobre fotografias anteriores quando descreve o estado
atual da frente Assembler. Ela consolida os handoffs do Analista, do
Desenvolvedor e do Testador, além da decisão de homologação comunicada pelo
responsável. O Arquiteto de Documentação não reexecutou builds/testes nem
inspecionou o checkout atual.

### Funcionalidade disponível

O Assembler Hack está integrado ao `jack_core` e ao executável `jack_cli`.
O comando não interativo é:

```text
jack_cli --assemble caminho/Programa.asm
```

Recebe um único arquivo `.asm` e gera `Programa.hack` no mesmo diretório,
com o mesmo nome-base. Não aceita diretórios, múltiplos arquivos, lote ou
recursividade. A saída contém uma instrução binária de 16 bits por linha.
Os fluxos `--compile` (Jack → VM), `--translate` (VM → Assembly Hack),
`--help` e o menu interativo permanecem distintos e preservados.

### Estado dos incrementos

| Incremento | Escopo | Parecer independente | Decisão do responsável |
|---|---|---|---|
| A | Parser, codificação A/C e reconhecimento de labels sem resolução de símbolos | **INCONCLUSIVO para homologação integral** | Incorporado como base de B/C; sem homologação isolada registrada |
| B | Tabela de símbolos Hack e montagem em duas passagens | **APROVADO** para o snapshot corrigido | **HOMOLOGADO em 08/12/2026** |
| C | Integração CLI `--assemble` e publicação protegida | **APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA** | **HOMOLOGADO em 08/12/2026**, com aceitação expressa de `OBS-C-002-TOCTOU` |

Identidades dos snapshots homologados:

- Incremento B corrigido: `JackCompiler_IncrementoB_DEF-B-001_correcao_snapshot(1).zip`, SHA-256 `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`.
- Incremento C corrigido: `JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002_snapshot.zip`, SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`.

O Incremento A foi avaliado no snapshot SHA-256 `d0ea2d6ba2fea26d77b21f99de637187627e865efb517b52bfe869de9db162ad`, com CTest independente 6/6 e comparações binárias favoráveis para os fixtures disponíveis. Seu parecer permaneceu inconclusivo para homologação integral por limitações de evidência. A inconclusão não é reprovação e não foi convertida em homologação isolada.

### Evidências de validação de B e C

- Incremento B corrigido: Debian GNU/Linux 13 x86_64, GCC 14.2.0 e CMake 3.31.6; build aprovado e CTest 6/6. O defeito `DEF-B-001` não foi reproduzido após a correção.
- Incremento C corrigido: Linux build aprovado e CTest 8/8; Windows build aprovado e CTest 9/9. A execução Windows foi realizada pelo responsável e a transcrição de console foi fornecida ao Testador; os logs brutos não foram anexados ao pacote do Testador.
- `OBS-C-001` (argumentos excedentes em `--help`) e `OBS-C-002-UNICODE` (caminhos/conteúdo Unicode em `--compile` no Windows) foram corrigidos e aprovados na reavaliação.
- `OBS-C-002-TOCTOU`, relativo à reserva/abertura do temporário no Publisher Windows, permanece como observação estática residual. Os testes do Publisher passaram, mas não houve estresse concorrente que demonstre a inexistência absoluta da janela. O responsável aceitou expressamente esse risco para homologação de C.
- `OBS-C-003` foi classificado como problema do script auxiliar de avaliação, não defeito do produto.

### Limitações e evidências não localizadas

1. O CPU Emulator oficial e os arquivos `.tst`/`.cmp` não foram executados nas avaliações independentes A/B/C consolidadas.
2. A referência oficial `Pong.hack` não estava disponível para comparação.
3. Não foi localizada evidência específica de teste dos aliases `DM` e `ADM`; isso é lacuna documental, não defeito confirmado.
4. A GUI Qt ficou fora do escopo das avaliações do Assembler (`BUILD_GUI=OFF`).
5. Falhas físicas reais de disco/flush/fsync/close não foram executadas; testes simulados não equivalem a falhas físicas.
6. A cobertura exaustiva de todas as combinações `comp`, `dest`, `jump` e de toda a gramática não foi demonstrada.
7. O ZIP corrigido do Incremento C não continha todos os fixtures `nand2tetris` usados por `assembler_tests`; eles foram complementados somente na cópia isolada de avaliação Linux.

### Situação documental, limpeza e Git

O responsável comunicou que os artefatos transitórios apontados na auditoria
foram removidos do diretório, incluindo integralmente
`JackCompiler_IncrementoC_Windows/`. A limpeza não foi verificada diretamente
pelo Arquiteto de Documentação. A pasta `nand2tetris/` é uma dependência local
para fixtures de `assembler_tests` e está listada no `.gitignore`; não deve
ser confundida com o diretório transitório removido. A ausência desses
fixtures em um clone limpo impede presumir que todos os testes do Assembler
possam ser executados sem preparação adicional.

A implementação funcional A/B/C foi concluída conforme o parecer do Analista;
B e C estão formalmente homologados pelo responsável. O Analista recomenda
declarar encerrada a frente técnica de desenvolvimento, mas o encerramento
técnico formal ainda depende de registro/decisão explícita do responsável.
A preparação do primeiro release oficial pós-Assembler depende da
consolidação e aprovação documental, da conferência da árvore atual e do trabalho do GitKeeper. Não há
nesta atualização confirmação de commit, push, tag, GitHub Release ou pacote
publicado pós-Assembler. O pacote Linux CLI 0.5 permanece registro de uma
distribuição anterior à integração do Assembler.

### Fontes de contexto

- `docs/contexto/handoffs/analista.md`, seção 21 — consolidação de requisitos,
  estados, decisões e ressalvas.
- `docs/contexto/handoffs/desenvolvedor.md`, seções 3 a 7 — implementação,
  snapshots, correções e recomendações.
- `docs/contexto/handoffs/testador.md`, seções 17 a 19 — avaliações
  independentes e limites de evidência.
- Parecer final do Analista recebido pelo responsável em 08/12/2026.



## Atualização posterior — Release CLI 0.55 e novo pacote Linux pós-Assembler (08/12/2026)

Esta seção complementa e, nos pontos indicados, atualiza a seção anterior
sobre a preparação do primeiro release oficial. As informações abaixo foram
consolidadas a partir dos handoffs atualizados do Desenvolvedor e do GitKeeper.
O Arquiteto de Documentação não executou build, CTest, inspeção de binários ou
consultas Git nesta atualização.

### Release CLI 0.55 publicada

O GitKeeper registra que a Release **JackCompiler — CLI 0.55 para Windows e
Linux** foi publicada no GitHub como *pre-release*, com tag
`Versão_CLI_0.55`, apontando para o commit
`9ba8cf2ed99a3bfec8636621fbc64d1a2861cf7b`. A publicação reúne assets já
utilizados na CLI 0.5; não é uma distribuição pós-Assembler.

| Plataforma | Asset | Tamanho | SHA-256 |
|---|---|---:|---|
| Windows | `jack_compiler_cli.zip` | 2.040.745 bytes | `c3d57fbb033344314aa50cdbb8ca88ed680dd57b43f15296a19149e686c6b041` |
| Linux | `jack-cli-compiler-linux-x64.tar.gz` | 448.757 bytes | `59592d702c5ae7e4d267e09d3a17661e74256a3a4bfb6120e967c780d6bf3777` |

O GitKeeper registra que os hashes locais foram conferidos antes da publicação
e que os digests remotos dos dois assets coincidiram. A Release está
disponível em: https://github.com/slovich/JackCompiler/releases/tag/Vers%C3%A3o_CLI_0.55. A Release CLI 0.5 histórica não foi alterada.

### Novo pacote Linux preparado após a homologação do Assembler

O Desenvolvedor registra a preparação de uma distribuição CLI Linux x86-64
com os incrementos Assembler B e C já homologados pelo responsável. Esta
distribuição é posterior à CLI 0.55, mas ainda não constitui uma nova Release.

**Ambiente e referência relatados:** Ubuntu Server 24.04.5 LTS x86-64,
GCC/G++ 13.3.0, CMake 3.28.3 e GNU tar 1.35. O checkout Linux foi atualizado
a partir de `origin/main`; o Desenvolvedor registrou o commit remoto
`3e69cd25045feff4ab4c7e582b23590d67f6bf0b` após essa atualização. Esse
identificador é uma referência da cópia Linux usada na preparação, não uma
confirmação do estado atual do checkout Windows ou do remoto no momento desta
consolidação.

Configuração e compilação Release utilizadas:

```bash
cmake -S . -B build-linux-release-atualizado \
  -DBUILD_GUI=OFF \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_ASSEMBLER_TESTS=ON \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_COMPILER=/usr/bin/c++

cmake --build build-linux-release-atualizado -j 4
ctest --test-dir build-linux-release-atualizado --output-on-failure
```

A build foi relatada como concluída com sucesso. A primeira execução do CTest
foi 7/8 porque os fixtures `MaxL.asm`, `RectL.asm` e `PongL.asm` não estavam
no checkout (o diretório `nand2tetris/` é ignorado pelo Git). O responsável
transferiu os três arquivos para a cópia Linux, conferiu seu conteúdo e repetiu
a suíte. Resultado final relatado pelo Desenvolvedor: **8/8 PASS**, em 0,54 s.
Os fixtures permaneceram como dados locais ignorados pelo Git e não foram
incluídos no pacote. Este resultado é uma validação local do Desenvolvedor,
não uma nova avaliação independente do Testador nem uma ampliação da
homologação formal dos incrementos.

O pacote foi preparado com a seguinte estrutura:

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

O executável foi identificado como ELF 64-bit x86-64, dinamicamente ligado,
sem dependência Qt e sem dependências dinâmicas não resolvidas no Ubuntu
utilizado. O TAR.GZ foi gerado em
`package-linux/jack-cli-compiler-linux-x64-atualizado.tar.gz`, com tamanho
observado de aproximadamente 467 KB e SHA-256
`f854e797837342987f4a0d87b6f2b10a7610ea3fa8704126aad5d93f8124420b`. O
TAR.GZ foi listado e extraído em diretório limpo. Após a extração, foram
verificados `./jack_cli --help` e a exibição do menu interativo. Não foi
executado um novo cenário funcional de compilação, tradução ou montagem
com arquivos de entrada diretamente no executável extraído.

O responsável confirmou a transferência do arquivo para o Windows por pasta
compartilhada do VirtualBox, mas não há registro de uma segunda verificação
SHA-256 no Windows. O pacote está preparado para avaliação/distribuição
conforme decisão do responsável; **não foi publicado em GitHub Release**.
O Desenvolvedor registra que não houve commit, push, tag ou Release nesta
etapa de preparação.

### Estado Git e divergência de referências

O handoff do GitKeeper registra como última fotografia comprovada do ciclo
anterior `main` sincronizada com `origin/main` em `9ba8cf2`, tag
`Versão_CLI_0.55` e Release correspondente publicada. Também registra que,
na abertura do novo ciclo, não havia fotografia atual do checkout, diffs
revisados, arquivos staged/commitados pelo GitKeeper, push ou nova tag/Release.

O handoff do Desenvolvedor, por sua vez, informa que o checkout Linux foi
atualizado de `origin/main` e identificou `3e69cd25045feff4ab4c7e582b23590d67f6bf0b`
como commit remoto após a atualização. Como os registros descrevem ambientes
e momentos distintos e não há fotografia Git consolidada posterior, não
substituir um identificador pelo outro nem presumir o estado atual de `main`,
`origin/main`, `HEAD` ou working tree. O GitKeeper deverá solicitar uma nova
fotografia completa antes de operações de versionamento.

**Estado operacional consolidado:** Release CLI 0.55 publicada; novo pacote
Linux pós-Assembler preparado e transferido ao Windows, sem publicação;
nenhuma nova tag/Release autorizada; estado Git atual do checkout principal
ainda precisa ser confirmado pelo GitKeeper.
