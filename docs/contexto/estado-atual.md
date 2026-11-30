# Estado atual do JackCompiler

> Fotografia documental baseada na auditoria inicial realizada em 20/11/2026. Commit de referência: `db2c2726526160a158a4a2579f9ebf74df7edefa`. Confirmar novamente o estado do repositório antes de qualquer intervenção posterior.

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
