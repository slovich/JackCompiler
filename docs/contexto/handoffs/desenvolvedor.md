# Handoff --- Desenvolvedor

**Projeto:** JackCompiler\
**Repositório informado:** `slovich/JackCompiler`\
**Atualização:** 29/11/2026 --- avaliação independente da v2.3
incorporada\
**Escopo:** desenvolvimento dos componentes do JackCompiler, incluindo o
`VMCodeGenerator`, o Comparador XML, o VMTranslator (Partes 1 e 2), a
portabilidade da CLI Windows e a correção subsequente do
`AssemblyPublisher` para publicação POSIX/Linux (seções 23 e 25; v2.1
com CTest Linux 5/5 e build/CTest Windows/MinGW 6/6 executado pelo
responsável, conforme seção 27; avaliação independente Windows ainda
pendente). Na VMTranslator Parte 2, os Incrementos 01 a 06 foram
implementados. O
Incremento 04 recebeu parecer independente **APROVADO COM RESSALVAS**
(seção 17.12); o Incremento 05 --- Bootstrap --- recebeu parecer
independente **APROVADO COM RESSALVAS** (seção 19); e o Incremento 06
--- integração final da CLI --- recebeu parecer independente **APROVADO
COM RESSALVAS**, restrito ao snapshot SHA-256
`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`
(seção 21). O responsável pelo projeto decidiu expressamente pelo
encerramento formal do Incremento 06 em 29/11/2026, nos limites e com as
ressalvas documentadas na seção 21.11.

**Responsabilidades dos componentes relacionados à tradução VM:** o
`VMTranslator` coordena o processo de tradução; o `AssemblyCodeWriter`
é responsável por gerar as instruções Assembly Hack; e o
`AssemblyPublisher` publica ou substitui o arquivo de destino. A
correção v2.3 tratou da geração Assembly Hack e dos respectivos testes,
sem introduzir alteração de produção no `AssemblyPublisher`.

## Papel

Implementar mudanças de código do JackCompiler somente quando houver
escopo e critérios suficientemente definidos e aprovados.

A cada conclusão de fase, atualizar este documento com fatos
verificáveis, decisões, arquivos afetados, comandos e resultados.
Distinguir implementação, integração e validação. Não registrar
funcionalidades apenas planejadas como implementadas.

## Primeiro passo

Antes de iniciar uma atividade dependente do histórico ou das decisões
anteriores:

1.  Ler os documentos de contexto do projeto e este handoff.
2.  Confirmar branch, commit e estado da working tree no checkout do
    usuário.
3.  Examinar a arquitetura, os arquivos e as interfaces reais antes de
    propor ou editar implementação.
4.  Se o checkout ou os documentos necessários não estiverem
    disponíveis, solicitar o material atualizado. Não inferir que um
    pacote antigo representa o estado atual.

## Limites

-   Não presumir que uma funcionalidade futura já foi aprovada.
-   Não ampliar escopo por conveniência.
-   Preservar a separação entre `jack_core`, `jack_cli` e GUI Qt.
-   Não introduzir dependência Qt no core ou na CLI sem decisão
    arquitetural explícita.
-   Não alterar documentos oficiais como substituto de corrigir uma
    divergência técnica.
-   Não fazer commit, tag, release ou push sem autorização explícita.
-   Não declarar build, teste ou execução que não tenha sido
    efetivamente realizada.
-   Não tratar especificação como evidência de implementação.
-   Não introduzir correção especulativa sem identificar a causa e
    estabelecer um teste de regressão.

## Entregas

-   resumo da implementação;
-   arquivos criados/alterados/removidos;
-   decisões técnicas e alternativas consideradas;
-   comandos de build e validação executados;
-   resultados e limitações;
-   riscos e pendências;
-   handoff de retorno ao Arquiteto de Documentação.

------------------------------------------------------------------------

# Estado técnico registrado

## 1. Componentes implementados antes do VMCodeGenerator

### SymbolTable

Estado informado e validado pelo responsável em etapa anterior:

-   Arquivos:
    -   `core/include/jack/symbol/symboltable.h`
    -   `core/src/symbol/symboltable.cpp`
-   `CMakeLists.txt` atualizado para integrar o componente.
-   Escopos de classe e subrotina, índices por categoria, argumento
    implícito 0 em métodos, precedência de resolução subrotina sobre
    classe e recusa de duplicidades sem consumir índice.
-   Validação anteriormente reportada: build de `jack_core` e `jack_cli`
    no Windows com CMake/MinGW; 8/8 testes aprovados, conforme registro
    de transferência anterior.

### VMWriter

Estado informado e validado pelo responsável em etapa anterior:

-   Arquivos:
    -   `core/include/jack/vm/vmwriter.h`
    -   `core/src/vm/vmwriter.cpp`
-   `CMakeLists.txt` atualizado para integrar o componente.
-   Emissão de comandos VM, validação de segmentos/índices/nomes,
    `finalizar()` com flush e bloqueio de novas emissões após
    finalização.
-   Validação anteriormente reportada: build de `jack_core` e `jack_cli`
    no Windows com CMake/MinGW; 14/14 testes aprovados, conforme
    registro de transferência anterior.

Os resultados acima são históricos e devem ser novamente executados no
checkout vigente caso uma próxima atividade dependa deles.

## 2. VMCodeGenerator

### Objetivo e escopo

Implementar a tradução de uma classe Jack representada pela AST para
código VM, em C++17, sem dependência de Qt, utilizando `SymbolTable` e
`VMWriter` existentes.

A implementação registrada contempla tradução de declarações e
sub-rotinas, comandos, expressões, chamadas, objetos, arrays e strings,
dentro do escopo da especificação fornecida para a atividade. A
existência de uma construção no código não substitui testes de cobertura
ou validação funcional.

### Arquivos identificados no pacote de checkout examinado

-   `core/src/vm/vmcodegenerator.cpp`
-   `core/include/jack/vm/vmcodegenerator.h`
-   `CMakeLists.txt` (integração do componente)
-   testes:
    -   `tests/vmcodegenerator_tests.cpp`
    -   `tests/vmcodegenerator_extended_tests.cpp`

O pacote também continha os componentes `SymbolTable`, `VMWriter`, AST e
CLI. Esta lista descreve o pacote examinado nesta fase; não afirma que o
working tree atual do usuário esteja idêntico, pois branch, commit e
`git status` do checkout local não foram confirmados nesta conversa.

### Decisões técnicas registradas

-   O gerador recebe uma `ClassNode` e publica o resultado em um fluxo
    de saída.
-   A geração é preparada em um `ostringstream` temporário e publicada
    somente após a tradução completa e a finalização do `VMWriter`,
    evitando publicar VM parcial em caso de erro de geração.
-   Para métodos, o prólogo gerado associa `argument 0` a `pointer 0`.
-   Para construtores, aloca a quantidade de campos via `Memory.alloc` e
    associa o resultado a `pointer 0`.
-   Chamadas qualificadas por variável usam o objeto como argumento
    implícito; chamadas qualificadas por nome de classe não adicionam
    receiver; chamadas sem qualificador usam o objeto corrente como
    receiver.
-   Não foi introduzido salvamento/restauração manual de `pointer 0` ao
    redor de cada chamada. A hipótese foi considerada, mas não
    demonstrada; o protocolo VM `call`/`return` deve preservar/restaurar
    os segmentos do chamador.
-   Acesso a arrays utiliza `pointer 1`/`that`, portanto não constitui,
    por si só, evidência de alteração de `THIS`.
-   Não modificar `generateCall()` ou adicionar tratamento especial de
    `THIS` sem evidência executável e teste de regressão.

### Integração

A CLI foi integrada ao VMCodeGenerator no pacote examinado. O
responsável informou que a CLI compilou os seis programas oficiais do
Project 11 e produziu 11 arquivos VM. Isso demonstra integração no fluxo
de compilação CLI para os exemplos utilizados, mas não comprova
integração equivalente na GUI Qt. Não afirmar que a GUI oferece geração
VM sem confirmação específica.

## 3. Build e testes do checkout empacotado

Nesta conversa, os pacotes fornecidos pelo responsável foram examinados:

-   `JackCompiler-CLI-VM-Integration.zip` (pacote anterior já disponível
    no contexto da investigação);
-   `nand2tetris_projects.zip`;
-   `vm-output.zip`.

O checkout extraído do pacote `JackCompiler-CLI-VM-Integration.zip` foi
compilado no ambiente de análise com GCC 14.2.0 e CMake, desativando
apenas a interface Qt. Os alvos `jack_core` e `jack_cli` foram
compilados com sucesso.

**Limite de evidência:** este build foi executado no checkout
empacotado, não no ambiente Windows do usuário. Não equivale à
confirmação do estado atual da branch/working tree local.

Os testes unitários existentes no pacote incluem testes específicos de
`VMCodeGenerator`, incluindo geração de expressões, construtores,
prólogo de método, arrays, strings, chamadas qualificadas, chamadas de
função de classe, self-call, `if` e `while`. Esses testes foram
identificados por inspeção; não registrar aqui uma contagem ou aprovação
de toda a suíte, pois tal resultado não foi estabelecido nesta etapa.

## 4. Validação dos seis programas do Project 11

O usuário informou que compilou os seis programas oficiais por meio da
CLI integrada ao VMCodeGenerator, gerando 11 arquivos VM. Os comandos de
compilação retornaram código 0.

Programas: Seven, Average, ComplexArrays, ConvertToBin, Square e Pong.

### Comparação dos arquivos gerados

Os arquivos de `vm-output.zip` foram comparados com arquivos regenerados
a partir dos fontes Jack oficiais de `nand2tetris_projects.zip`. Os 11
arquivos VM regenerados foram idênticos, byte a byte, aos arquivos
entregues em `vm-output.zip`.

Isso comprova reprodutibilidade da geração no checkout empacotado
examinado, não correção semântica de todos os programas.

### Resultados relatados inicialmente no VM Emulator desktop 2.5

O usuário executou os arquivos individualmente no VM Emulator 2.5 com
Jack OS interno e relatou:

-   Seven: aprovado;
-   Average: aprovado;
-   ComplexArrays: aprovado;
-   ConvertToBin: aprovado;
-   Square: falha funcional (teclas reconhecidas pela interface, mas sem
    movimento/redimensionamento esperado);
-   Pong: falha funcional (bola com comportamento de
    aparecer/desaparecer e controles sem resposta).

Posteriormente, o usuário compilou os fontes Square e Pong com o
compilador oficial do Nand2Tetris e executou os resultados no mesmo
emulador desktop. Relatou comportamento equivalente ao dos arquivos do
projeto. Também compilou e executou o `KeyboardTest` oficial: o emulador
mostrava a tecla pressionada, mas a aplicação só registrava a entrada
após manter a tecla pressionada por cerca de 10 segundos.

Esses resultados enfraqueceram a hipótese de defeito específico do
VMCodeGenerator e motivaram teste em outro ambiente.

### Resultados relatados no VM Emulator online oficial

O usuário executou os programas no emulador online oficial do
Nand2Tetris e informou:

-   Pong: funcionou perfeitamente;
-   Square: movimentou-se nas quatro direções;
-   Square: comandos de aumentar e diminuir tamanho não funcionaram.

O usuário repetiu a compilação oficial de Square e obteve o mesmo
resultado: movimentação nas quatro direções, mas sem redimensionamento.

### Conclusão técnica desta fase

-   O comportamento de Pong no emulador online é evidência funcional
    positiva para o arquivo gerado pelo projeto nesse ambiente.
-   A movimentação de Square nas quatro direções também foi observada
    como funcional.
-   A ausência de redimensionamento de Square foi reproduzida com o
    arquivo gerado pelo compilador oficial, no mesmo emulador online.
    Portanto, não há evidência para atribuir essa limitação ao
    JackCompiler.
-   O comportamento anômalo do VM Emulator desktop foi observado também
    com programas compilados oficialmente e com o `KeyboardTest`. A
    causa não foi identificada.
-   A versão Java informada pelo usuário é `1.8.0_513`, Java SE Runtime
    Environment, HotSpot Client VM. Não foi demonstrado que o Java seja
    a causa dos problemas do emulador desktop.
-   Não se deve afirmar que o emulador desktop é incompatível com Java 8
    ou que a versão Java causou a falha.
-   Não foi executado aqui o emulador online nem o VM Emulator desktop;
    esses resultados são relatos do usuário.

**Decisão:** encerrar a etapa de implementação do VMCodeGenerator sem
alteração corretiva especulativa baseada nos comportamentos descritos. O
encerramento não significa garantia de ausência de defeitos; significa
que os testes realizados não forneceram evidência suficiente para
justificar uma correção nesta etapa.

## 5. Limitações, riscos e pendências

1.  Antes de qualquer nova alteração, confirmar no checkout local
    vigente a branch, commit, working tree e conteúdo real dos arquivos.
    O estado local não deve ser inferido a partir de snapshots ZIP
    anteriores.
2.  Não há validação funcional da geração VM pela GUI Qt registrada
    neste handoff.
3.  A causa do comportamento anômalo observado no VM Emulator desktop
    permanece desconhecida. Os resultados variaram entre o emulador
    desktop e o emulador online, inclusive com programas compilados pelo
    compilador oficial.
4.  O redimensionamento de Square não apresentou comportamento funcional
    no ambiente avaliado, mas a limitação foi reproduzida com o
    compilador oficial. Não deve ser classificada como defeito
    confirmado do JackCompiler.
5.  Não há evidência suficiente para afirmar cobertura integral de todas
    as construções Jack ou ausência absoluta de defeitos no
    VMCodeGenerator.
6.  A compatibilidade com outras versões do emulador, do Java ou do
    sistema operacional não foi investigada sistematicamente.
7.  A avaliação de distribuição Windows do Comparador XML foi realizada
    em um ambiente independente específico, sem MinGW, Qt ou CMake
    instalados. O resultado não garante compatibilidade com todas as
    configurações possíveis do Windows.
8.  Não foi registrado hash do executável obtido no computador do
    Testador para comparação criptográfica com o binário encaminhado. A
    correspondência da versão avaliada foi estabelecida pelo fluxo de
    entrega e pelo relato do Testador, não por igualdade de hashes
    coletados nos dois ambientes.
9.  A regressão VM W-12 cobre os seis projetos oficiais do Project 11 e
    11 arquivos Jack/VM, mas não equivale a uma prova de correção de
    todas as construções da linguagem.
10. Não foram realizados commit, tag, release ou push para consolidar
    esta fase.

## 6. Próximas orientações de desenvolvimento

-   Considerar a implementação do VMCodeGenerator concluída para o
    escopo desta fase, conforme decisão do responsável.
-   Não reabrir a investigação de `THIS` nem alterar a estratégia de
    chamadas apenas com base na suspeita inicial: os testes comparativos
    posteriores apontaram para comportamento equivalente do compilador
    oficial nos casos analisados.
-   Qualquer nova correção deve começar com reprodução mínima,
    identificação da primeira divergência entre semântica Jack e VM
    gerada e teste de regressão.
-   Preservar a separação arquitetural: `jack_core` contém a lógica de
    compilação independente de Qt; `jack_cli` consome o core sem Qt; GUI
    permanece na camada Qt. A integração VM com GUI não foi confirmada.
-   Não realizar commit, tag, release ou push sem autorização explícita.
-   Ao concluir uma próxima fase, atualizar este handoff e entregar o
    documento junto ao relatório.

------------------------------------------------------------------------

## 7. Vinculação estática dos runtimes GCC no `jack_cli` --- integração concluída em 24/11/2026

### Objetivo

Permitir que o executável Windows da CLI seja executado em máquinas que
não tenham MinGW instalado, eliminando as dependências externas
`libstdc++-6.dll` e `libgcc_s_seh-1.dll`, sem alterar a arquitetura do
projeto ou introduzir vinculação estática global.

### Alteração permanente no CMake

Foi integrada ao `CMakeLists.txt` raiz, imediatamente após a vinculação
de `jack_cli` com `jack_core`, a seguinte condição:

``` cmake
# Vincula estaticamente os runtimes GCC somente no executável CLI
# em builds Windows com compilador GNU (MinGW).
# A dependência libwinpthread-1.dll permanece externa e deve ser
# considerada no empacotamento da distribuição Windows.
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(jack_cli PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()
```

**Escopo e decisões preservadas:**

-   As opções são aplicadas somente ao alvo `jack_cli`, por meio de
    `target_link_options(... PRIVATE ...)`.
-   A condição limita a alteração a builds Windows com compilador
    GNU/MinGW.
-   Não foi usado `-static` genérico.
-   `jack_core`, GUI Qt, opções globais de compilação, toolchain e
    padrão C++17 não receberam alterações por essa decisão.
-   `libwinpthread-1.dll` permanece uma dependência externa intencional
    e deve acompanhar o executável na distribuição Windows.
-   Não foi criada regra automática de empacotamento; a inclusão da DLL
    é uma etapa explícita do procedimento de release.
-   O arquivo auxiliar experimental de vinculação total (`-static`) não
    faz parte da solução e não deve ser utilizado.

### Ambiente e build de validação registrados

Ambiente Windows informado e utilizado pelo responsável:

-   Toolchain MinGW Qt GCC 13.1.0: `C:\Qt\Tools\mingw1310_64\bin`.
-   CMake: 3.30.5, em `C:\Qt\Tools\CMake_64\bin`.
-   Gerador: `MinGW Makefiles`.
-   `BUILD_GUI=OFF` para gerar a CLI sem depender da GUI Qt.
-   Diretório de build independente: `build-static-runtime-integrated`.
-   Executável produzido:
    `build-static-runtime-integrated\jack_cli.exe`.

Comandos de configuração e compilação utilizados:

``` powershell
cmake -S . -B build-static-runtime-integrated `
    -G "MinGW Makefiles" `
    -DCMAKE_MAKE_PROGRAM="C:/Qt/Tools/mingw1310_64/bin/mingw32-make.exe" `
    -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe" `
    -DBUILD_GUI=OFF

cmake --build .\build-static-runtime-integrated --target jack_cli --parallel
```

Resultado observado: configuração concluída e alvo `jack_cli` compilado
com sucesso. O log mostrou a compilação de `jack_core`, seguida da
compilação e linkedição de `jack_cli`.

### Evidências da vinculação

O arquivo
`build-static-runtime-integrated\CMakeFiles\jack_cli.dir\link.txt` foi
inspecionado. A linha de link efetiva continha:

``` text
g++.exe -static-libgcc -static-libstdc++ ...
```

Dados do executável integrado registrado nesta validação:

-   Tamanho: 5.721.199 bytes.
-   SHA-256:
    `EE2E2BC5F8B0AA31576C1CA45EDB128D73DB86987F888126AD7874B698D98228`.

A tabela de importação foi examinada com:

``` powershell
& "C:\Qt\Tools\mingw1310_64\bin\objdump.exe" -p `
    .\build-static-runtime-integrated\jack_cli.exe |
    Select-String "DLL Name"
```

Dependências observadas:

``` text
KERNEL32.dll
msvcrt.dll
libwinpthread-1.dll
```

Portanto, `libstdc++-6.dll` e `libgcc_s_seh-1.dll` não aparecem como
dependências do executável integrado. A DLL `libwinpthread-1.dll` foi
localizada em `C:\Qt\Tools\mingw1310_64\bin\libwinpthread-1.dll`, com
53.248 bytes.

### Testes funcionais comparativos executados

O executável integrado foi comparado com o executável original
preservado em `build-cli\jack_cli.exe`. As saídas de compilação foram
direcionadas a diretórios separados para evitar sobrescrita.

1.  **Ajuda (`--help`):** executou com sucesso no binário integrado. A
    apresentação de caracteres acentuados no terminal permaneceu
    corrompida da mesma forma observada no build original; não foi
    identificada regressão atribuível à vinculação.
2.  **Compilação individual:**
    `tests\inputs\validos\teste_chamadas_output.jack` foi compilado
    pelos dois executáveis. Ambos retornaram código `0`; os arquivos
    `.vm` tinham 703 bytes e `fc.exe /b` confirmou que eram idênticos.
    SHA-256 da saída:
    `67C1025C7673D43835B0F0CCD932F17B42124EBEC7A3D58E04EF2B6E1DF2F679`.
3.  **Compilação em lote:**
    `nand2tetris\projects\10\ExpressionLessSquare` foi compilado pelos
    dois executáveis. Ambos compilaram três arquivos, sem falhas, com
    código `0`. `Main.vm`, `Square.vm` e `SquareGame.vm` foram
    comparados individualmente com `fc.exe /b`; nenhum apresentou
    diferença.
4.  **Entrada sintaticamente inválida:**
    `tests\inputs\invalidos\teste_classe_incompleta.jack` produziu o
    mesmo diagnóstico nos dois executáveis (linha 1, coluna 7, token `{`
    inesperado), resumo de zero compilados e uma falha, código de saída
    `1`. Nenhum dos diretórios de saída recebeu arquivo `.vm`.
5.  **Destino de saída inválido:** foi usado um arquivo comum chamado
    `destino-bloqueado` como destino, impedindo a criação/preparação do
    diretório. Os dois executáveis produziram o mesmo diagnóstico
    `Not a directory` e código de saída `3`.

Os testes demonstram equivalência nos cenários exercitados; não
constituem prova matemática de ausência de regressões em todos os
programas e ambientes.

### Teste em Windows sem MinGW

O responsável informou que preparou e executou o pacote em um ambiente
Windows sem MinGW, contendo o executável `jack_cli.exe` e
`libwinpthread-1.dll`, sem incluir `libstdc++-6.dll` ou
`libgcc_s_seh-1.dll`. O usuário confirmou: **"funcionou sem qualquer
erros."**

Esse resultado é um relato de execução do responsável. Não foram
registrados nesta conversa o modelo/versão exata do Windows, a
configuração detalhada do ambiente, nem logs completos dessa execução
externa. Ainda assim, a confirmação direta atende ao objetivo prático do
teste independente informado pelo usuário.

### Procedimento obrigatório para repetir a cada release Windows da CLI

A vinculação estática dos runtimes é uma configuração de build, não uma
propriedade que deve ser presumida para qualquer executável. A cada
release, gerar novamente a CLI usando o `CMakeLists.txt` com a condição
acima e repetir as verificações abaixo:

1.  Configurar um diretório de build limpo ou independente com Windows +
    MinGW/GNU e `BUILD_GUI=OFF`, indicando explicitamente o `g++.exe` e
    o `mingw32-make.exe` da mesma instalação MinGW.
2.  Compilar o alvo `jack_cli` com
    `cmake --build <diretorio-build> --target jack_cli --parallel`.
3.  Inspecionar `CMakeFiles\jack_cli.dir\link.txt` e confirmar que a
    linha de link contém `-static-libgcc` e `-static-libstdc++`.
4.  Inspecionar a tabela de importação do novo executável com
    `objdump -p` e confirmar que `libstdc++-6.dll` e
    `libgcc_s_seh-1.dll` não aparecem. Registrar as demais dependências.
5.  Incluir `libwinpthread-1.dll` correspondente à mesma
    instalação/toolchain MinGW usada na compilação. Não incluir
    `libstdc++-6.dll` nem `libgcc_s_seh-1.dll` se a inspeção confirmar
    sua ausência.
6.  Testar `jack_cli.exe --help` e uma compilação real.
7.  Comparar, quando aplicável, saídas `.vm` do release com as do build
    de referência, incluindo pelo menos um caso individual e um lote
    representativo.
8.  Testar o pacote em ambiente Windows independente, sem MinGW
    instalado ou disponível no `PATH`, contendo somente o executável,
    `libwinpthread-1.dll` e os arquivos de entrada necessários ao teste.
9.  Registrar versão do toolchain, comando de build, hash SHA-256 do
    executável, dependências PE, arquivos incluídos no pacote e
    resultado do teste independente.

Exemplo de inspeção de dependências:

``` powershell
& "<caminho-do-MinGW>\objdump.exe" -p `
    .\<diretorio-build>\jack_cli.exe |
    Select-String "DLL Name"
```

**Critério de distribuição:** não considerar a CLI Windows validada para
release apenas porque compilou. Exigir a confirmação das flags de link,
a inspeção das DLLs importadas e o teste do pacote em Windows sem MinGW.
A dependência `libwinpthread-1.dll` deve permanecer explícita no pacote.

### Estado da fase

A integração permanente das opções de vinculação estática no CMake e a
validação funcional descrita acima foram concluídas. O teste em Windows
sem MinGW também foi confirmado pelo responsável. A alteração está
tecnicamente validada para os cenários executados e pode ser considerada
concluída no escopo desta fase.

Não foi realizado commit, tag, release ou push nesta atividade.

------------------------------------------------------------------------

## 8. Comparador XML --- primeira avaliação e correções solicitadas em 25/11/2026

### Objetivo e decisões

O Comparador XML compara estruturalmente XML léxico e sintático do
JackCompiler com referências Nand2Tetris. A implementação reside no
`jack_core`, utiliza pugixml 1.16 e não expõe tipos pugixml na interface
pública.

Decisões aprovadas e preservadas:

-   Arquivos exportados: `Nome_lexico.xml` e `Nome_sintatico.xml`.
-   Referências: `NomeT.xml` para léxico e `Nome.xml` para sintático.
-   Raízes esperadas: `<tokens>` para léxico e `<class>` para sintático.
-   Comparação estrutural de nomes, hierarquia, quantidade e ordem dos
    elementos, atributos e conteúdo textual.
-   Ordem textual de atributos não é significativa.
-   Whitespace estrutural entre elementos pode ser ignorado; conteúdo
    terminal deve ser preservado integralmente, inclusive espaços
    iniciais/finais, múltiplos espaços e conteúdo formado somente por
    whitespace.
-   Comentários, declaração XML e instruções de processamento são
    ignorados.
-   DTD efetivo é rejeitado; não se deve resolver entidades ou recursos
    externos.
-   Limite padrão de 20 divergências exibidas, com contagem total
    preservada.
-   Acesso exclusivamente pelo menu interativo da CLI: opção 10 para XML
    léxico e opção 11 para XML sintático. Não introduzir o comando não
    interativo `compare-xml`.

### Arquitetura e arquivos

-   `core/include/jack/xml/comparadorxml.h` --- API pública.
-   `core/src/xml/comparadorxml.cpp` --- parsing e comparação com
    pugixml encapsulada.
-   `cli/include/jack/cli/application.h` --- declaração da integração.
-   `cli/src/application.cpp` --- opções 10/11, seleção de arquivos,
    processamento e apresentação.
-   `CMakeLists.txt` --- dependência pugixml e integração dos
    componentes.
-   `third_party/pugixml/` --- distribuição pugixml 1.16, com fontes,
    cabeçalhos, licença e README.

Na implementação inicial, a CLI comparava por diretórios e nomes-base,
com busca não recursiva. A lista podia ser informada por um nome, nomes
separados por vírgula ou arquivo `.txt`; linhas vazias e comentários `#`
eram ignorados e duplicatas eram ignoradas com aviso. Esse fluxo foi
substituído pela readequação registrada na seção 9. Correspondências
históricas: - léxico: referência `<Nome>T.xml`, gerado
`<Nome>_lexico.xml`; - sintático: referência `<Nome>.xml`, gerado
`<Nome>_sintatico.xml`.

O core recebe strings XML em memória e retorna `XMLComparisonResult`,
com estados `Equivalent`, `Different`, `InvalidExpectedXML`,
`InvalidActualXML`, `IncompatibleDocuments` e `InternalError`. Não
acessa arquivos, diretórios, terminal ou Qt.

### Primeira avaliação independente

O Testador reportou resultados positivos em TST-01 a TST-07, TST-11 a
TST-15 e TST-16, com ressalvas documentadas. TST-10 foi adaptado: três
classes reais disponíveis foram comparadas por tipo, 3/3 equivalentes em
léxico e 3/3 em sintático. TST-17 foi considerado não aplicável por
causa da decisão posterior de usar menu interativo. TST-08 não foi
executado, TST-09 ficou bloqueado e TST-18 foi parcial.

A primeira avaliação identificou dois defeitos que impedem a aprovação:

**DEF-XML-01 --- colisão nos nomes sugeridos pelos exportadores.** Ambos
sugeriam `Nome.xml`, permitindo que a exportação sintática
sobrescrevesse a léxica.

**DEF-XML-02 --- detecção textual indevida de DTD.** A implementação
procurava a sequência literal `<!DOCTYPE` no texto XML e rejeitava
documentos válidos quando a sequência aparecia em comentário ou CDATA.

### Correções implementadas após a primeira avaliação

**DEF-XML-01:** em `cli/src/application.cpp`, os destinos sugeridos
foram separados: - exportação léxica: `<nome-base>_lexico.xml`; -
exportação sintática: `<nome-base>_sintatico.xml`.

Os geradores continuam responsáveis por produzir o conteúdo XML; a
nomenclatura dos arquivos é definida pelo fluxo de exportação da CLI.

**DEF-XML-02:** em `core/src/xml/comparadorxml.cpp`, foi removida a
busca textual por `<!DOCTYPE`. O parsing passa a solicitar
`pugi::parse_doctype` e inspeciona os nós de primeiro nível em busca de
`pugi::node_doctype`. Assim, a sequência dentro de comentário ou CDATA
não é classificada como DTD. Uma declaração DOCTYPE efetiva continua
sendo rejeitada após o parsing. Não é configurado resolver externo; a
implementação não deve carregar recursos externos.

Foi preparado o arquivo `tests/comparadorxml_regression_tests.cpp` com
quatro casos: 1. sequência `<!DOCTYPE` em comentário --- deve ser
aceita; 2. sequência `<!DOCTYPE` em CDATA --- deve ser aceita como
conteúdo; 3. DOCTYPE efetivo no XML de referência --- deve ser
rejeitado; 4. DOCTYPE efetivo no XML gerado, incluindo identificador
externo --- deve ser rejeitado.

Foi acrescentada ao `CMakeLists.txt` a opção
`BUILD_XML_COMPARATOR_REGRESSION_TESTS`, desativada por padrão. Quando
habilitada, cria o alvo `comparadorxml_regression_tests` e registra-o no
CTest. Os quatro casos foram preparados pelo Desenvolvedor e
posteriormente compilados e executados pelo responsável no checkout
Windows, conforme os resultados registrados abaixo.

### Estado de integração e validação

Após a aplicação do pacote de correções no checkout Windows do
responsável, foram executados os seguintes comandos:

``` powershell
cmake -S . -B build-cli -DBUILD_GUI=OFF -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build-cli --target jack_cli comparadorxml_regression_tests
ctest --test-dir build-cli --output-on-failure
```

Resultados informados pelo responsável:

-   Configuração CMake concluída com sucesso.
-   `jack_pugixml`, `jack_core` e `jack_cli` compilados com sucesso.
-   `comparadorxml_regression_tests` compilado e vinculado com sucesso.
-   CTest: 1/1 teste aprovado, 100% dos testes executados sem falhas.

O conjunto automatizado contempla quatro casos relacionados à detecção
de DTD: sequência textual em comentário, sequência em CDATA, DTD efetivo
na referência e DTD efetivo no XML gerado com identificador externo.

Esses resultados comprovam a execução bem-sucedida dos testes
automatizados preparados para DEF-XML-02. Não representam aprovação
integral do Comparador XML nem substituem a avaliação independente do
Testador.

A correção DEF-XML-01 está presente no código da CLI, com nomes
sugeridos distintos para os arquivos léxico e sintático. Sua verificação
específica pelos cenários de exportação ainda deve ser registrada.

A nova avaliação independente do Testador permanece obrigatória.

### Encerramento da primeira rodada de correções

A lista de pendências acima foi superada parcialmente pela segunda
avaliação independente, conforme o relato posterior do Testador: a
nomenclatura dos exportadores foi confirmada funcionalmente e os quatro
cenários de DTD foram aprovados. A avaliação integral do Comparador XML
permaneceu em andamento e, posteriormente, originou a solicitação de
readequação da interface registrada na seção 9.

Não foi realizado commit, tag, release ou push nesta atividade.

------------------------------------------------------------------------

# Registro de mudanças deste handoff

## 22/11/2026 --- Encerramento da fase VMCodeGenerator

-   Consolidado o estado dos componentes `SymbolTable`, `VMWriter` e
    `VMCodeGenerator`.
-   Registrados os arquivos do gerador e dos testes identificados no
    pacote de checkout.
-   Documentada a integração da CLI, sem presumir integração da GUI.
-   Registrado build de `jack_core` e `jack_cli` no checkout empacotado,
    com GCC 14.2.0/CMake e GUI desativada.
-   Registrada comparação byte a byte dos 11 arquivos VM regenerados com
    os arquivos fornecidos.
-   Registrados resultados relatados pelo usuário no VM Emulator desktop
    e no emulador online oficial.
-   Registrada a decisão de encerrar a fase sem correção especulativa.
-   Nenhum commit, tag, release ou push foi realizado por esta
    atividade.

## 24/11/2026 --- Registro da integração de runtimes GCC e revisão do handoff

-   Registrada a integração e validação da vinculação estática dos
    runtimes GCC no `jack_cli` para builds Windows com MinGW.
-   Incluídos os comandos de configuração/build, evidências de link e
    dependências PE, testes comparativos e procedimento para futuras
    distribuições Windows.
-   Reposicionada a seção de vinculação estática antes do registro de
    mudanças, preservando a sequência estrutural do documento.
-   O status do comparador de XML foi marcado como não confirmado no
    checkout atual; o handoff anterior o registrava como pendente, mas
    não foi fornecido checkout ou evidência atualizada para confirmar
    esse estado.
-   Nenhuma operação Git foi realizada.

## Histórico anterior preservado

As instruções originais de papel, limites arquiteturais e entregas deste
handoff foram mantidas e ampliadas para refletir o estado e as decisões
desta fase.

## 25/11/2026 --- Implementação do Comparador XML e correções solicitadas pelo Testador

-   Incorporado ao handoff o estado da implementação do Comparador XML,
    substituindo a referência anterior de estado não confirmado.
-   Registrados a arquitetura, os arquivos, as decisões aprovadas, a
    integração no menu interativo e os resultados da primeira avaliação
    independente.
-   Preparada a correção dos nomes sugeridos pelos exportadores léxico e
    sintático, evitando colisão entre `Nome_lexico.xml` e
    `Nome_sintatico.xml`.
-   Substituída a detecção textual de DTD por identificação estrutural
    de `pugi::node_doctype`, preservando a rejeição de DTD efetivo e
    evitando falsos positivos em comentários/CDATA.
-   Preparado um alvo opcional de testes de regressão para os dois
    defeitos; os testes não foram executados pelo Desenvolvedor.
-   A implementação corrigida ainda depende de compilação no checkout
    Windows do responsável e de nova avaliação independente do Testador.
-   Removido o handoff separado `comparador_xml_implementacao.md` do
    pacote de trabalho; seu conteúdo técnico foi incorporado a este
    documento.
-   Nenhuma operação Git foi realizada.

## 25/11/2026 --- Aplicação e validação automatizada das correções no Windows

-   O responsável aplicou o pacote de correções ao checkout local.
-   Foram removidos os documentos auxiliares `README_CORRECOES.md` e
    `docs/contexto/handoffs/comparador_xml_implementacao.md`,
    consolidando o registro técnico neste handoff.
-   A configuração CMake foi concluída com `BUILD_GUI=OFF` e
    `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
-   Os alvos `jack_cli` e `comparadorxml_regression_tests` foram
    compilados com sucesso no Windows.
-   O CTest registrou 1/1 teste aprovado, contemplando os quatro casos
    automatizados de regressão relacionados à detecção de DTD.
-   A verificação funcional específica dos nomes sugeridos pelos
    exportadores permanece pendente.
-   A nova avaliação independente do Testador permanece obrigatória.
-   Nenhuma operação Git foi realizada.

## 9. Readequação da interface do Comparador XML --- 28/11/2026

### Solicitação e comportamento aprovado

Após a segunda avaliação funcional, o Testador informou resultados
positivos para as correções DEF-XML-01 e DEF-XML-02 e solicitou
simplificação do fluxo da CLI. O usuário seleciona o tipo de comparação
no menu e informa diretamente dois caminhos:

1.  caminho do XML de referência;
2.  caminho do XML gerado.

As opções independentes permanecem: opção 10 --- Comparar XML léxico;
opção 11 --- Comparar XML sintático. Os arquivos podem estar em
diretórios distintos e não precisam obedecer a uma convenção de nomes.

Foram removidos do fluxo de comparação: seleção de diretórios, busca por
nome-base, listas separadas por vírgula, arquivo `.txt`, processamento
em lote e busca não recursiva. A alteração não modifica o fluxo de
exportação dos XML.

### Implementação

A alteração ficou restrita a `cli/src/application.cpp`, no método
`Application::compararXml(bool lexico)`:

-   solicita o caminho do XML de referência e o caminho do XML gerado;
-   verifica existência e tipo regular dos caminhos usando
    `std::filesystem`;
-   abre os dois arquivos em modo binário e verifica falhas de
    abertura/leitura;
-   passa os conteúdos em memória ao `jack::xml::ComparadorXml` com o
    tipo léxico ou sintático correspondente;
-   preserva a apresentação de equivalência, divergências, caminhos
    estruturais, descrições, valores esperado/gerado, total de
    divergências e localização de erros de parsing;
-   retorna ao fluxo normal da CLI; `processarOpcao()` mantém a pausa
    existente antes da reapresentação do menu principal.

Não foram alterados `jack::xml::ComparadorXml`, sua interface pública,
pugixml 1.16, `jack_core`, regras estruturais, segurança do parser,
geradores XML, exportadores, opções do menu, integração VM ou CMake. Não
foi adicionado teste automatizado específico para a interação da CLI;
esses cenários permanecem para avaliação independente.

### Arquivo modificado

-   `cli/src/application.cpp` --- substituição do fluxo de
    diretórios/listas/lote por comparação individual de dois caminhos
    explícitos.

Nenhum outro arquivo de código foi alterado nesta readequação.

### Build técnico realizado pelo Desenvolvedor

Ambiente Linux do Desenvolvedor: GCC 14.2.0 e CMake (versão detectada
pelo ambiente: 3.31.6). Com GUI desativada e testes de regressão
habilitados:

``` bash
cmake -S . -B build -DBUILD_GUI=OFF -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build --target jack_cli comparadorxml_regression_tests -j2
```

Resultado: configuração concluída e os alvos `jack_cli` e
`comparadorxml_regression_tests` compilados e vinculados com sucesso. O
CTest foi executado com `ctest --test-dir build --output-on-failure`:
1/1 teste aprovado, sem falhas. Esse resultado confirma o conjunto
automatizado de regressão do comparador, mas não substitui a compilação
Windows nem a avaliação independente do Testador.

Também foram realizados testes manuais de fumaça da CLI no Linux, usando
diretórios e nomes de arquivos com espaços: - opção 10: comparação
léxica equivalente entre dois caminhos explícitos --- resultado
equivalente; - opção 11: comparação sintática equivalente entre dois
caminhos explícitos --- resultado equivalente; - caminho do XML gerado
inexistente --- diagnóstico de arquivo não encontrado; - XML gerado
malformado --- diagnóstico de parsing com linha e coluna; - documentos
divergentes --- divergência textual identificada com caminho estrutural
e valores de referência/gerado; - após a operação, a CLI reapresentou o
menu principal.

Esses testes manuais não cobrem falha real de permissão de leitura nem
substituem a matriz completa do Testador. Não foi executado nesta etapa
teste de regressão funcional do compilador VM.

### Verificações pendentes para o Testador

1.  Comparação léxica por dois caminhos explícitos.
2.  Comparação sintática por dois caminhos explícitos.
3.  Arquivos em diretórios diferentes e caminhos com espaços.
4.  Caminho de referência inexistente e caminho do XML gerado
    inexistente.
5.  Falha de leitura de um dos arquivos.
6.  XML malformado e diagnóstico de linha/coluna.
7.  Equivalência com formatação diferente e identificação de
    divergências.
8.  Retorno ao menu principal após a comparação.
9.  Regressão das funcionalidades de compilação VM.
10. Repetição dos cenários DEF-XML-01 e DEF-XML-02, conforme matriz
    atualizada pelo Testador.

### Estado após a avaliação independente

A readequação foi compilada pelo responsável no Windows, com
`BUILD_GUI=OFF` e `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`. Os alvos
`jack_cli` e `comparadorxml_regression_tests` foram compilados com
sucesso e o CTest registrou 1/1 teste aprovado.

O responsável também executou no Windows comparações reais de
ArrayTest: - léxico: `MainT_original.xml` versus `Main_lexico.xml` ---
documentos equivalentes; - sintático: `Main_original.xml` versus
`Main_sintatico.xml` --- documentos equivalentes.

O SHA-256 informado para `build-cli\jack_cli.exe` produzido nessa
compilação foi:

`872C19742D981CD3B7A4DE58C468CA3D8794C77E08D0C7D363A9D8225D0B80FE`

A avaliação independente posterior do Testador aprovou os cenários da
interface, inclusive caminhos com espaços, arquivos inexistentes,
diretório no lugar de arquivo, XML malformado, linha/coluna, raiz
incompatível e retorno ao menu após sucesso ou erro. O Testador também
repetiu os cenários DEF-XML-01 e DEF-XML-02 e os aprovou.

A regressão VM e a validação de distribuição Windows estão consolidadas
na seção 10. A implementação do Comparador XML e sua avaliação
independente foram encerradas. Não há pendência de código identificada
para esta fase.

Não foi realizado commit, tag, release ou push.

------------------------------------------------------------------------

## 10. Encerramento do Comparador XML e regressão independente --- 28/11/2026

### 10.1. Parecer e escopo avaliado

O Testador concluiu a avaliação independente da implementação do
Comparador XML, incluindo as correções DEF-XML-01 e DEF-XML-02, a
interface readequada e a regressão das funcionalidades de geração VM. O
Desenvolvedor analisou o relatório conclusivo e manifestou parecer
favorável ao encerramento.

A interface final permanece: - opção 10 --- Comparar XML léxico; - opção
11 --- Comparar XML sintático.

Cada operação solicita exclusivamente o caminho do XML de referência e o
caminho do XML gerado. Os arquivos podem estar em diretórios distintos.
Não há busca automática, nomes-base, listas de classes, arquivos CSV/TXT
ou comparação em lote no fluxo final.

A alteração da interface substituiu expressamente as propostas originais
do Analista de comando `compare-xml`, comparação por diretórios e
processamento em lote. Essas propostas não são defeitos pendentes: foram
substituídas por decisão posterior do responsável pelo projeto. Códigos
de saída específicos e ajuda de comando também não se aplicam ao fluxo
interativo final.

### 10.2. Resultados DEF-XML-01 e DEF-XML-02

**DEF-XML-01 --- colisão nos nomes dos XML exportados: APROVADO.**

O Testador confirmou no Windows 11 que as exportações léxica e sintática
produzem arquivos distintos, respectivamente `Nome_lexico.xml` e
`Nome_sintatico.xml`, preservando os arquivos e permitindo repetir as
exportações sem erro.

**DEF-XML-02 --- identificação de DTD: APROVADO.**

Foram aprovados os cenários: - sequência `<!DOCTYPE fake>` dentro de
comentário --- aceita; - sequência `<!DOCTYPE fake>` dentro de CDATA ---
aceita; - DTD efetivo no XML de referência --- rejeitado; - DTD efetivo
no XML gerado --- rejeitado.

Os três cenários principais também foram reproduzidos no executável
Windows: comentário e CDATA foram aceitos e DTD efetivo foi rejeitado
com diagnóstico de DTD não suportado.

### 10.3. Readequação da interface --- resultados do Testador

O Testador executou no Windows 11 e aprovou:

  Cenário                                   Resultado
  ----------------------------------------- -----------
  Comparação léxica de ArrayTest            PASS
  Comparação sintática de ArrayTest         PASS
  Caminhos contendo espaços                 PASS
  Arquivo de referência inexistente         PASS
  Arquivo gerado inexistente                PASS
  Diretório informado no lugar de arquivo   PASS
  XML malformado                            PASS
  Diagnóstico de linha e coluna             PASS
  Raiz XML incompatível                     PASS
  Retorno ao menu após sucesso              PASS
  Retorno ao menu após erro                 PASS
  Repetição das exportações                 PASS

O responsável pelo projeto também realizou comparações reais de
ArrayTest no Windows: - léxico: `MainT_original.xml` versus
`Main_lexico.xml` --- `[OK] Os documentos XML são equivalentes.`; -
sintático: `Main_original.xml` versus `Main_sintatico.xml` ---
`[OK] Os documentos XML são equivalentes.`.

Essas duas execuções foram realizadas pelo responsável e são distintas
da avaliação independente do Testador.

### 10.4. Validação da distribuição em Windows independente

O Testador extraiu o executável e a DLL fornecida em:

`C:\Teste JackCompiler\Aplicacao`

A aplicação iniciou e executou os testes funcionais no outro computador
Windows 11, sem instalação de Qt, CMake ou MinGW. O conjunto distribuído
foi suficiente para o ambiente efetivamente testado.

Esta validação da distribuição não possui identificador individual
próprio. O identificador W-00 corresponde especificamente à
inicialização do executável no ambiente Windows independente. O
identificador W-13 corresponde exclusivamente ao teste de falha de
permissão de leitura do arquivo XML gerado, descrito no relatório do
Testador; não identifica a validação da distribuição.

Limite: não extrapolar o resultado para todas as versões, arquiteturas
ou configurações possíveis do Windows. O relatório não apresenta hash
coletado no computador independente para comparação criptográfica com o
executável originalmente encaminhado.

### 10.5. Regressão VM --- W-12

O Testador compilou os seis projetos oficiais do Nand2Tetris Project 11
a partir de 11 arquivos Jack, utilizando o modo não interativo
existente:

`jack_cli.exe --compile <diretorio> --output <diretorio>`

Todos os projetos retornaram código de saída zero e produziram a
quantidade esperada de arquivos VM:

  Projeto           Arquivos Jack   Arquivos VM esperados/gerados Resultado
  --------------- --------------- ------------------------------- -----------
  Seven                         1                             1/1 PASS
  ConvertToBin                  1                             1/1 PASS
  Square                        3                             3/3 PASS\*
  Average                       1                             1/1 PASS
  Pong                          4                             4/4 PASS
  ComplexArrays                 1                             1/1 PASS
  **Total**                **11**                       **11/11** **PASS**

\* Em Square, `PASS*` refere-se exclusivamente à compilação dos três
arquivos Jack e à geração dos três arquivos VM esperados. A avaliação
funcional é apresentada separadamente: movimentação aprovada;
redimensionamento não aprovado.

Os arquivos foram executados no VM Emulator desktop. Seven,
ConvertToBin, Average, ComplexArrays e Pong apresentaram os resultados
esperados. Square permitiu movimentação, mas não redimensionamento.

**Ressalva de Square:** o comportamento de redimensionamento também foi
reproduzido pelo Testador com o compilador oficial do Nand2Tetris.
Portanto, não há evidência para atribuir essa limitação ao JackCompiler.
O resultado não foi tratado como defeito da implementação.

A conclusão do Testador foi de que não foram identificadas regressões
funcionais na geração VM associadas às alterações do Comparador XML,
dentro dos projetos e cenários avaliados. Isso não constitui prova de
correção de todas as construções Jack.

### 10.6. Identificação do executável Windows

O responsável compilou a versão readequada no checkout Windows e
informou o seguinte SHA-256 para `build-cli\\jack_cli.exe`:

`872C19742D981CD3B7A4DE58C468CA3D8794C77E08D0C7D363A9D8225D0B80FE`

O hash identifica o binário produzido naquela compilação. Não foi
fornecido hash independente do arquivo executado no computador do
Testador; assim, a correspondência do binário da avaliação é baseada no
processo de entrega e no relatório do Testador, não em verificação
criptográfica bilateral.

### 10.7. Parecer do Desenvolvedor e encerramento

Com base na implementação, nas evidências de compilação, nos testes
realizados pelo responsável e no relatório conclusivo do Testador, o
Desenvolvedor declarou-se favorável ao encerramento.

Estado final: - implementação do Comparador XML: concluída; - integração
ao `jack_core` e à CLI: concluída; - DEF-XML-01: aprovado; - DEF-XML-02:
aprovado; - interface final opções 10 e 11: aprovada; - tratamento de
erros e caminhos: aprovado nos cenários executados; - distribuição
Windows: validada no ambiente independente testado, com a limitação de
generalização registrada; - regressão VM W-12: compilação e geração dos
arquivos VM aprovadas nos seis projetos; validação funcional aprovada
nos cenários avaliados de Seven, ConvertToBin, Average, ComplexArrays e
Pong; em Square, movimentação aprovada e redimensionamento não
aprovado; - avaliação independente: concluída e aprovada.

Não foi identificada pendência técnica que justifique manter a
implementação aberta ou realizar novas modificações de código nesta
fase.

Não foram realizados commit, tag, release ou push. Essas operações
permanecem condicionadas à autorização explícita do responsável pelo
projeto.

------------------------------------------------------------------------

## 11. Registro de mudanças --- atualização de 28/11/2026

-   Atualizada a data do handoff para 28/11/2026.
-   Atualizada a seção de limitações para remover pendências do
    Comparador XML que foram superadas pela avaliação independente.
-   Atualizado o estado da seção 9 com a compilação Windows, o CTest
    1/1, as comparações reais ArrayTest e o SHA-256 do executável.
-   Acrescentada a seção 10 com os resultados conclusivos DEF-XML-01,
    DEF-XML-02, interface, validação da distribuição Windows
    independente e regressão VM W-12. A distribuição não possui
    identificador individual de teste; W-00 identifica a inicialização
    no ambiente independente e W-13 identifica a falha de permissão.
-   Registradas explicitamente as diferenças entre a especificação
    original do Analista e o escopo final aprovado pelo responsável.
-   Registradas as limitações de rastreabilidade do hash do executável e
    de generalização do teste de distribuição Windows.
-   Registrada a manifestação favorável do Desenvolvedor ao
    encerramento.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 12. VMTranslator --- Parte 1: implementação, integração e correção Unicode --- 28/11/2026

### 12.1. Objetivo e delimitação da fase

Foi iniciada a implementação do VMTranslator, responsável por traduzir
arquivos da linguagem VM para Assembly Hack, conforme a especificação
técnica revisada e o Adendo Técnico aprovados pelo responsável pelo
projeto.

A implementação atual corresponde exclusivamente à **Parte 1**. Seu
escopo compreende:

-   parser incremental de comandos VM;
-   tradução dos comandos aritméticos e lógicos;
-   tradução dos comandos de acesso à memória;
-   tratamento do segmento `static`, incluindo validação do nome-base;
-   integração com a CLI por meio de `--translate`;
-   publicação segura do arquivo Assembly;
-   testes unitários e de integração correspondentes à Parte 1.

A Parte 2 --- fluxo de controle, funções, chamadas, retornos e bootstrap
--- não foi implementada nem está autorizada nesta etapa.

### 12.2. Decisão arquitetural obrigatória --- DEC-VMT-01

A implementação deve preservar integralmente o fluxo Jack → VM já
existente.

Decisões aprovadas:

-   `--compile` permanece como entrada do fluxo Jack → VM.
-   `--translate` recebe exclusivamente arquivos `.vm` ou diretórios
    contendo arquivos `.vm`.
-   `--compile-asm` foi excluído.
-   VM → Assembly e Jack → VM são fluxos independentes.
-   O VMTranslator não pode exigir refatoração, reestruturação ou
    alteração das interfaces internas do fluxo Jack → VM.
-   A implementação não deve introduzir regressões no compilador Jack →
    VM.

A implementação da Parte 1 não reutiliza nem refatora `VMWriter`.

### 12.3. Arquitetura e componentes implementados

Foram implementados no `jack_core` os componentes:

-   `VMParser`;
-   `AssemblyCodeWriter`;
-   `VMTranslator`.

O Core recebe fluxos `std::istream&` e `std::ostream&`, sem dependência
de filesystem e sem dependência de Qt.

O parser utiliza os contratos técnicos aprovados:

-   `ParserAdvanceResult`;
-   `VMCommand`;
-   `VMParserError`;
-   método `advance()`.

Comportamentos previstos no contrato:

-   EOF e erro são estados terminais persistentes;
-   comandos da Parte 1 são reconhecidos e interpretados;
-   comandos sintaticamente válidos, mas não suportados nesta fase, são
    diferenciados de comandos inválidos;
-   comandos da Parte 2 não podem ser aceitos silenciosamente como
    implementados;
-   diagnósticos preservam a origem e a natureza do erro.

O `AssemblyCodeWriter` é responsável pela emissão tipada de Assembly. O
`VMTranslator` coordena a leitura dos comandos e a geração da saída.

### 12.4. Regras funcionais e contratos aprovados

#### Tradução aritmética e lógica

A Parte 1 contempla os comandos aritméticos/lógicos previstos na
especificação, incluindo:

-   `add`;
-   `sub`;
-   `neg`;
-   `eq`;
-   `gt`;
-   `lt`;
-   `and`;
-   `or`;
-   `not`.

A implementação utiliza rótulos internos para as operações de
comparação, com contadores que devem manter a unicidade no contexto de
tradução aplicável.

#### Acesso à memória

A Parte 1 contempla os segmentos:

-   `constant`;
-   `local`;
-   `argument`;
-   `this`;
-   `that`;
-   `pointer`;
-   `temp`;
-   `static`.

Os limites de `pointer` e `temp` devem ser validados conforme a
especificação.

#### Nome-base de `static`

Contrato aprovado:

`[A-Za-z_.$:][A-Za-z0-9_.$:]*`

Não é permitido sanitizar, converter ou substituir silenciosamente
caracteres do nome-base. Nomes inválidos devem ser rejeitados antes da
publicação do Assembly.

A validação pertence à Parte 1. Regras adicionais de símbolos de funções
da Parte 2 não devem ser antecipadas.

#### Tradução de diretórios

A CLI deve:

-   processar apenas arquivos `.vm` diretamente no diretório informado;
-   não realizar busca recursiva;
-   ordenar os arquivos alfabeticamente;
-   gerar um único arquivo `<diretorio>/<diretorio>.asm`;
-   manter os contadores de comparação de forma global entre os
    arquivos;
-   identificar corretamente o arquivo de origem dos símbolos `static`.

### 12.5. Publicação segura do Assembly

Foi integrado o fluxo de publicação por meio do `AssemblyPublisher`, com
API de operações substituíveis para permitir testes dos cenários de
falha.

No Windows, o contrato aprovado utiliza:

-   `CreateFileW` para reserva exclusiva do arquivo temporário;
-   `FlushFileBuffers` para sincronização do temporário;
-   `MoveFileExW` quando o destino ainda não existe;
-   `ReplaceFileW` quando o destino já existe;
-   backup e recuperação de acordo com os códigos de erro documentados
    no Adendo Técnico.

Os cenários PUB-01 a PUB-14 devem ser avaliados pelo Testador. A
aprovação genérica de `assemblypublisher_tests` não deve ser
interpretada automaticamente como evidência de que todos os cenários PUB
foram cobertos; a cobertura efetiva precisa ser confrontada com os casos
do Adendo.

O contrato também estabelece que: - falha de remoção de backup após
publicação bem-sucedida gera aviso, sem invalidar a publicação; - falha
de limpeza do temporário deve ser reportada como aviso; - não se promete
garantia contra crash físico ou perda de energia; - no cenário 1177, a
recuperação deve preservar backup e temporário e informar os caminhos
caso a restauração não seja possível.

### 12.6. Integração na CLI

A interface não interativa adicionada é:

``` text
jack_cli --translate <arquivo.vm|diretorio>
```

O modo `--compile` permanece existente e separado.

O fluxo VMTranslator: 1. identifica se a entrada é arquivo `.vm` ou
diretório; 2. coleta e ordena os arquivos aplicáveis; 3. traduz os
arquivos para um buffer de Assembly; 4. interrompe o fluxo em caso de
erro de leitura ou tradução; 5. publica o arquivo `.asm` somente após a
tradução completa; 6. informa o resultado pela CLI.

A publicação do resultado não deve ocorrer se a tradução falhar ou se o
conteúdo produzido for vazio.

### 12.7. Defeito encontrado na validação Windows --- caminhos Unicode

Na primeira rodada de validação do incremento da Parte 1 no
Windows/MinGW, a configuração CMake e a compilação dos alvos foram
concluídas, mas o teste de integração `vmtranslator_cli_integration`
falhou no cenário de arquivo individual.

O cenário utilizava um diretório com o nome:

`entrada com espaços ç`

A exceção observada foi:

``` text
std::filesystem::filesystem_error
Cannot convert character sequence: Illegal byte sequence
```

A inspeção de `cli/src/compilador_vm_cli.cpp` identificou a conversão
direta do argumento `char*` para `std::filesystem::path` no despacho de
`--translate`, além de conversões de caminhos para strings estreitas em
pontos do fluxo.

### 12.8. Correção Unicode aplicada

Foi preparado e entregue ao responsável o pacote corretivo:

`JackCompiler_VMTranslator_Unicode_Windows_fix.zip`

A correção foi aplicada ao checkout Windows pelo responsável pelo
projeto.

A alteração registrada na camada CLI: - obtém os argumentos da linha de
comando pela representação Unicode nativa do Windows, usando
`CommandLineToArgvW`; - preserva os caminhos Unicode durante o
processamento do modo `--translate`; - revisa conversões de caminhos
para texto no fluxo VMTranslator; - preserva a formação do caminho de
saída `.asm`; - adiciona a vinculação à biblioteca `shell32`, necessária
para `CommandLineToArgvW`.

O objetivo da correção foi restrito à camada CLI. Não foi necessária
alteração no `jack_core` ou no VMTranslator para tratar a conversão dos
argumentos.

O fluxo Jack → VM não foi intencionalmente refatorado nem teve suas
interfaces alteradas nesta correção.

### 12.9. Build e testes executados pelo responsável no Windows

Após aplicar o pacote corretivo, o responsável executou:

``` powershell
cmake -S . -B build-cli -DBUILD_GUI=OFF -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON -DBUILD_VMTRANSLATOR_TESTS=ON

cmake --build build-cli --target jack_cli vmtranslator_tests assemblypublisher_tests comparadorxml_regression_tests

ctest --test-dir build-cli --output-on-failure
```

Resultados informados pelo responsável:

  Teste                              Resultado      Tempo
  ---------------------------------- ----------- --------
  `comparadorxml_regression_tests`   Aprovado      0,15 s
  `vmtranslator_tests`               Aprovado      0,13 s
  `vmtranslator_cli_integration`     Aprovado      2,29 s
  `assemblypublisher_tests`          Aprovado      0,10 s

Resultado geral:

-   Configuração CMake: concluída.
-   Alvos `jack_cli`, `vmtranslator_tests`, `assemblypublisher_tests` e
    `comparadorxml_regression_tests`: compilados com sucesso.
-   CTest: **4/4 testes aprovados (100%)**.
-   A integração CLI, que havia falhado com o caminho contendo `ç`,
    passou após a correção.

Esses resultados são evidências fornecidas pelo responsável e demonstram
a execução dos testes automatizados no checkout Windows informado. Não
são a avaliação independente do Testador.

### 12.10. Situação da validação independente

O responsável solicitou ao Testador uma avaliação independente da Parte
1, com plano de testes abrangendo:

-   parser VM;
-   tradução aritmética e lógica;
-   acesso à memória;
-   validação do segmento `static`;
-   integração CLI para arquivo e diretório;
-   caminhos Unicode no Windows;
-   publicação segura e cenários PUB-01 a PUB-14;
-   cinco testes oficiais do Nand2Tetris Project 07;
-   regressão do fluxo Jack → VM, conforme DEC-VMT-01.

O Testador deverá consultar a especificação revisada, o Adendo Técnico,
as decisões aprovadas e o checkout efetivamente aplicado antes de
iniciar a avaliação.

A aprovação dos quatro testes CTest não substitui a aprovação dos cinco
testes oficiais do Project 07.

**Condição obrigatória para avançar à Parte 2:** aprovação independente
dos cinco testes oficiais do Project 07, além do atendimento dos
requisitos obrigatórios da Parte 1 e ausência de regressões atribuíveis
ao incremento no fluxo Jack → VM.

Até que o parecer independente seja concluído, a Parte 1 permanece
implementada e integrada, mas **não está formalmente aprovada para
avanço à Parte 2**.

### 12.11. Arquivos e rastreabilidade

Componentes do Core registrados como parte da implementação:

-   `core/include/jack/vmtranslator/` --- interfaces do VMTranslator;
-   `core/src/vmtranslator/` --- implementações do VMTranslator.

Integração CLI e publicação:

-   `cli/src/compilador_vm_cli.cpp` --- despacho e fluxo de tradução VM
    → Assembly;
-   `cli/include/jack/cli/compilador_vm_cli.h` --- interface da CLI;
-   `CMakeLists.txt` --- integração dos componentes, testes e
    dependência Windows necessária à correção Unicode;
-   componentes de `AssemblyPublisher` e respectivos testes, conforme a
    organização efetiva do checkout.

Testes: - `vmtranslator_tests`; - `vmtranslator_cli_integration`; -
`assemblypublisher_tests`; - `comparadorxml_regression_tests` (regressão
já existente do Comparador XML, executada em conjunto).

A lista acima identifica os componentes e alvos conhecidos nesta fase.
Antes de qualquer nova alteração, confirmar no checkout os caminhos
exatos, o estado da working tree e a lista efetiva de arquivos
modificados.

### 12.12. Limitações, riscos e pendências

1.  A avaliação independente do Testador ainda está pendente.
2.  Os cinco testes oficiais do Project 07 ainda não têm resultado
    independente registrado neste handoff.
3.  A cobertura efetiva dos cenários PUB-01 a PUB-14 precisa ser
    conferida individualmente com o Adendo Técnico.
4.  A regressão completa Jack → VM, incluindo os seis programas do
    Project 11, deve ser avaliada pelo Testador para esta fase;
    resultados históricos anteriores ao VMTranslator não substituem essa
    verificação.
5.  O CTest 4/4 foi executado pelo responsável, não pelo Testador.
6.  Não foi registrado nesta atualização o branch, commit ou estado
    atual da working tree do checkout Windows.
7.  Não foi registrado hash SHA-256 do executável `jack_cli.exe` após a
    correção Unicode.
8.  A Parte 2 não foi implementada e não deve ser iniciada antes do
    cumprimento da condição de aprovação.
9.  Nenhum commit, tag, release ou push foi realizado nesta fase.

### 12.13. Estado atual da fase

  ---------------------------------------------------------------------
  Dimensão                           Estado
  ---------------------------------- ----------------------------------
  Implementação da Parte 1           Concluída no escopo autorizado

  Integração ao `jack_core`          Concluída

  Integração CLI `--translate`       Concluída

  Correção de caminhos Unicode no    Aplicada e CTest aprovado
  Windows

  Build Windows dos alvos            Aprovado
  solicitados

  CTest Windows                      4/4 aprovado

  Avaliação independente do Testador Pendente

  Cinco testes oficiais Project 07   Pendentes de avaliação
                                     independente

  Autorização para Parte 2           Ainda não satisfeita

  Operações Git                      Nenhuma realizada
  ---------------------------------------------------------------------

### 12.14. Orientação para continuidade

A próxima atividade do Desenvolvedor depende do relatório independente
do Testador.

-   Se aprovado, aguardar a decisão explícita do responsável para
    iniciar a Parte 2.
-   Se reprovado, analisar cada defeito, solicitar autorização/escopo de
    correção quando necessário, corrigir com teste de regressão e
    entregar novo incremento.
-   Se inconclusivo, obter as evidências, documentos ou recursos
    ausentes antes de decidir.

Não implementar funções, fluxo de controle, chamadas, retornos,
bootstrap ou pré-análise global de símbolos antes da aprovação exigida.

Não realizar commit, tag, release ou push sem autorização explícita.

------------------------------------------------------------------------

## 13. Registro de mudanças --- atualização VMTranslator de 28/11/2026

-   Incorporado o estado da implementação do VMTranslator Parte 1.
-   Registrada a decisão arquitetural DEC-VMT-01 e a independência entre
    Jack → VM e VM → Assembly.
-   Documentados os componentes `VMParser`, `AssemblyCodeWriter` e
    `VMTranslator`, contratos de parser, comandos suportados e regras de
    `static`.
-   Registrados os requisitos de integração CLI e publicação segura do
    Assembly.
-   Documentada a falha original de conversão de caminhos Unicode no
    Windows/MinGW e a correção via `CommandLineToArgvW`.
-   Registrado o pacote corretivo aplicado pelo responsável e a execução
    Windows com CTest 4/4 aprovado.
-   Registrada a necessidade de avaliação independente, incluindo os
    cinco testes oficiais do Project 07, os cenários PUB-01 a PUB-14 e a
    regressão Jack → VM.
-   Explicitado que a Parte 2 permanece bloqueada até a aprovação
    independente exigida e decisão do responsável.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 14. VMTranslator --- Parte 1: complementação, avaliação independente e encerramento técnico (29/11/2026)

### 14.1. Objetivo e papel deste registro

Esta seção atualiza o handoff do **Desenvolvedor** com os fatos de
implementação, integração, correções, evidências de build fornecidas
pelo responsável e resultado da avaliação independente da VMTranslator
Parte 1.

O registro respeita a separação de responsabilidades:

-   O Desenvolvedor registra o que implementou, integrou, alterou e
    entregou, além de analisar tecnicamente o parecer recebido.
-   O Testador é responsável pelo plano e pela execução independente dos
    testes, pela classificação dos resultados e pelo parecer de
    aprovação.
-   Os resultados executados pelo responsável são identificados como
    tais, não como execução do Desenvolvedor ou do Testador.
-   Este handoff não substitui o handoff do Testador nem reproduz
    integralmente sua matriz de testes.

Documento de validação de referência: `testador(8).md`, atualizado em
29/11/2026. O parecer e as ressalvas abaixo foram confrontados com esse
documento para evitar divergência entre os registros dos dois papéis.

### 14.2. Complementação da infraestrutura de publicação segura

Após a primeira rodada de testes da Parte 1, o Testador identificou
lacunas de cobertura nos cenários PUB-04, PUB-05, PUB-09, PUB-10, PUB-11
e PUB-12. O responsável autorizou expressamente a alteração mínima da
infraestrutura de produção necessária para injetar uma falha
determinística durante a escrita do temporário em PUB-05.

Foi entregue o pacote:

`JackCompiler_Complemento_Testes_Publicacao_PUB04-05-09-10-11-12.zip`

SHA-256 registrado para o pacote:

`33795829029a852b27ec784613fcd23ff1f3b74b271d0995313a4188c2ebb58f`

O complemento foi aplicado ao checkout de avaliação pelo Testador e
revisado independentemente. A mudança de produção foi delimitada à
infraestrutura do `AssemblyPublisher`/CLI para permitir a substituição
controlada das operações de publicação e da escrita temporária nos
testes. Não houve alteração do núcleo do VMTranslator, do parser, do
gerador Assembly ou do fluxo Jack → VM.

A infraestrutura passou a permitir a simulação determinística de falha
de escrita parcial do temporário, sem depender de falta de espaço,
interrupção física ou condição de corrida. A execução normal continua
utilizando o mecanismo de escrita de produção.

Arquivos do complemento, conforme o pacote entregue:

-   `CMakeLists.txt`;
-   `cli/include/jack/cli/assemblypublisher.h`;
-   `cli/src/assemblypublisher.cpp`;
-   `cli/src/compilador_vm_cli.cpp`;
-   `tests/assemblypublisher_tests.cpp`;
-   `tests/vmtranslator_cli_integration.cmake`;
-   `tests/assemblypublisher_windows_tests.cpp`;
-   `COMPLEMENTO_TESTES_PUB_01_14_README.txt`.

A lista acima descreve os arquivos incluídos no pacote complementar. Não
substitui a conferência do estado atual do checkout nem afirma que não
existam outras alterações locais.

### 14.3. Estratégia técnica dos cenários complementados

O complemento tratou os seis cenários solicitados da seguinte forma:

  ---------------------------------------------------------------------
  Cenário                            Estratégia registrada
  ---------------------------------- ----------------------------------
  PUB-04 --- erro de parsing com     Integração da CLI, verificando
  destino inexistente                falha e ausência do Assembly final

  PUB-05 --- falha durante escrita   Injeção determinística de falha
  do temporário                      durante escrita parcial

  PUB-09 --- falha na restauração do Simulação das operações, com
  backup                             verificação dos arquivos
                                     recuperáveis e diagnóstico

  PUB-10 --- concorrência na criação Integração Win32 real, com
  do destino                         processo concorrente criando o
                                     destino

  PUB-11 --- destino bloqueado/sem   Integração Win32 real por handle
  permissão                          incompatível com
                                     exclusão/substituição

  PUB-12 --- falha ao remover backup Simulação determinística da falha
  após publicação                    de limpeza após publicação
                                     bem-sucedida
  ---------------------------------------------------------------------

A implementação complementar foi entregue separadamente da avaliação. O
Desenvolvedor não atribui a si a execução independente desses cenários.

### 14.4. Build e CTest após o complemento

O responsável aplicou o complemento ao checkout Windows e executou:

``` powershell
cmake -S . -B build-cli -DBUILD_GUI=OFF -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON -DBUILD_VMTRANSLATOR_TESTS=ON

cmake --build build-cli --target jack_cli vmtranslator_tests assemblypublisher_tests comparadorxml_regression_tests assemblypublisher_windows_tests

ctest --test-dir build-cli --output-on-failure
```

Resultado informado pelo responsável:

  Suíte                                    Resultado
  ----------------------------------- --------------
  `comparadorxml_regression_tests`              PASS
  `vmtranslator_tests`                          PASS
  `vmtranslator_cli_integration`                PASS
  `assemblypublisher_tests`                     PASS
  `assemblypublisher_windows_tests`             PASS
  **Total**                             **5/5 PASS**

Configuração CMake e compilação dos cinco alvos concluídas sem erros.
Tempo total de CTest informado: 3,03 segundos.

O resultado Windows é evidência fornecida pelo responsável, não execução
independente do Testador.

### 14.5. Parecer independente do Testador --- 29/11/2026

O Testador concluiu a avaliação da Parte 1 com **parecer favorável e
aprovação técnica**.

O parecer foi baseado na especificação revisada e no Adendo Técnico
PUB-01 a PUB-14 aprovados pelo responsável. O handoff do Testador
registra os seguintes resultados e proveniências:

**Build e testes automatizados**

-   Linux --- CTest 4/4 PASS, executado pelo Testador.
-   Windows --- CTest 5/5 PASS, executado pelo responsável.
-   Alvos Windows compilados com sucesso, conforme execução do
    responsável.

**Testes funcionais da Parte 1**

O Testador aprovou os cenários de tradução aritmética/lógica, acesso a
segmentos de memória, `static` válido, rejeição de nome-base inválido,
preservação de Assembly anterior após erro, tradução individual e por
diretório e caminhos com espaços/Unicode.

**Publicação segura**

O Testador confrontou PUB-01 a PUB-14 individualmente com os testes
disponíveis e concluiu que os 14 cenários foram contemplados e
aprovados. As ressalvas técnicas permanecem registradas na seção 14.6.

**Nand2Tetris Project 07**

Os cinco projetos oficiais foram traduzidos pelo Testador:

-   SimpleAdd;
-   StackTest;
-   BasicTest;
-   PointerTest;
-   StaticTest.

O responsável executou os scripts no Hack CPU Emulator online e informou
que os cinco passaram. Resultado consolidado: 5/5 aprovados. A execução
no emulador é evidência fornecida pelo responsável, não execução direta
do Testador.

**Regressão Jack → VM / Project 11**

O Testador compilou no checkout de avaliação os seis diretórios oficiais
do Project 11, contendo 11 fontes Jack, e obteve 11 arquivos VM não
vazios. Também compilou cada fonte individualmente e comparou as 11
saídas com as correspondentes da compilação por diretório: 11/11
idênticas byte a byte.

Há uma ressalva de proveniência que deve ser mantida: os arquivos VM
usados pelo responsável na execução do VM Emulator online foram
descritos como copiados do ambiente online Nand2Tetris de referência.
Assim, essa execução confirma o comportamento dos arquivos de referência
e os cenários de emulação relatados, mas não deve ser apresentada
isoladamente como execução dos 11 arquivos produzidos pelo checkout
local avaliado. A compilação local e a equivalência individual/diretório
foram verificadas diretamente pelo Testador.

O relatório final apresentado pelo responsável descreve os seis
programas como aprovados, com ressalva de Square. Para manter a
rastreabilidade estrita do handoff do Testador, a execução funcional
online é registrada como resultado informado pelo responsável, com a
ressalva de proveniência acima.

### 14.6. Ressalvas e limites do parecer

As seguintes observações devem permanecer nos registros técnicos:

1.  **PUB-11:** o teste exercita bloqueio real por handle incompatível
    com exclusão/substituição. Não comprova, isoladamente, todas as
    configurações possíveis de ACL e permissões NTFS.
2.  **PUB-13:** a mensagem contém referência ao temporário, mas a
    asserção do teste não verifica integralmente o caminho informado. O
    código informa esse caminho.
3.  **PUB-06 a PUB-09 e PUB-12 a PUB-13:** os estados de falha são
    simulados pela infraestrutura de injeção; não representam reprodução
    de falhas físicas do sistema operacional.
4.  **Project 11 / Square:** a movimentação foi relatada como funcional;
    o redimensionamento não funcionou. A mesma limitação foi reproduzida
    com o compilador oficial no emulador online, conforme relato do
    responsável. Não há evidência suficiente para atribuir esse
    comportamento ao JackCompiler.
5.  **Rastreabilidade:** o parecer não está associado a commit ou tag. O
    Testador examinou um checkout empacotado e conferiu os 13 arquivos
    tocados pelos pacotes de incremento/correção em relação à composição
    esperada. Isso não equivale a identificar por hash Git uma versão
    futura ou qualquer binário posterior.
6.  **Limites gerais:** aprovação restrita aos cenários e ambientes
    examinados; não constitui garantia de ausência de defeitos em todos
    os programas VM ou em todas as configurações de sistema operacional.

O Testador considerou que essas ressalvas delimitam as evidências, mas
não impedem o encerramento técnico da Parte 1.

### 14.7. Avaliação do Desenvolvedor e estado de encerramento

Com base na implementação entregue, no complemento de publicação, nos
resultados Windows fornecidos pelo responsável e no relatório
independente do Testador, o Desenvolvedor considera atendidos os
critérios técnicos documentados para encerramento da VMTranslator Parte
1.

Estado consolidado:

  ---------------------------------------------------------------------
  Dimensão                           Estado
  ---------------------------------- ----------------------------------
  Implementação VMTranslator Parte 1 Concluída

  Integração Core/CLI                Concluída

  Correção Unicode Windows           Aplicada e validada nos cenários
                                     executados

  Complementação da infraestrutura   Entregue
  PUB

  CTest Linux                        4/4 PASS, executado pelo Testador

  CTest Windows                      5/5 PASS, executado pelo
                                     responsável

  PUB-01 a PUB-14                    14/14 contemplados e aprovados
                                     pelo Testador, com ressalvas
                                     documentadas

  Project 07                         5/5 traduzidos; execução no
                                     emulador aprovada conforme relato
                                     do responsável

  Regressão Jack → VM                Sem regressão atribuível
                                     identificada nos cenários
                                     avaliados; compilação local de 6/6
                                     projetos e equivalência 11/11
                                     saídas individual/diretório
                                     verificadas pelo Testador

  Parecer independente               Favorável --- Parte 1 APROVADA

  Encerramento técnico da Parte 1    Apto a formalização

  Operações Git de encerramento      Não realizadas neste registro

  VMTranslator Parte 2               Não iniciada
  ---------------------------------------------------------------------

### 14.8. Preparação para a Parte 2 --- sem autorização implícita

A avaliação favorável do Testador e a conclusão técnica da Parte 1
demonstram que a base está apta para servir à próxima etapa.

Entretanto, o relatório do Testador registra expressamente que não havia
autorização inequívoca para iniciar a Parte 2. A recomendação de
continuidade não substitui a decisão do responsável.

O Desenvolvedor também avaliou que, tecnicamente, o projeto está apto a
avançar, desde que sejam preservadas as decisões e os contratos já
aprovados e que a especificação da Parte 2 seja conferida contra a
implementação vigente antes de qualquer alteração.

**Estado de autorização:** a Parte 2 permanece não iniciada e não
autorizada até manifestação explícita do responsável.

Nenhuma funcionalidade reservada à Parte 2 foi implementada nesta etapa,
incluindo `label`, `goto`, `if-goto`, `function`, `call`, `return`,
bootstrap ou pré-análise global de colisões.

### 14.9. Próximas responsabilidades do Desenvolvedor

Após autorização explícita para iniciar a Parte 2:

1.  Consultar a especificação revisada e o Adendo Técnico aprovados para
    a Parte 2.
2.  Conferir os contratos com a implementação vigente da Parte 1.
3.  Obter/inspecionar o checkout atualizado e identificar o estado
    efetivo dos arquivos.
4.  Confirmar escopo e critérios antes de implementar.
5.  Preservar a separação entre Jack → VM e VM → Assembly.
6.  Implementar somente o escopo autorizado.
7.  Entregar incremento e instruções de validação ao Testador, sem
    antecipar o parecer independente.
8.  Atualizar este handoff ao concluir a implementação.

Até essa autorização, não iniciar código, refatoração ou especificação
adicional da Parte 2.

### 14.10. Git e rastreabilidade de entrega

Nenhuma operação Git foi realizada como parte da complementação ou do
encerramento técnico aqui registrado.

O fluxo acordado permanece: o GitKeeper assume ao final da etapa para
realizar a correção e o envio ao repositório. Não presumir commit, tag,
release, push ou identidade de binário posterior.

------------------------------------------------------------------------

## 15. Registro de mudanças --- atualização de 29/11/2026

-   Atualizada a data do handoff e o resumo de escopo para registrar a
    aprovação técnica da VMTranslator Parte 1.
-   Incorporada a complementação da infraestrutura de testes de
    publicação segura, incluindo a autorização específica para a injeção
    determinística de falha de escrita temporária.
-   Registrados o pacote complementar, seu SHA-256, os arquivos
    incluídos e a delimitação das alterações de produção.
-   Registrados os resultados de CTest Windows 5/5 informados pelo
    responsável.
-   Incorporado o parecer independente favorável do Testador, com
    distinção de proveniência entre Linux executado pelo Testador,
    Windows executado pelo responsável e execução de emuladores relatada
    pelo responsável.
-   Registrada a cobertura PUB-01 a PUB-14 e preservadas as ressalvas de
    PUB-11, PUB-13 e dos cenários simulados.
-   Registrados os resultados do Project 07 e a ressalva de proveniência
    dos arquivos VM utilizados na execução online do Project 11.
-   Atualizado o estado da Parte 1 para aprovada tecnicamente e apta ao
    encerramento.
-   Explicitado que a aptidão técnica para avançar não equivale a
    autorização para iniciar a Parte 2; esta permanece não iniciada e
    depende de autorização explícita.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 16. VMTranslator Parte 2 --- Incremento 02: comandos de fluxo --- 29/11/2026

### 16.1. Autorização e base

O responsável autorizou expressamente a implementação do Incremento 02
por meio do documento `Texto colado(20261129-063911).txt`, limitado a
`label`, `goto` e `if-goto`, pré-análise global e testes
correspondentes. Permanecem fora do escopo `function`, `call`, `return`,
bootstrap e integração definitiva da CLI com `translateUnit()`.

A identificação do checkout Windows foi fornecida pelo responsável:

-   Branch: `main`, sincronizada com `origin/main`.
-   HEAD: `46bc1385263ad42965e570bcb0b725ee9de8b7cb`.
-   Mensagem:
    `docs: atualizar handoffs após conclusão do Comparador XML`.
-   Working tree: modificações em CMake/CLI/handoffs e arquivos não
    rastreados correspondentes à Parte 1 e ao Incremento 01. A lista
    informada foi compatível com a composição esperada; não foi
    reportada alteração posterior inesperada.
-   A inspeção técnica foi realizada sobre o snapshot local de trabalho
    do Incremento 01 já entregue anteriormente. Não houve operação Git.

### 16.2. Implementação

Arquivos alterados neste incremento:

-   `core/include/jack/vmtranslator/assemblycodewriter.h`;
-   `core/src/vmtranslator/assemblycodewriter.cpp`;
-   `core/src/vmtranslator/vmtranslator.cpp`;
-   `tests/vmtranslator_tests.cpp`.

Implementações:

1.  `AssemblyCodeWriter::writeLabel()` emite a declaração
    `(NomeQualificado)`.
2.  `AssemblyCodeWriter::writeGoto()` emite `@NomeQualificado` seguido
    de `0;JMP`.
3.  `AssemblyCodeWriter::writeIf()` desempilha exatamente um elemento
    (`@SP`, `AM=M-1`, `D=M`) e executa `D;JNE` para o símbolo
    qualificado.
4.  A qualificação usa `qualifyFlowLabel()` compartilhado com a
    pré-análise; não foi criada convenção paralela.
5.  A pré-análise global registra referências de `goto` e `if-goto`,
    qualifica-as pelo contexto vigente e as resolve contra declarações
    `label` da unidade completa.
6.  Referências inexistentes são rejeitadas antes da emissão, com
    símbolo e localização de origem.
7.  Rótulos duplicados são rejeitados pelo símbolo Assembly qualificado;
    duplicidades em escopo global, na mesma função e entre arquivos são
    cobertas por testes.
8.  A resolução exige que o símbolo corresponda a uma declaração de
    `label`; uma declaração de função ou símbolo interno não satisfaz
    uma referência de fluxo.
9.  O contexto `GLOBAL` é reiniciado entre arquivos na pré-análise; o
    Writer mantém `beginFile()` e `beginFunction()` já introduzidos no
    Incremento 01.

### 16.3. Limites e interpretação de escopo

O Parser já reconhecia `function` desde o Incremento 01. A pré-análise
utiliza essas declarações para acompanhar o contexto de função e validar
escopos de rótulos. Entretanto, a emissão de `function` continua fora do
Incremento 02: se uma unidade contiver `function`, a tradução é
interrompida com diagnóstico explícito de comando fora do escopo, após a
pré-análise e antes de qualquer emissão.

Consequentemente, os testes de nomes de rótulos iguais em funções
distintas demonstram que a pré-análise não os confunde nem os trata como
colisão, mas não constituem tradução executável de funções. A emissão
funcional de declarações de função pertence a incremento posterior.

A CLI não foi conectada a `translateUnit()` nesta entrega.
`translateFile()` e o comando `--compile` não foram alterados.
`VMParser`, CMake, `AssemblyPublisher`, `VMWriter`, `SymbolTable`,
`VMCodeGenerator` e o fluxo Jack → VM não foram modificados neste
incremento.

### 16.4. Testes adicionados

Os testes cobrem:

-   emissão de `label`, `goto` e `if-goto` em escopo global;
-   qualificação pelo Writer após `beginFunction()`;
-   sequência de `if-goto` que consome o topo da pilha e usa `D;JNE`;
-   referências inexistentes em `goto` e `if-goto`;
-   duplicidade de rótulo global;
-   duplicidade na mesma função;
-   colisão de rótulo global entre arquivos;
-   resolução de referência global entre arquivos;
-   isolamento entre escopos de funções distintas na pré-análise;
-   rejeição de referência de função a rótulo global homônimo
    inexistente;
-   exigência de declaração de `label`, não bastando símbolo de função;
-   ausência de emissão diante de erro de referência em arquivo
    posterior.

### 16.5. Build e validação técnica

Ambiente: Linux, build local do Desenvolvedor, configuração
`BUILD_GUI=OFF`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` e
`BUILD_VMTRANSLATOR_TESTS=ON`.

Alvos compilados com sucesso:

-   `jack_cli`;
-   `vmtranslator_tests`;
-   `assemblypublisher_tests`;
-   `comparadorxml_regression_tests`.

CTest executado: 4/4 PASS:

-   `comparadorxml_regression_tests`;
-   `vmtranslator_tests`;
-   `vmtranslator_cli_integration`;
-   `assemblypublisher_tests`.

O resultado é validação técnica do Desenvolvedor no Linux. Não houve
build Windows deste incremento, teste emulador Hack ou avaliação
independente do Testador até este registro. O teste Windows
`assemblypublisher_windows_tests` não estava habilitado nessa
configuração Linux.

### 16.6. Entrega e continuidade

Pacote incremental:
`JackCompiler_VMTranslator_Parte2_Incremento02_Fluxo.zip`.

O pacote contém os quatro arquivos de implementação/teste e este handoff
atualizado, além de `INCREMENTO_02_README.txt` com escopo, limitações,
comandos e resultados. A aplicação deverá ocorrer na raiz do checkout
Windows, preservando os demais arquivos e alterações locais.

Próximo passo: o responsável aplica o pacote no checkout Windows e
executa configuração, build e CTest. Após confirmação, encaminha o
pacote e as evidências ao Testador para avaliação independente. Não
iniciar o incremento seguinte antes da avaliação e autorização
correspondentes.

Nenhum commit, tag, release ou push foi realizado.

## 16. VMTranslator Parte 2 --- Incremento 03: declaração de funções e variáveis locais (29/11/2026)

### Autorização e escopo

O responsável aprovou previamente a especificação operacional do
Incremento 03 e, em seguida, autorizou expressamente sua implementação.
Foram preservadas as decisões:

-   `nVars` decimal inteiro entre 0 e 32767, inclusive;
-   contratos anteriores de nomes, qualificação e colisões;
-   otimização da sequência Assembly permitida, desde que funcionalmente
    equivalente e testada.

O incremento implementa `function f nVars`, declara o símbolo da função,
atualiza o contexto do Writer e inicializa exatamente a quantidade
solicitada de variáveis locais com zero.

Permanecem fora do escopo: `call`, `return`, bootstrap, integração
definitiva da CLI com `translateUnit()`, tradução de diretórios como
funcionalidade nova e alterações no fluxo Jack → VM, `VMWriter`,
`SymbolTable` ou `VMCodeGenerator`.

### Arquivos alterados

1.  `core/include/jack/vmtranslator/assemblycodewriter.h`
2.  `core/src/vmtranslator/assemblycodewriter.cpp`
3.  `core/src/vmtranslator/vmtranslator.cpp`
4.  `tests/vmtranslator_tests.cpp`

Não foram alterados CMake, parser, CLI, AssemblyPublisher ou componentes
Jack → VM.

### Implementação

-   `AssemblyCodeWriter::writeFunction()` declara o símbolo original da
    função, sem prefixo `GLOBAL` ou qualificação adicional.
-   O contexto atual do Writer passa a ser o nome da função;
    `beginFile()` continua reiniciando o contexto em `GLOBAL`.
-   O Writer rejeita defensivamente `localCount > 32767`, além da
    validação já realizada pelo Parser.
-   `nVars=0` emite somente a declaração da função e não altera SP.
-   Para `nVars > 0`, é usado um laço Assembly com contador em `R13`,
    inicializando uma posição por iteração e incrementando SP exatamente
    uma vez por local. Os rótulos auxiliares usam o namespace reservado
    `__JACKCOMPILER_INTERNAL$LOCAL_INIT_*` e contador próprio do Writer.
-   A sequência não expande milhares de instruções para valores grandes;
    `32767` é representado diretamente como constante A-instruction.
-   A pré-análise global existente já registrava funções e os símbolos
    de função; ela continua detectando duplicidades, colisões com
    static, rótulos qualificados e endereços de retorno antes da
    emissão.
-   `translateUnit()` agora emite `function`. `call` e `return`
    continuam rejeitados antes da emissão, com diagnóstico indicando que
    permanecem fora do escopo do Incremento 03. Bootstrap continua fora
    do escopo.
-   A tradução direta `translateFile()` e a CLI não foram ampliadas para
    este incremento; a unidade de tradução continua sendo o caminho de
    emissão para os comandos Parte 2 implementados.

### Testes adicionados/ajustados

-   Parser: limite 32767 aceito; 32768, negativo, não numérico, nome
    inválido, quantidade ausente e argumentos extras rejeitados.
-   Writer: rejeição defensiva de 32768; contexto atualizado; zero
    locais sem inicialização.
-   Simulação de Assembly Hack da sequência de inicialização para 0, 1 e
    3 locais: verificação de zeros nos slots esperados, SP avançando
    exatamente `nVars`, preservação da posição imediatamente posterior
    aos locais, memória anterior ao SP, segmento temp e RAM R14/R15. O
    contador scratch R13 termina zerado.
-   Integração: declaração de funções sem qualificação, contexto de
    labels por função, funções consecutivas, nomes de labels iguais em
    funções distintas, duplicidade de função, colisões função/static e
    função/rótulo, símbolo de retorno reservado, função em arquivo
    posterior e erro de parsing tardio sem saída parcial.
-   Regressões do Incremento 02 e da Parte 1 preservadas.
-   `call` e `return` continuam fora do escopo e não deixam saída
    parcial.

### Validação do Desenvolvedor

Snapshot de trabalho utilizado: `/mnt/data/jackcompiler_parte2_stage`,
cuja base dos quatro arquivos centrais do Incremento 02 foi comparada
byte a byte com
`JackCompiler_VMTranslator_Parte2_Incremento02_Fluxo.zip`. Essa
comparação confirma a correspondência com o pacote anterior, mas não
equivale a inspeção da working tree Windows atual do responsável.

Configuração:

``` bash
cmake -S . -B build-inc03 \
  -DBUILD_GUI=OFF \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON \
  -DBUILD_VMTRANSLATOR_TESTS=ON
```

Build:

``` bash
cmake --build build-inc03 --target \
  jack_cli vmtranslator_tests assemblypublisher_tests \
  comparadorxml_regression_tests -j2
```

CTest:

``` bash
ctest --test-dir build-inc03 --output-on-failure
```

Resultado observado com GCC 14.2.0: **4/4 PASS**
(`comparadorxml_regression_tests`, `vmtranslator_tests`,
`vmtranslator_cli_integration`, `assemblypublisher_tests`). A suíte
`vmtranslator_tests` inclui a simulação limitada da sequência de
inicialização descrita acima.

### Limitações e próximos passos

-   O responsável ainda deve aplicar o pacote no checkout Windows e
    executar build/CTest. Nenhuma validação Windows deste Incremento 03
    foi realizada pelo Desenvolvedor.
-   A avaliação independente do Testador ainda não ocorreu.
-   A simulação local verifica o subconjunto de instruções produzido
    pelo prólogo; não substitui execução dos programas completos no Hack
    CPU Emulator.
-   O limite 32767 é limite de valor aceito, não garantia de que haverá
    RAM disponível para todos os locais em tempo de execução.
-   A aprovação deste incremento, se emitida pelo Testador, não autoriza
    automaticamente o Incremento 04.
-   Não foram realizadas operações Git.

## 17. VMTranslator Parte 2 --- Incremento 04: chamadas e retornos (29/11/2026)

### 17.1. Autorização e base efetivamente inspecionada

O responsável aprovou integralmente a especificação operacional
consolidada v2 do Incremento 04 e suas seis decisões operacionais, e em
seguida autorizou separadamente a implementação.

A base fornecida para esta etapa foi o arquivo `source(4).zip`, SHA-256:

`e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552`

O ZIP continha 182 entradas e não continha diretório `.git`. Portanto,
foi possível inspecionar e compilar o snapshot enviado, mas não
confirmar HEAD, branch ou estado Git da working tree Windows do
responsável. Não foi realizada operação Git.

O snapshot já continha os incrementos 01, 02 e 03: `TranslationContext`,
pré-análise global, `translateUnit()`, comandos de fluxo e emissão de
`function`. A inspeção confirmou que o Parser reconhecia `Call` e
`Return` e que `call` compartilhava com `function` a validação decimal
estrita por `std::from_chars`, com consumo integral e limite 32767. Não
foi necessária alteração no Parser.

Antes da implementação, o snapshot foi configurado e compilado em
Linux/GCC 14.2.0 com os testes habilitados. Os testes da base passaram
4/4.

### 17.2. Arquivos alterados e criados

Alterados:

1.  `CMakeLists.txt`
2.  `core/include/jack/vmtranslator/assemblycodewriter.h`
3.  `core/src/vmtranslator/assemblycodewriter.cpp`
4.  `core/src/vmtranslator/vmtranslator.cpp`
5.  `tests/vmtranslator_tests.cpp`

Criados:

6.  `tests/vmtranslator_functional_driver.cpp`
7.  `tests/vmtranslator_functional_tests.py`

Este handoff também foi atualizado.

### 17.3. Implementação de `call`

Foi adicionado `AssemblyCodeWriter::writeCall()` com a sequência
contratual:

1.  empilha endereço de retorno;
2.  empilha LCL;
3.  empilha ARG;
4.  empilha THIS;
5.  empilha THAT;
6.  calcula `ARG = SP - 5 - nArgs`;
7.  define `LCL = SP`;
8.  salta para o destino;
9.  declara o rótulo de retorno imediatamente após o salto.

O destino de `call` é tratado como referência externa válida, sem exigir
definição local.

O endereço de retorno é planejado na pré-análise, associado à ocorrência
concreta do comando por arquivo e índice, e consumido pela emissão sem
recalcular o contador.

A numeração é global à unidade. Quando uma chamada em contexto `GLOBAL`
candidata `GLOBAL$ret.0`, esse índice é consumido e o símbolo não é
atribuído; a chamada usa o próximo índice. Chamadas em funções preservam
a mesma sequência global. `GLOBAL$ret.0` é reservado mesmo sem bootstrap
e sua definição/materialização pelo programa é rejeitada.

### 17.4. Implementação de `return`

Foi adicionado `AssemblyCodeWriter::writeReturn()` seguindo o protocolo
aprovado:

-   preserva `endFrame=LCL` em R13;
-   lê e preserva `retAddr=*(endFrame-5)` em R14 antes de escrever em
    `*ARG`;
-   desempilha o valor de retorno para `*ARG`;
-   define `SP=ARG+1`;
-   restaura THAT, THIS, ARG e LCL a partir do frame;
-   salta pelo endereço preservado em R14.

R13 e R14 são utilizados como scratch conforme a especificação; não há
uso do segmento VM `temp` (R5--R12).

A pré-análise rejeita `return` em `GLOBAL`, com arquivo/linha, antes de
qualquer emissão. O contexto é reiniciado em `GLOBAL` para cada arquivo.

### 17.5. Pré-análise e colisões

A pré-análise foi estendida para:

-   planejar e armazenar um endereço de retorno para cada ocorrência de
    `call`;
-   registrar os endereços planejados junto às definições da unidade;
-   detectar colisões com funções e labels qualificados;
-   detectar colisões com referências `static`;
-   rejeitar a definição/materialização de `GLOBAL$ret.0`;
-   permitir chamadas externas sem declaração local;
-   rejeitar `return` em contexto global;
-   preservar a garantia de leitura e análise de todos os arquivos antes
    da emissão.

A validação de `nArgs` permaneceu no Parser, reutilizando a mesma rotina
já usada por `function`; não foi criada validação paralela no Writer. O
Parser não foi alterado.

### 17.6. Testes adicionados

A suíte unitária passou a cobrir os casos INC04-PAR-01 a INC04-PAR-12:

-   `call F 0` e `call F 32767`;
-   rejeição de 32768, -1, token não numérico, argumento ausente,
    argumento extra, overflow, consumo parcial e sinal `+`;
-   erro em arquivo posterior com origem preservada e ausência de
    emissão parcial;
-   persistência do estado terminal de erro após novo `advance()`.

Também foram incluídos testes para:

-   chamadas externas;
-   sequência global de endereços entre funções e arquivos;
-   reserva absoluta de `GLOBAL$ret.0`;
-   colisões com labels e static;
-   `return` em `GLOBAL` e reinicialização de contexto entre arquivos;
-   `return` dentro de função;
-   protocolo de chamada, cálculo de ARG e posicionamento do label de
    retorno;
-   ausência de emissão parcial diante de erros.

### 17.7. Validação funcional do Assembly

Foi criado um driver C++ que produz Assembly através de
`VMTranslator::translateUnit()` e um emulador independente de CPU Hack
em Python, registrado no CTest quando Python 3 está disponível.

Resultados:

**INC04-FUNC-01 --- PASS**

O Assembly foi executado e os pontos C0 a C5 foram capturados
diretamente. Foram observados:

-   C0: SP=258, ARG=256 e LCL inicial preservado;
-   C1: ARG=256, LCL=263, SP=264;
-   C2: ARG=256, LCL=263, SP=265;
-   C3: ARG=264, LCL=270, SP=270;
-   C4: ARG=256, LCL=263, SP=265, THIS=1234, THAT=2345;
-   C5: ARG e LCL restaurados aos valores iniciais, SP=257, THIS=77,
    THAT=88;
-   resultado final em RAM\[256\] = 23.

**INC04-FUNC-02 --- PASS**

O Assembly recursivo foi executado e observou-se:

-   cinco entradas simultâneas em `Rec.sum`;
-   cinco valores LCL distintos, indicando frames simultâneos
    independentes;
-   retorno em ordem LIFO;
-   preservação de variável local após chamadas recursivas;
-   resultado final em RAM\[256\] = 10;
-   SP restaurado para 257 no retorno ao chamador.

O emulador é uma implementação independente do Desenvolvedor, não o Hack
CPU Emulator oficial. Ele executa instruções Hack do Assembly produzido
e verifica os estados exigidos; o Testador deve avaliar a adequação
dessa evidência ou repetir os cenários em outro simulador.

### 17.8. Build e CTest do Desenvolvedor

Ambiente: Linux, GCC 14.2.0.

Configuração limpa:

``` bash
cmake -S . -B build-inc04-clean \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
```

Build:

``` bash
cmake --build build-inc04-clean --target \
  jack_cli vmtranslator_tests vmtranslator_functional_driver \
  assemblypublisher_tests comparadorxml_regression_tests -j2
```

CTest:

``` bash
ctest --test-dir build-inc04-clean --output-on-failure
```

Resultado observado: **5/5 PASS**:

-   `comparadorxml_regression_tests`;
-   `vmtranslator_tests`;
-   `vmtranslator_functional_tests`;
-   `vmtranslator_cli_integration`;
-   `assemblypublisher_tests`.

Os alvos `jack_cli`, `vmtranslator_tests`,
`vmtranslator_functional_driver`, `assemblypublisher_tests` e
`comparadorxml_regression_tests` compilaram com sucesso.

### 17.9. Limitações e fronteiras preservadas

-   Não houve build ou CTest Windows pelo Desenvolvedor; o responsável
    deve validar o pacote no checkout Windows.
-   Não houve execução no Hack CPU Emulator oficial; os dois cenários
    foram executados no emulador independente descrito acima.
-   A CLI não foi integrada a `translateUnit()` nesta etapa; o escopo
    CLI do Incremento 06 permanece pendente.
-   Bootstrap, inicialização de SP, `Sys.init` e tradução de diretórios
    não foram implementados.
-   `translateFile()` e Jack → VM não foram ampliados.
-   `VMWriter`, `SymbolTable`, `VMCodeGenerator` e `AssemblyPublisher`
    não foram alterados.
-   O Parser não foi alterado porque a validação estrita existente já
    satisfazia os contratos da especificação.

### 17.10. Próxima etapa

Pacote incremental entregue ao responsável para aplicação e validação no
Windows. Após a validação do responsável, encaminhar pacote, hash,
resultados e evidências ao Testador independente.

A implementação não representa aprovação automática nem encerramento do
Incremento 04. A decisão de encerramento permanece com o responsável
após o parecer independente.

Nenhuma operação Git foi realizada.

### 17.11. Correção DEF-INC04-01 após avaliação independente (29/11/2026)

O Testador independente emitiu parecer **REPROVADO** e identificou o
defeito DEF-INC04-01: a função válida chamada `GLOBAL` era confundida
com a ausência de função corrente, pois a pré-análise usava a string
`"GLOBAL"` tanto como nome da função quanto como sentinela do contexto
global.

A reprodução informada pelo Testador foi:

``` vm
function GLOBAL 0
return
```

O Parser aceitava a declaração, mas a pré-análise rejeitava o `return`.

**Correção aplicada:** em `analyzeUnit()`, foi introduzido o estado
booleano `hasCurrentFunction`, separado do texto `currentFunction`:

-   inicia como `false`;
-   é reiniciado para `false` no início de cada arquivo;
-   passa a `true` quando uma declaração `function` é encontrada;
-   `return` em contexto global é rejeitado somente quando
    `hasCurrentFunction == false`.

O texto `currentFunction` continua preservando o nome original da função
e continua sendo usado para qualificação de labels e geração de
endereços de retorno. A gramática não foi alterada e `GLOBAL` não foi
proibido.

**Teste de regressão adicionado:** uma unidade contendo
`function GLOBAL 0`, label local, chamada externa, salto e `return` deve
ser aceita. O teste verifica também a qualificação `GLOBAL$LOOP` e o
endereço de retorno `GLOBAL$ret.1`.

Arquivos alterados nesta correção:

-   `core/src/vmtranslator/vmtranslator.cpp`;
-   `tests/vmtranslator_tests.cpp`.

**Validação do Desenvolvedor após a correção:** configuração e build
Linux/GCC concluídos; CTest **5/5 PASS**, incluindo `vmtranslator_tests`
e `vmtranslator_functional_tests`. Os dois cenários funcionais
normativos continuam passando nesta build.

**Estado naquele momento:** a correção aguardava build/CTest Windows
pelo responsável e nova avaliação independente. Essa pendência foi
posteriormente superada, conforme a seção 17.12; o texto desta seção é
preservado como histórico da entrega corretiva.

## 17.12. Incremento 04 --- reavaliação independente concluída (29/11/2026)

### 17.12.1. Material efetivamente avaliado e identidade do snapshot

Após a correção DEF-INC04-01, o responsável encaminhou ao Testador o
arquivo `source(4)(1).zip`. O Testador calculou o SHA-256:

`8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`

Esse hash **diverge** do hash do snapshot anteriormente registrado na
seção 17.1 para `source(4).zip`:

`e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552`

O Testador confirmou que o ZIP recebido estava estruturalmente íntegro,
com 156 arquivos e 39 diretórios, sem `.git`. Portanto, o parecer
revisado é restrito ao snapshot identificado pelo hash
`8cd5f884...f1bcf422`; não se afirma identidade integral desse ZIP com a
base histórica `source(4).zip`, nem se presume branch, commit ou estado
Git.

O snapshot recebido já continha a correção DEF-INC04-01. O Testador
comparou byte a byte os arquivos
`core/src/vmtranslator/vmtranslator.cpp` e
`tests/vmtranslator_tests.cpp` com os mesmos arquivos do pacote
corretivo e confirmou que ambos eram idênticos. O patch não foi
reaplicado.

### 17.12.2. Resultado da avaliação independente

O Testador configurou e compilou o snapshot em Linux com GCC 14.2.0. Os
alvos `jack_cli`, `vmtranslator_tests`,
`vmtranslator_functional_driver`, `assemblypublisher_tests` e
`comparadorxml_regression_tests` compilaram com sucesso.

CTest independente: **5/5 PASS**:

-   `comparadorxml_regression_tests`;
-   `vmtranslator_tests`;
-   `vmtranslator_functional_tests`;
-   `vmtranslator_cli_integration`;
-   `assemblypublisher_tests`.

A avaliação confirmou especificamente:

-   aceitação de `function GLOBAL 0`, com `label LOOP`, chamada externa,
    `goto` e `return`;
-   qualificação do label como `(GLOBAL$LOOP)` e emissão do endereço
    `(GLOBAL$ret.1)`;
-   rejeição de `return` quando realmente não existe função corrente;
-   reinicialização do contexto no início de cada arquivo, com rejeição
    de `return` global em arquivo posterior;
-   ausência de emissão parcial nos cenários de erro.

Os cenários funcionais normativos INC04-FUNC-01 e INC04-FUNC-02 foram
reexecutados pelo alvo funcional e passaram. A execução ocorreu em
emulador Hack independente, não no Hack CPU Emulator oficial.

### 17.12.3. Evidência Windows --- proveniência preservada

O responsável informou que, após aplicar a correção, executou build
Windows com GCC 13.1 e CTest **6/6 PASS**, incluindo
`vmtranslator_functional_tests` e `assemblypublisher_windows_tests`.

Na reavaliação, o Testador não recebeu `LastTest.log` nem transcrição
integral que permitisse conferir independentemente os seis registros.
Assim, o resultado Windows permanece classificado como **relato do
responsável**, e não como execução independente do Testador.

### 17.12.4. Parecer revisado do Testador

**APROVADO COM RESSALVAS**, restrito ao snapshot `source(4)(1).zip`,
SHA-256
`8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`, e ao
escopo do Incremento 04/cenários efetivamente testados.

O parecer anterior **REPROVADO**, emitido por causa do DEF-INC04-01, foi
substituído pelo parecer revisado para esse snapshot corrigido. As
ressalvas são:

1.  divergência entre o hash do ZIP reavaliado e o hash do snapshot
    histórico `source(4).zip`, sem comprovação de identidade integral
    entre as bases;
2.  CTest Windows 6/6 informado pelo responsável, sem `LastTest.log` ou
    transcrição integral anexada na reavaliação;
3.  execução dos dois cenários funcionais em emulador Hack independente,
    não no Hack CPU Emulator oficial.

O relatório revisado do Testador e seu handoff são os registros de
referência para a matriz e a proveniência dos testes. Este handoff
registra o resultado sem ampliar o parecer nem apagar as ressalvas.

### 17.12.5. Estado técnico e limites após os testes

  ---------------------------------------------------------------------
  Dimensão                           Estado
  ---------------------------------- ----------------------------------
  Implementação de `call` e `return` Implementada no escopo aprovado

  Correção DEF-INC04-01              Corrigida e aprovada em regressão
  (`function GLOBAL`)                independente

  CTest Linux                        5/5 PASS, executado
                                     independentemente pelo Testador

  Cenários funcionais                Ambos PASS, reexecutados pelo
  INC04-FUNC-01/02                   Testador em emulador Hack
                                     independente

  CTest Windows                      6/6 PASS, informado pelo
                                     responsável; não reproduzido
                                     independentemente na reavaliação

  Parecer independente               APROVADO COM RESSALVAS para o
                                     snapshot identificado acima

  Identidade com a base histórica    Não comprovada devido à
  `source(4).zip`                    divergência de hash

  Bootstrap, inicialização de SP e   Fora do escopo do Incremento 04
  `Sys.init`

  Integração definitiva da CLI com   Fora do escopo do Incremento 04;
  `translateUnit()`                  permanece para etapa posterior
                                     conforme especificação aprovada

  Incremento 05                      Não implementado e não autorizado
                                     por este parecer

  Encerramento formal do Incremento  Depende da decisão explícita do
  04                                 responsável

  Operações Git                      Nenhuma realizada
  ---------------------------------------------------------------------

A aprovação com ressalvas não certifica outros snapshots, versões ou
ambientes, não amplia o escopo e não constitui autorização automática
para o Incremento 05. O parecer do Testador também não substitui a
decisão formal do responsável sobre o encerramento do incremento.

### 17.12.6. Referências documentais

-   Handoff atualizado do Testador, seção 16.8:
    `testador(20261129-093550).md`.
-   Relatório revisado de avaliação independente, seção 11:
    `relatorios/relatorio_avaliacao_independente_vmtranslator_incremento04_2026-11-29.md`.
-   Correção DEF-INC04-01:
    `JackCompiler_VMTranslator_Incremento04_Correcao_DEF-INC04-01.zip`.

------------------------------------------------------------------------

## 18. Registro de mudanças --- atualização de 29/11/2026

-   Atualizado o resumo inicial para refletir que os Incrementos 01 a 04
    da VMTranslator Parte 2 foram implementados.
-   Atualizado o estado histórico da seção 17.11, identificando que a
    pendência ali registrada foi superada pela reavaliação posterior.
-   Acrescentada a seção 17.12 com a identidade do snapshot reavaliado,
    resultados independentes, proveniência da evidência Windows, parecer
    revisado e ressalvas.
-   Preservada a distinção entre aprovação técnica do Testador,
    encerramento formal pelo responsável e autorização para o Incremento
    5.
-   Registrado que o parecer revisado substitui o parecer anterior
    REPROVADO somente para o snapshot SHA-256
    `8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 19. VMTranslator Parte 2 --- Incremento 05: Bootstrap (29/11/2026)

### 19.1. Autorização, especificação e fronteira do incremento

O responsável aprovou a **Especificação Operacional: Bootstrap, versão
1.1 --- Normativa**, em 29/11/2026, e autorizou expressamente a
implementação do Incremento 05.

O escopo foi limitado à inclusão do mecanismo interno de Bootstrap na
infraestrutura de tradução por unidade já introduzida no Incremento 01.
A implementação deveria aproveitar `VMTranslationOptions::bootstrap` e
`VMTranslator::translateUnit()`, sem criar API paralela e sem realizar a
integração definitiva da CLI.

A especificação preservou os contratos dos Incrementos 01 a 04. O
Incremento 06 permaneceu explicitamente fora do escopo e não foi
autorizado.

### 19.2. Contratos normativos atendidos

A implementação foi avaliada em relação aos seguintes requisitos:

-   inicialização de `SP=256`;
-   emissão de uma chamada completa equivalente a `call Sys.init 0`,
    reutilizando o protocolo de `writeCall()` do Incremento 04;
-   uso exclusivo de `GLOBAL$ret.0` como endereço de retorno da chamada
    inicial de Bootstrap;
-   reserva absoluta de `GLOBAL$ret.0` para definições/materializações
    originadas do programa VM;
-   chamadas ordinárias em contexto `GLOBAL` continuam respeitando a
    reserva e utilizam `.1` ou o próximo índice aplicável;
-   definição única do endereço de retorno do Bootstrap por unidade de
    tradução;
-   rejeição de uma segunda solicitação de Bootstrap na mesma unidade,
    sem duplicação e sem emissão parcial adicional;
-   ausência de prólogo, salto automático para `Sys.init` e definição de
    `GLOBAL$ret.0` quando Bootstrap não é solicitado;
-   pré-análise global e rejeição de colisões antes da emissão.

A declaração efetiva da opção, confirmada por inspeção do snapshot, é:

``` cpp
struct VMTranslationOptions {
    bool bootstrap = false;
};
```

A assinatura utilizada permanece:

``` cpp
VMTranslationResult translateUnit(
    const std::vector<VMTranslationInput>& files,
    const VMTranslationOptions& options = {});
```

### 19.3. Implementação registrada

A implementação aproveita a infraestrutura existente:

1.  `translateUnit()` realiza a pré-análise global da unidade.
2.  O contexto de tradução é inicializado para a nova unidade.
3.  Quando `options.bootstrap` é `true`, a tradução inicializa `SP` com
    256.
4.  O mecanismo delega a chamada inicial a
    `AssemblyCodeWriter::writeCall("Sys.init", 0, "GLOBAL$ret.0", ...)`,
    reutilizando o protocolo de chamada já implementado no Incremento
    4.
5.  O Writer mantém controle de emissão do Bootstrap e rejeita uma
    segunda chamada direta a `writeBootstrap()` no mesmo contexto.
6.  A pré-análise reserva `GLOBAL$ret.0` para o mecanismo de Bootstrap,
    impedindo que o programa VM o defina/materialize ou provoque colisão
    com a definição interna.
7.  Sem Bootstrap solicitado, a tradução não emite a inicialização nem a
    chamada automática.

A repetição foi testada diretamente no Writer. A opção pública
`bootstrap` é booleana e `translateUnit()` aciona o mecanismo uma única
vez por invocação; portanto, o cenário de repetição direta do Writer e a
semântica de uma unidade com a opção booleana foram avaliados de forma
distinta.

### 19.4. Identidade do snapshot avaliado

O pacote de implementação encaminhado para validação foi:

`source(5)_incremento05_bootstrap_impl.zip`

SHA-256 informado pelo Desenvolvedor e recalculado pelo Testador:

`5d60816acc75928e13d4ec6d4ecaa326c008fe774a8f4487ef2b7992454f2e43`

O Testador confirmou a coincidência do hash, a integridade estrutural do
ZIP e a extração do snapshot. O pacote avaliado não continha `.git`;
assim, a identidade da avaliação é estabelecida pelo hash do ZIP, não
por branch, commit ou tag.

### 19.5. Build e testes automatizados independentes

O Testador configurou e compilou o snapshot em Linux com GCC 14.2.0,
CMake 3.31.6 e Python 3.13.5.

CTest independente: **5/5 PASS**, sem falhas:

-   `comparadorxml_regression_tests`;
-   `vmtranslator_tests`;
-   `vmtranslator_functional_tests`;
-   `vmtranslator_cli_integration`;
-   `assemblypublisher_tests`.

O teste `assemblypublisher_windows_tests` é condicionado a Windows e não
foi executado no ambiente Linux do Testador.

### 19.6. Matriz específica do Bootstrap

O relatório independente classificou os quatro cenários normativos como
aprovados:

  -----------------------------------------------------------------------
  Cenário                 Verificação             Resultado
  ----------------------- ----------------------- -----------------------
  BOOT-11                 Bootstrap utiliza       PASS
                          `GLOBAL$ret.0`; chamada
                          ordinária global
                          respeita a reserva e
                          utiliza `.1`

  BOOT-12                 Segunda chamada direta  PASS
                          a `writeBootstrap()` é
                          rejeitada e a saída
                          permanece byte a byte
                          inalterada

  BOOT-13                 Bootstrap reutiliza     PASS
                          `writeCall()` e
                          estabelece o frame
                          inicial esperado

  BOOT-14                 Sem Bootstrap não há    PASS
                          prólogo `SP=256`,
                          chamada automática de
                          `Sys.init` ou símbolo
                          `GLOBAL$ret.0`
  -----------------------------------------------------------------------

Também foi testada a rejeição, na pré-análise, de programa que tenta
declarar `label ret.0` em conjunto com Bootstrap, antes de qualquer
emissão.

### 19.7. Validação funcional do Assembly

O Testador utilizou um driver C++ para produzir Assembly por meio de
`translateUnit()` e executou o resultado em um emulador Hack
independente implementado em Python. Não foi utilizado interpretador VM.

Na entrada de `Sys.init`, foram observados:

-   `SP=261`;
-   `LCL=261`;
-   `ARG=256`;
-   `THIS` e `THAT` preservados.

No probe com registradores iniciais `LCL=111`, `ARG=222`, `THIS=333` e
`THAT=444`, a entrada de `Sys.init` apresentou:

-   `SP=261`, `LCL=261`, `ARG=256`;
-   `THIS=333`, `THAT=444`;
-   RAM\[256..260\] = `[53,111,222,333,444]`.

Após o `return`, a continuação `After.main$DONE` apresentou:

-   `SP=257`;
-   `LCL=111`, `ARG=222`, `THIS=333`, `THAT=444`;
-   RAM\[256\] = `123`.

Esses resultados confirmam, para o cenário funcional executado, o estado
de entrada de `Sys.init`, a preservação dos segmentos do chamador e o
retorno ao ponto esperado.

### 19.8. Validação Windows pelo responsável

O responsável configurou o projeto explicitamente com MinGW GCC 13.1.0,
gerador `MinGW Makefiles`, GUI desativada e testes
VMTranslator/Comparador XML habilitados. A tentativa anterior com o
gerador NMake falhou porque `nmake` não estava disponível no PATH; essa
ocorrência foi uma limitação de seleção/configuração do gerador, não uma
falha de compilação do código.

A configuração MinGW foi concluída, os alvos `jack_core`, `jack_cli`,
`comparadorxml_regression_tests`, `vmtranslator_tests` e
`vmtranslator_functional_driver` foram compilados, e o CTest Windows
registrou **6/6 PASS**:

-   `comparadorxml_regression_tests`;
-   `vmtranslator_tests`;
-   `vmtranslator_functional_tests`;
-   `vmtranslator_cli_integration`;
-   `assemblypublisher_tests`;
-   `assemblypublisher_windows_tests`.

Esse resultado é classificado como execução do responsável pelo projeto.
O Testador não reproduziu independentemente o build Windows nem recebeu,
na avaliação, log integral que alterasse essa proveniência.

### 19.9. Parecer independente e ressalvas

O Testador emitiu parecer **APROVADO COM RESSALVAS**, restrito ao
snapshot identificado pelo SHA-256
`5d60816acc75928e13d4ec6d4ecaa326c008fe774a8f4487ef2b7992454f2e43` e aos
cenários avaliados.

Ressalvas documentadas:

1.  o build/CTest Windows 6/6 foi executado pelo responsável e não
    reproduzido independentemente pelo Testador;
2.  a validação funcional utilizou emulador Hack independente, não o
    Hack CPU Emulator oficial --- alternativa admitida pela
    especificação;
3.  o snapshot não continha metadados Git, de modo que sua identidade
    está vinculada ao hash do ZIP;
4.  o cenário de repetição foi exercitado diretamente no Writer, pois a
    opção pública de `translateUnit()` é booleana e o fluxo normal
    aciona o Bootstrap uma vez.

O Testador não reproduziu defeito normativo no escopo do Incremento 05.
O parecer não certifica outros snapshots, versões ou ambientes e não
constitui encerramento formal automático.

### 19.10. Fronteiras preservadas e itens não implementados

-   A integração definitiva da CLI com `translateUnit()` não foi
    realizada.
-   Não foi implementada nesta etapa a seleção automática baseada em
    `Sys.vm`.
-   Não foram implementados o processamento definitivo de
    diretórios/arquivos nem a publicação final integrada ao fluxo de
    Bootstrap.
-   `translateFile()` e o fluxo Jack → VM não foram ampliados.
-   Não foram alterados os contratos de `VMWriter`, `SymbolTable` ou
    `VMCodeGenerator`.
-   O Incremento 06 não foi iniciado nem autorizado.
-   Não foram realizadas operações Git: commit, tag, release ou push.

### 19.11. Avaliação técnica do Desenvolvedor e situação para decisão

Considerando a implementação entregue, a validação Windows executada
pelo responsável, a avaliação independente Linux 5/5, os cenários
BOOT-11 a BOOT-14 aprovados e a validação funcional do frame de
Bootstrap e do retorno, o Desenvolvedor considera que os critérios
técnicos documentados para o Incremento 05 foram atendidos.

**Recomendação técnica do Desenvolvedor:** considerar o Incremento 05
apto à aprovação e ao encerramento formal pelo responsável. As ressalvas
não indicam defeito pendente dentro do escopo normativo; delimitam a
proveniência e o ambiente das evidências.

A solicitação das especificações do Incremento 06 ao Analista pode ser
iniciada após a manifestação formal do responsável encerrando o
Incremento 05. A elaboração/recebimento de especificações não autoriza,
por si só, a implementação do Incremento 06. Antes de codificar, será
necessária aprovação da especificação e autorização explícita do
responsável.

### 19.12. Referências documentais

-   Especificação Operacional do Incremento 05 --- Bootstrap, versão 1.1
    --- Normativa, aprovada em 29/11/2026.
-   Relatório de avaliação independente:
    `relatorio_avaliacao_independente_vmtranslator_incremento05_bootstrap_2026-11-29.md`.
-   Handoff atualizado do Testador: `testador(20261129-104353).md`.
-   Pacote avaliado: `source(5)_incremento05_bootstrap_impl.zip`,
    SHA-256
    `5d60816acc75928e13d4ec6d4ecaa326c008fe774a8f4487ef2b7992454f2e43`.
-   Evidências:
    `evidencias_vmtranslator_incremento05_bootstrap_2026-11-29.zip`.

------------------------------------------------------------------------

## 20. Registro de mudanças --- atualização de 29/11/2026

-   Atualizado o resumo inicial para registrar a implementação do
    Incremento 05 e o parecer independente APROVADO COM RESSALVAS, com
    identificação do snapshot por SHA-256.
-   Acrescentada a seção 19 com escopo normativo, implementação,
    identidade do pacote, build/testes, matriz BOOT-11 a BOOT-14,
    validação funcional, resultados Windows e ressalvas.
-   Registradas as fronteiras preservadas: sem integração definitiva da
    CLI, sem ampliação de `translateFile()`/Jack → VM e sem início do
    Incremento 06.
-   Registrada a recomendação técnica favorável ao encerramento formal
    do Incremento 05, mantendo a decisão com o responsável.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 21. VMTranslator Parte 2 --- Incremento 06: integração final da CLI (29/11/2026)

### 21.1. Objetivo, autorização e papel deste registro

O Incremento 06 implementa a integração final do VMTranslator à CLI,
reunindo os recursos construídos nos Incrementos 01 a 05 em uma unidade
de tradução por arquivo individual ou diretório, com seleção automática
de Bootstrap, pré-análise global e publicação segura do Assembly.

A especificação operacional v1.2 foi expressamente aprovada pelo
responsável e tratada como normativa para a implementação. A aprovação
da especificação e a autorização de implementação não devem ser
confundidas com a decisão posterior de encerramento formal.

Este registro é produzido pelo **Desenvolvedor**. Seu propósito é
documentar: - a base de código recebida e a identidade do pacote
implementado; - as alterações efetivamente realizadas; - os arquivos e
comportamentos afetados; - os builds e verificações técnicas executados
pelo Desenvolvedor; - os resultados de build/teste fornecidos pelo
responsável; - a entrega encaminhada ao Testador; - a análise técnica do
parecer independente, sem assumir a autoria ou a execução dos testes do
Testador.

A matriz completa de testes, os procedimentos de avaliação independente
e a classificação de cada cenário pertencem ao handoff e ao relatório do
Testador. Este documento resume esses resultados apenas na medida
necessária para registrar a implementação e sua situação técnica.

### 21.2. Identidade da base e do pacote de implementação

A base recebida para o Incremento 06 foi `source(6).zip`, SHA-256:

`8caaafd0e401bc243b8e4b1128309f7336d0c00b998798f696221db46c232d5c`

O ZIP foi extraído e utilizado como snapshot de trabalho. O pacote não
continha metadados Git; portanto, não foi possível atribuir a essa base
branch, commit ou estado de working tree.

O pacote de implementação entregue ao responsável e posteriormente
avaliado pelo Testador foi:

`source(7)_incremento06_cli_integracao.zip`

SHA-256:

`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`

O Testador recebeu o arquivo identificado como
`source(7)_incremento06_cli_integracao(2).zip`, calculou o mesmo SHA-256
e confirmou a integridade estrutural. Assim, a implementação entregue
pelo Desenvolvedor e o snapshot efetivamente avaliado são identificados
pelo mesmo hash. O ZIP avaliado pelo Testador apresentou 146 entradas; a
contagem de entradas não altera a identidade criptográfica estabelecida
pelo SHA-256.

A especificação normativa utilizada foi:

`JackCompiler_Incremento06_Especificacao_Operacional_Revisao_v1.2(2).md`

SHA-256:

`28154fd0febef1085ce81ab4c763803b07517871db37e13a7be87acaa5781715`

A referência Nand2Tetris utilizada na avaliação foi
`nand2tetris(1).zip`, SHA-256
`296dcde294d7e3d45fba62f82835f2a31e0efcf7e11bd7b507fab16acbb6d409`.

### 21.3. Implementação realizada pelo Desenvolvedor

As alterações de implementação do Incremento 06 ficaram concentradas em:

1.  `cli/src/compilador_vm_cli.cpp`
2.  `tests/vmtranslator_cli_integration.cmake`

A integração da CLI passou a utilizar uma única chamada a
`VMTranslator::translateUnit()` para processar a unidade completa. Não
foi criado um fluxo paralelo de tradução por arquivo, nem foi utilizado
`translateFile()` como caminho de integração final.

#### Coleta e composição da unidade

-   A entrada pode ser um arquivo `.vm` individual ou um diretório.
-   Para diretórios, são coletados somente arquivos regulares `.vm`
    diretamente no nível superior; não há busca recursiva.
-   A extensão aceita é `.vm` minúscula.
-   Os arquivos são ordenados deterministicamente pelo nome nativo do
    arquivo.
-   Os conteúdos são mantidos em buffers e os respectivos
    `std::istringstream` permanecem vivos durante a chamada a
    `translateUnit()`.
-   Cada `VMTranslationInput` recebe o stream correspondente, o nome de
    origem em UTF-8 e o nome-base do arquivo.
-   A composição de todos os arquivos permite que a pré-análise global
    existente resolva referências e colisões entre arquivos antes da
    emissão.

#### Seleção de Bootstrap

-   Entrada por arquivo individual: Bootstrap desativado, inclusive
    quando o nome do arquivo é exatamente `Sys.vm`.
-   Entrada por diretório: Bootstrap ativado somente quando existe um
    arquivo chamado exatamente `Sys.vm` diretamente nesse diretório.
-   Um `Sys.vm` localizado apenas em subdiretório não ativa Bootstrap.
-   Não foi criada exceção específica para `NestedCall`: a regra geral
    por presença de `Sys.vm` no nível superior é aplicada também a esse
    projeto.

#### Saída e publicação

-   Arquivo individual: gera `<nome-base>.asm` no mesmo diretório do
    arquivo VM.
-   Diretório: gera `<nome-do-diretório>.asm` dentro do próprio
    diretório.
-   A tradução é preparada em memória; erro de leitura, parsing,
    pré-análise ou emissão interrompe o fluxo antes da publicação.
-   Conteúdo vazio não é publicado.
-   A publicação reutiliza o `AssemblyPublisher` já existente.
-   A mensagem de sucesso é apresentada somente após a publicação
    bem-sucedida.
-   Falhas preservam o destino anterior nos cenários cobertos pelos
    testes.

O fluxo `--compile` (Jack → VM) não foi alterado por esta implementação.

### 21.4. Testes de integração acrescentados pelo Desenvolvedor

O arquivo `tests/vmtranslator_cli_integration.cmake` foi ampliado para
cobrir a integração final, incluindo:

-   `Sys.vm` individual sem Bootstrap;
-   diretório com `Sys.vm` no nível superior e Bootstrap ativado;
-   `Sys.vm` apenas em subdiretório, sem Bootstrap;
-   diretório sem arquivos VM, com erro e sem publicação;
-   rejeição de extensão `.VM` maiúscula;
-   erro de parsing em arquivo posterior, preservando o destino
    anterior;
-   colisão de definições entre arquivos, rejeitada pela pré-análise
    global;
-   tradução determinística de diretório;
-   regressão de `--help` e `--compile`.

Esses são os testes preparados/integrados pelo Desenvolvedor. A execução
independente e a matriz de aceitação são registradas pelo Testador em
documento próprio.

### 21.5. Validação técnica executada pelo Desenvolvedor em Linux

Ambiente utilizado: - Linux; - GNU C++ 14.2.0; - CMake 3.31.6; - Python
3.13.5; - `BUILD_GUI=OFF`; - testes de regressão do Comparador XML e
VMTranslator habilitados.

Comandos executados:

``` bash
cmake -S . -B build-inc06 \
  -DBUILD_GUI=OFF \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON \
  -DBUILD_VMTRANSLATOR_TESTS=ON

cmake --build build-inc06 -j2

ctest --test-dir build-inc06 --output-on-failure
```

Build concluído com sucesso. CTest do Desenvolvedor: **5/5 PASS**:

1.  `comparadorxml_regression_tests`;
2.  `vmtranslator_tests`;
3.  `vmtranslator_functional_tests`;
4.  `vmtranslator_cli_integration`;
5.  `assemblypublisher_tests`.

`assemblypublisher_windows_tests` não foi compilado/executado nessa
configuração Linux.

Esta seção registra a verificação local do Desenvolvedor, não uma
aprovação independente. O Testador realizou posteriormente build e CTest
próprios, conforme a seção 21.8.

### 21.6. Build Windows e evidências fornecidas pelo responsável

A primeira tentativa de build Windows utilizou GCC 6.3.0
(`C:\MinGW\bin\g++.exe`) e falhou porque essa toolchain/configuração não
disponibilizava `<filesystem>`. O diagnóstico foi de incompatibilidade
da toolchain utilizada, não de defeito demonstrado na implementação.

Foi então utilizada a instalação MinGW-w64 GCC 13.1.0:

`C:\Qt\Tools\mingw1310_64\bin`

Com gerador `MinGW Makefiles`, `BUILD_GUI=OFF` e os testes de regressão
habilitados, o responsável executou a configuração e compilação. O build
terminou em 100%, produzindo `jack_cli.exe` e os executáveis de teste,
incluindo `assemblypublisher_windows_tests.exe`.

Posteriormente, o responsável informou ao Testador a execução Windows do
CTest: **6/6 PASS**, com os seguintes alvos:

1.  `comparadorxml_regression_tests`;
2.  `vmtranslator_tests`;
3.  `vmtranslator_functional_tests`;
4.  `vmtranslator_cli_integration`;
5.  `assemblypublisher_tests`;
6.  `assemblypublisher_windows_tests`.

O Testador recebeu a transcrição integral do CTest Windows e a
classificou como evidência fornecida pelo responsável, não como execução
direta do Testador. O tempo total informado foi 7,86 segundos.

O Desenvolvedor não declara ter executado os testes Windows. A
proveniência permanece atribuída ao responsável.

### 21.7. Entrega ao Testador

Foi entregue o snapshot:

`source(7)_incremento06_cli_integracao.zip`

SHA-256:

`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`

O pacote foi acompanhado de instruções de avaliação independente,
solicitando conferência de identidade, build, testes CTest, matriz
CLI-06-01 a CLI-06-17, seis cenários oficiais do Project 08, cinco
cenários do Project 07, caminhos Unicode/space, publicação e regressões.

O parecer do Testador aplica-se exclusivamente a esse hash e aos
cenários examinados.

### 21.8. Resultado da avaliação independente --- resumo para o registro do Desenvolvedor

O Testador emitiu parecer **APROVADO COM RESSALVAS** para o snapshot
SHA-256:

`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`

Resultados consolidados pelo Testador:

-   Build e CTest Linux: **5/5 PASS**, executados independentemente pelo
    Testador.
-   CTest Windows: **6/6 PASS**, executados pelo responsável e
    comprovados por transcrição fornecida ao Testador.
-   Matriz CLI-06-01 a CLI-06-17: aprovada, com ressalva específica de
    plataforma para CLI-06-15.
-   CLI-06-13: caminhos Unicode e espaços validados no Windows pelo
    responsável; leitura e publicação concluídas com código 0 e arquivo
    Assembly de 1.029 bytes no destino esperado.
-   Project 08: **6/6 PASS**.
-   Project 07: **5/5 PASS**.
-   Inspeção da integração: confirmada uma única chamada
    `translateUnit()` para a unidade, coleta não recursiva, ordenação
    determinística, seleção de Bootstrap por `Sys.vm` no nível superior,
    reutilização de `AssemblyPublisher` e preservação do fluxo
    `--compile`.

A matriz integral e as evidências pertencem ao handoff atualizado do
Testador e ao relatório independente; este resumo não os substitui.

#### Ressalvas que devem permanecer explícitas

1.  **CLI-06-15 --- fault injection integrado à CLI:** o cenário de
    falha de publicação foi reproduzido pelo Testador em Linux, com
    preservação do destino anterior e ausência de temporário residual.
    No Windows, os testes nativos do `AssemblyPublisher` passaram, mas o
    mesmo fault injection integrado à CLI não foi repetido. Portanto,
    não afirmar que esse cenário integrado específico foi validado em
    ambas as plataformas.
2.  **Emulador Hack:** Project 07 e Project 08 foram executados em
    emulador Hack independente, não no Hack CPU Emulator oficial. Os
    resultados foram comparados com os arquivos `.cmp` oficiais. A
    especificação admitia alternativa tecnicamente equivalente; não
    afirmar que a GUI oficial ou interpretação integral dos arquivos
    `.tst` foi executada.
3.  **Console Windows:** a mensagem de sucesso apresentou caracteres
    acentuados corrompidos. Isso não impediu a leitura do caminho
    Unicode nem a publicação do Assembly. O relatório classificou o fato
    como observação de codificação do console, não falha funcional da
    tradução.
4.  **Proveniência Windows:** CTest 6/6 e CLI-06-13 foram executados
    pelo responsável, não pelo Testador em Windows.
5.  **Limite do snapshot:** o parecer não certifica alterações
    posteriores, outra árvore de trabalho, commit ou binário distinto.
6.  **Git:** o Testador não realizou nem verificou operações Git. Este
    handoff também não registra commit, tag, release ou push decorrente
    do Incremento 06.

### 21.9. Análise técnica do Desenvolvedor

O Desenvolvedor confrontou o parecer do Testador com o escopo
implementado e com as evidências de build disponíveis.

Não foi identificado no parecer defeito funcional pendente que exija
nova alteração de código dentro do escopo do Incremento 06. A ressalva
de CLI-06-15 delimita a plataforma em que o fault injection integrado
foi reproduzido; não demonstra falha de publicação. Os testes nativos
Windows do `AssemblyPublisher` passaram, mas não substituem a reprodução
integrada que ficou limitada ao Linux.

A utilização do emulador independente não contradiz a especificação
v1.2, que admite alternativa tecnicamente equivalente quando o emulador
oficial não estiver disponível. A comparação com os `.cmp` oficiais está
registrada pelo Testador. A observação de codificação do console também
não indica falha na resolução dos caminhos Unicode nem na publicação.

Assim, a avaliação técnica do Desenvolvedor é favorável ao encerramento
do escopo implementado, mantendo integralmente as ressalvas de
proveniência e cobertura acima. Essa manifestação não substitui o
parecer independente nem a decisão formal do responsável.

### 21.10. Estado técnico e situação após a decisão do responsável

  ---------------------------------------------------------------------
  Dimensão                           Estado
  ---------------------------------- ----------------------------------
  Implementação da integração CLI    Concluída no snapshot identificado
  com `translateUnit()`

  Arquivo individual e unidade de    Implementados
  diretório

  Coleta não recursiva e ordenação   Implementadas
  determinística

  Seleção automática de Bootstrap    Implementada
  por `Sys.vm` no nível superior

  Pré-análise global e prevenção de  Integradas
  publicação parcial

  Reutilização de                    Integrada
  `AssemblyPublisher`

  Fluxo Jack → VM / `--compile`      Preservado nos cenários avaliados

  Build/CTest Linux do Desenvolvedor 5/5 PASS

  Build/CTest Linux independente do  5/5 PASS
  Testador

  CTest Windows                      6/6 PASS, execução do responsável

  Matriz CLI-06-01 a CLI-06-17       Aprovada pelo Testador, com
                                     ressalva de plataforma em
                                     CLI-06-15

  Project 08                         6/6 PASS em emulador independente

  Project 07                         5/5 PASS em emulador independente

  Parecer independente               APROVADO COM RESSALVAS

  Avaliação técnica do Desenvolvedor Favorável ao encerramento

  Decisão formal do responsável      **ENCERRADO --- decisão expressa
                                     em 29/11/2026**

  Operações Git                      Nenhuma realizada ou confirmada
  ---------------------------------------------------------------------

**Decisão formal do responsável:** o responsável pelo projeto aprovou
expressamente o encerramento do Incremento 06 em 29/11/2026, aceitando
as ressalvas registradas na seção 21.8 e limitando o encerramento ao
escopo implementado no snapshot SHA-256
`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.

O Incremento 06 fica, portanto, **FORMALMENTE ENCERRADO**. O parecer
independente permanece classificado como **APROVADO COM RESSALVAS**; a
decisão do responsável não elimina, reclassifica nem oculta as ressalvas
de proveniência, cobertura e plataforma.

O encerramento não certifica snapshots ou alterações posteriores, não
declara realizadas operações Git e não autoriza automaticamente novos
incrementos, alterações em outras frentes, commit, tag, release ou push.
Nenhum commit, tag, release ou push foi realizado nesta etapa.

### 21.11. Registro da decisão formal do responsável

-   **Decisão:** encerramento formal do Incremento 06.
-   **Autoridade decisória:** responsável pelo projeto.
-   **Data registrada:** 29/11/2026.
-   **Escopo:** Incremento 06 --- integração final, unidades de
    tradução, CLI, múltiplos arquivos e publicação --- conforme
    Especificação Operacional v1.2.
-   **Identidade da implementação abrangida:** snapshot
    `source(7)_incremento06_cli_integracao.zip`, SHA-256
    `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
-   **Parecer independente considerado:** APROVADO COM RESSALVAS, com as
    ressalvas integralmente preservadas na seção 21.8.
-   **Efeito:** o incremento passa de "implementado e apto à decisão"
    para "formalmente encerrado".
-   **Limites:** a decisão não altera o conteúdo do parecer do Testador,
    não amplia o escopo avaliado e não equivale a commit, tag, release
    ou push.

### 21.12. Referências documentais e de entrega

-   Especificação Operacional do Incremento 06, revisão v1.2, SHA-256
    `28154fd0febef1085ce81ab4c763803b07517871db37e13a7be87acaa5781715`.
-   Handoff atualizado do Testador:
    `handoff_testador_jackcompiler_atualizado_2026-11-29_incremento06(2).md`.
-   Relatório de avaliação independente:
    `relatorios/relatorio_avaliacao_independente_vmtranslator_incremento06_2026-11-29.md`.
-   Snapshot avaliado: `source(7)_incremento06_cli_integracao(2).zip`,
    SHA-256
    `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
-   Build Windows fornecido: `build-inc06-mingw1310(1).zip`, SHA-256
    `ae024b8d222c9be6162e616a50235691af62d747e18afbdb77db692a43e68da6`.
-   Referência Nand2Tetris: `nand2tetris(1).zip`, SHA-256
    `296dcde294d7e3d45fba62f82835f2a31e0efcf7e11bd7b507fab16acbb6d409`.

------------------------------------------------------------------------

## 22. Registro de mudanças --- atualização de 29/11/2026

-   Atualizado o resumo inicial para registrar o encerramento formal do
    Incremento 06 por decisão expressa do responsável pelo projeto.
-   Acrescentada a seção 21 com o escopo efetivamente implementado pelo
    Desenvolvedor, arquivos alterados, coleta de arquivos, composição da
    unidade, seleção de Bootstrap e publicação.
-   Registradas a identidade do snapshot entregue e avaliado, a
    especificação normativa v1.2 e os hashes dos materiais de
    referência.
-   Registrados separadamente o build/CTest Linux executado pelo
    Desenvolvedor, o build/CTest Linux independente do Testador e o
    CTest Windows executado pelo responsável.
-   Incorporado resumo do parecer independente sem reproduzir a matriz
    integral do Testador.
-   Preservadas as ressalvas de CLI-06-15, emulador independente,
    proveniência Windows, codificação do console e limite de identidade
    do snapshot.
-   Registrada a análise técnica favorável do Desenvolvedor e, nesta
    atualização, a decisão expressa do responsável pelo encerramento
    formal do Incremento 06.
-   Atualizada a tabela de estado e incluído registro próprio da
    decisão, delimitando-a ao snapshot avaliado e preservando
    integralmente as ressalvas do parecer independente.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 23. `AssemblyPublisher` --- correção de publicação POSIX/Linux após o Incremento 06 (29/11/2026)

### 23.1. Delimitação e relação com o Incremento 06

Esta atividade trata de uma correção posterior na infraestrutura de
publicação do `AssemblyPublisher`, identificada durante uma avaliação
específica de concorrência e falhas no caminho POSIX.

O Incremento 06 da VMTranslator permanece **FORMALMENTE ENCERRADO**,
conforme a decisão expressa do responsável registrada na seção 21. A
correção descrita aqui não reabre, altera ou amplia administrativamente
aquele incremento. O parecer e a decisão de encerramento do Incremento
06 continuam vinculados exclusivamente ao snapshot SHA-256:

`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`

A atividade atual é uma correção subsequente do `AssemblyPublisher`, com
escopo de garantia forte deliberadamente limitado a Linux. A
implementação Windows existente foi preservada, mas a validação Windows
da nova versão ainda está pendente.

### 23.2. Histórico da primeira correção POSIX e defeitos encontrados

Uma primeira correção POSIX foi preparada para tratar: - recuperação do
destino original quando a segunda operação de renomeação falhasse; -
reserva exclusiva de arquivos temporários; - publicação sem sobrescrita
de destino novo; - separação de diagnósticos POSIX e Windows; - testes
nativos POSIX.

A primeira avaliação independente, entretanto, reprovou aquela
composição de código. O Testador identificou:

1.  **DEF-POSIX-01 --- sobrescrita concorrente do destino durante
    substituição:** depois que o destino original era movido para
    backup, outro processo podia criar o destino final; a renomeação
    subsequente podia sobrescrever esse arquivo concorrente.
2.  **DEF-POSIX-02 --- sobrescrita concorrente do nome de backup:**
    havia uma janela entre verificar a inexistência do backup e mover o
    destino original para aquele nome.
3.  **DEF-POSIX-03 --- falha de limpeza sem diagnóstico:** se a
    publicação por `link()` fosse concluída, mas `unlink()` do
    temporário falhasse, o temporário podia permanecer sem que a CLI
    informasse a condição.
4.  **Risco POSIX-01 --- descritor temporário fechado e caminho
    reaberto:** a reserva exclusiva era seguida pelo fechamento do
    descritor e pela reabertura do caminho para escrita, criando uma
    janela de substituição do objeto associado ao nome temporário.

O parecer independente daquela primeira rodada foi **REPROVADO ---
retornar ao Desenvolvedor**. A avaliação também apontou a necessidade de
testes nativos com concorrência entre processos e injeção determinística
de falhas. O registro detalhado da matriz e das evidências pertence ao
handoff e ao relatório do Testador; esta seção mantém apenas o histórico
necessário à compreensão da correção subsequente.

### 23.3. Base recebida e decisão de plataforma

Para a nova rodada, o responsável forneceu `source(8).zip`, com SHA-256:

`e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`

O pacote foi utilizado como base para a correção v2. A estratégia
técnica aprovada pelo responsável estabeleceu que a garantia forte seria
exigida **somente em Linux**. Em outros sistemas POSIX, a implementação
deve falhar explicitamente com `ENOTSUP`, sem recorrer a uma sequência
alternativa que não ofereça a mesma garantia contra sobrescrita
concorrente. O caminho nativo Windows deve permanecer preservado.

A estratégia Linux adotada foi: - usar
`renameat2(..., RENAME_NOREPLACE)` para reservar o nome de backup,
publicar o temporário e realizar movimentos de recuperação sem
sobrescrever objetos concorrentes; - tentar nomes alternativos de backup
quando o nome candidato já estiver ocupado; - manter aberto o descritor
do arquivo temporário reservado exclusivamente durante a escrita; -
escrever pelo descritor, tratando `EINTR`, e executar `fsync()` antes do
fechamento; - eliminar o fluxo de publicação baseado em
`link()`/`unlink()`; - falhar de forma segura, sem fallback inseguro,
quando `renameat2` não estiver disponível ou não oferecer a operação
requerida.

### 23.4. Implementação v2 entregue pelo Desenvolvedor

Pacote entregue:

`JackCompiler_AssemblyPublisher_Linux_fix_v2.zip`

SHA-256:

`01e83f092307aad8809247108e908b1cab80cb0470e7f00a176784ab34130403`

Relatório técnico entregue:

`Relatorio_correcao_AssemblyPublisher_Linux_v2.md`

SHA-256:

`f13c6c076bf3b85ae2549457c70815899c525ce19c4ac3046e16af290700749d`

A implementação v2 foi preparada para tratar os três defeitos
identificados na primeira avaliação:

-   **DEF-POSIX-01:** publicação e restauração usam `RENAME_NOREPLACE`,
    impedindo a substituição de um destino que tenha sido criado
    concorrentemente.
-   **DEF-POSIX-02:** o nome de backup é reservado atomicamente; se já
    estiver ocupado, a implementação procura outro sufixo sem
    sobrescrever o objeto existente.
-   **DEF-POSIX-03:** a publicação deixa de depender da combinação
    `link()`/`unlink()`; a movimentação atômica por renomeação elimina a
    condição anterior em que a publicação podia ser bem-sucedida e a
    remoção do temporário falhar separadamente.
-   **Risco do descritor:** a escrita utiliza o descritor originalmente
    reservado, sem fechar e reabrir o caminho temporário para escrever o
    conteúdo.

A entrega também inclui o tratamento explícito de
ausência/indisponibilidade de `renameat2` e a preservação do caminho
nativo Windows. A descrição acima registra a implementação entregue; a
confirmação independente dos comportamentos está na seção seguinte.

### 23.5. Reavaliação independente do Testador --- Linux v2

O Testador recebeu e avaliou
`JackCompiler_AssemblyPublisher_Linux_fix_v2.zip`. O SHA-256 calculado
na avaliação coincidiu com o hash informado pelo Desenvolvedor:

`01e83f092307aad8809247108e908b1cab80cb0470e7f00a176784ab34130403`

O Testador confirmou a integridade estrutural do pacote, com 189
entradas e 150 arquivos regulares, incluindo `core/`, `cli/`, `tests/`,
`third_party/` e documentos.

No ambiente Linux x86_64, com kernel 6.18.57, glibc 2.41, GCC 14.2.0 e
CMake 3.31.6, o Testador realizou build independente e obteve **CTest
5/5 PASS**:

1.  `comparadorxml_regression_tests`;
2.  `vmtranslator_tests`;
3.  `vmtranslator_functional_tests`;
4.  `vmtranslator_cli_integration`;
5.  `assemblypublisher_tests`.

Além da suíte CTest, a avaliação utilizou harnesses independentes e
`LD_PRELOAD` para injeção determinística de falhas em `renameat2`,
`write`, `fsync` e `close`, bem como processos concorrentes
sincronizados. Os testes de concorrência foram executados com processos
separados; os cenários de publicação em destino inexistente foram
repetidos em 50 rodadas.

O Testador registrou, entre outros, os seguintes resultados:

-   falha da primeira movimentação: destino original preservado e
    temporário removido;
-   falha da segunda movimentação com rollback possível: destino
    original restaurado byte a byte;
-   falha de publicação e de rollback por presença de destino
    concorrente: destino concorrente, backup original e temporário
    preservados, com caminhos informados;
-   publicação normal de destino novo e substituição normal: aprovadas;
-   nomes de backup e temporário já ocupados: tratados sem reutilização
    destrutiva;
-   reserva concorrente de temporários: aprovada;
-   publicação concorrente em destino inicialmente inexistente:
    exatamente um processo venceu e o outro recebeu recusa `EEXIST` nas
    50 rodadas;
-   falhas injetadas de `write`, `fsync` e `close`: CLI retornou erro e
    o temporário foi removido nos cenários verificados;
-   `EINTR` em escrita: repetição da operação e publicação bem-sucedida;
-   ausência de suporte a `renameat2`, simulada por `ENOSYS`,
    `EOPNOTSUPP` e `EINVAL`: falha segura, sem fallback, preservando o
    destino original;
-   cinco projetos oficiais do Nand2Tetris Project 07: 5/5 aprovados em
    emulador Hack independente, com comparação aos arquivos `.cmp`
    oficiais.

Com base nos cenários independentes, o Testador considerou
**DEF-POSIX-01, DEF-POSIX-02 e DEF-POSIX-03 corrigidos**.

### 23.6. Parecer independente e pendências

O parecer do Testador para a v2 foi:

**INCONCLUSIVO --- validação Linux favorável; gate Windows pendente.**

O resultado não deve ser convertido em aprovação multiplataforma. As
pendências e limitações registradas são:

1.  **Windows/MinGW pendente:** o Testador não dispunha de Windows,
    MinGW ou Wine e não executou build, CTest,
    `assemblypublisher_windows_tests` nem inicialização da CLI para a
    v2. O resultado Windows 6/6 da validação anterior, executado pelo
    responsável para outra composição, não substitui a validação da v2.
2.  **Rastreabilidade da base pendente:** embora o hash de
    `source(8).zip` esteja registrado nesta seção, esse ZIP não foi
    anexado à reavaliação do Testador. Por isso, o Testador não
    conseguiu confirmar o diff exato entre a base `source(8).zip` e o
    pacote v2. A comparação com `source(7)` não resolve essa lacuna.
3.  **Risco residual do nome temporário:** o descritor permanece aberto
    durante a escrita, mas, depois do `close()` e antes da publicação,
    um agente com permissão para modificar o diretório pode substituir o
    nome temporário. O Testador reproduziu essa condição por
    `LD_PRELOAD`. Ela foi classificada como risco residual não
    impeditivo sob o modelo de confiança declarado, no qual o diretório
    de saída é controlado pelo usuário/processo. Não se deve generalizar
    a garantia para diretórios compartilhados ou não confiáveis.
4.  **Durabilidade do diretório:** o arquivo é sincronizado com
    `fsync()`, mas não há `fsync()` explícito do diretório pai após a
    renomeação. Portanto, não se deve prometer persistência da entrada
    de diretório após queda de energia.
5.  **Suporte real em outros ambientes:** `ENOSYS`, `EOPNOTSUPP` e
    `EINVAL` foram injetados para verificar a falha segura; a avaliação
    não testou um kernel/filesystem real sem suporte a `renameat2`.
    Sistemas POSIX não Linux também não foram compilados.
6.  **Emulador Project 07:** a execução foi feita em emulador Hack
    independente, não no Hack CPU Emulator oficial, com comparação aos
    `.cmp` oficiais.

O relatório independente e o handoff do Testador são os registros de
referência para a matriz integral, métodos, resultados e limitações.

### 23.7. Análise técnica do Desenvolvedor

A avaliação independente fornece evidência favorável de que a v2 corrige
os três defeitos identificados na primeira rodada no ambiente Linux
testado. Os testes concorrentes e a injeção de falhas abordaram
precisamente as janelas de sobrescrita e recuperação que motivaram a
reprovação anterior.

O risco residual do nome temporário deve permanecer explícito. A
implementação protege o objeto pelo descritor durante a escrita, mas não
mantém o descritor aberto até a operação de publicação. A garantia
depende, portanto, da premissa de que o diretório de saída é controlado
pelo usuário/processo e não pode ser modificado por um agente
concorrente não confiável.

A ausência de `fsync()` do diretório pai também limita qualquer
afirmação sobre durabilidade após falha de energia. Essa limitação não
equivale a falha nos cenários funcionais de publicação avaliados, mas
deve permanecer documentada.

O parecer INCONCLUSIVO é adequado enquanto o gate Windows e a
rastreabilidade exata contra `source(8).zip` não forem resolvidos. A
validação Linux favorável não autoriza declarar a correção globalmente
homologada.

### 23.8. Estado consolidado e próximos passos

  ---------------------------------------------------------------------
  Dimensão                           Estado
  ---------------------------------- ----------------------------------
  Correção v2 entregue pelo          Concluída
  Desenvolvedor

  Identidade do pacote v2            SHA-256 confirmado pelo Testador

  Build Linux independente           Aprovado

  CTest Linux independente           5/5 PASS

  DEF-POSIX-01                       Corrigido nos testes independentes

  DEF-POSIX-02                       Corrigido nos testes independentes

  DEF-POSIX-03                       Corrigido nos testes independentes

  Concorrência Linux                 Cenários avaliados, incluindo 50
                                     rodadas por processo

  Falhas de `write`, `fsync`,        Cenários avaliados
  `close` e `EINTR`

  Falha segura sem `renameat2`       Cenários injetados aprovados

  Project 07                         5/5 em emulador Hack independente

  Risco residual de substituição do  Aceitável somente sob a premissa
  nome temporário                    de diretório controlado; permanece
                                     documentado

  Durabilidade após queda de energia Não garantida para a entrada do
                                     diretório pai

  Build/CTest Windows/MinGW da v2    Pendente

  Rastreabilidade exata contra       Pendente
  `source(8).zip`

  Parecer independente global        INCONCLUSIVO

  Homologação multiplataforma        Não concluída

  Operações Git                      Nenhuma realizada ou confirmada
  ---------------------------------------------------------------------

Próximos passos necessários antes de considerar a validação global
concluída:

1.  O responsável deve executar build e CTest Windows/MinGW sobre
    exatamente o pacote
    `JackCompiler_AssemblyPublisher_Linux_fix_v2.zip`, sem alterar os
    fontes entre a avaliação Linux e a Windows, incluindo
    `assemblypublisher_windows_tests` e a inicialização da CLI.
2.  Para fechar a rastreabilidade, deve ser disponibilizado novamente ao
    Testador o `source(8).zip` com hash
    `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`,
    permitindo a comparação exata da base com a composição v2.
3.  Após essas evidências, o Testador deverá emitir parecer atualizado,
    preservando a distinção entre execução independente e evidência
    fornecida pelo responsável.
4.  A decisão de homologação/encerramento da correção permanece com o
    responsável pelo projeto.

Nenhum commit, tag, release ou push foi realizado ou confirmado nesta
atividade. O estado formal de encerramento do Incremento 06 permanece
inalterado.

### 23.9. Referências documentais e artefatos

-   Base fornecida: `source(8).zip`, SHA-256
    `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.
-   Pacote v2: `JackCompiler_AssemblyPublisher_Linux_fix_v2.zip`,
    SHA-256
    `01e83f092307aad8809247108e908b1cab80cb0470e7f00a176784ab34130403`.
-   Relatório do Desenvolvedor:
    `Relatorio_correcao_AssemblyPublisher_Linux_v2.md`, SHA-256
    `f13c6c076bf3b85ae2549457c70815899c525ce19c4ac3046e16af290700749d`.
-   Relatório independente:
    `relatorio_reavaliacao_independente_assemblypublisher_linux_v2_2026-11-29(1).md`.
-   Handoff do Testador atualizado:
    `handoff_testador_jackcompiler_atualizado_2026-11-29_assemblypublisher_v2(1).md`.

------------------------------------------------------------------------

## 24. Registro de mudanças --- atualização de 29/11/2026

-   Atualizado o resumo inicial para incluir a correção subsequente do
    `AssemblyPublisher` POSIX/Linux, mantendo explícito que a validação
    global permanece inconclusiva.
-   Acrescentada a seção 23 ao Handoff do Desenvolvedor, distinguindo a
    primeira correção reprovada, a estratégia Linux v2, a implementação
    entregue e a reavaliação independente.
-   Registrados os hashes de `source(8).zip`, do pacote v2 e do
    relatório do Desenvolvedor.
-   Registrados os resultados Linux independentes: build, CTest 5/5,
    cenários nativos de concorrência, injeção de falhas, suporte a
    `renameat2` e Project 07.
-   Registrados os defeitos DEF-POSIX-01, DEF-POSIX-02 e DEF-POSIX-03
    como corrigidos nos testes independentes Linux.
-   Preservados o risco residual de substituição do nome temporário após
    `close()`, a ausência de `fsync()` do diretório pai e os limites de
    generalização.
-   Registrados como pendentes o gate Windows/MinGW da v2 e a
    rastreabilidade exata contra `source(8).zip`.
-   Preservado o parecer independente **INCONCLUSIVO** e a ausência de
    homologação multiplataforma.
-   Explicitado que a correção é posterior e independente do Incremento
    06, cujo encerramento formal permanece intacto.
-   Nenhuma operação Git foi realizada.

## 25. `AssemblyPublisher` v2.1 --- correção de compilação Windows/MinGW (29/11/2026)

### 25.1. Origem da ocorrência

O responsável executou a configuração/build do pacote v2 no checkout
Windows com MinGW Qt GCC 13.1.0 e CMake 3.30.5. A configuração CMake foi
concluída, mas a compilação falhou em `cli/src/compilador_vm_cli.cpp`,
na linha 635, com `expected ',' or ';' before 'return'`. Os demais erros
de escopo/namespace foram consequência sintática em cascata.

A inspeção do trecho 611--650, fornecido pelo responsável, e a leitura
do arquivo dentro do pacote v2 confirmaram uma chave `}` excedente após
`CloseHandle(tempHandle)`. O `if (!FlushFileBuffers(tempHandle))` já era
fechado antes; a chave adicional encerrava indevidamente a lambda antes
de `return true`.

### 25.2. Correção aplicada

Foi removida somente a chave excedente em
`cli/src/compilador_vm_cli.cpp`. Os dois `#endif` foram preservados: um
encerra o bloco `#ifdef _WIN32` relativo a `FlushFileBuffers`; o outro
encerra o ramo `#else` da implementação específica do writer. Não houve
alteração no caminho Linux, em `assemblypublisher.cpp`, no cabeçalho
público ou nos testes.

A alteração foi aplicada sobre o pacote v2 identificado pelo SHA-256
`01e83f092307aad8809247108e908b1cab80cb0470e7f00a176784ab34130403`, cuja
base declarada é `source(8).zip`, SHA-256
`e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.

### 25.3. Identidade da entrega v2.1

Pacote:
`JackCompiler_AssemblyPublisher_Linux_fix_v2.1_Windows_compile_fix.zip`

SHA-256:
`f322bbce961d240c591d7569508d67bf7068e51727c2cc3663c57d8cb105a5f9`

Relatório:
`Relatorio_correcao_AssemblyPublisher_v2_1_Windows_compile_fix.md`

SHA-256 do relatório:
`2a3808e24b63b1dd27a17c041feb266be3500ad80c5f728245714d3856e29a24`

O ZIP foi testado estruturalmente (`unzip -t` sem erros). A comparação
integral de `source(8).zip` com o pacote corrigido, desconsiderando
apenas o diretório `build-posix-review/` que era artefato de build
incluído na base, confirmou quatro arquivos de projeto diferentes:
`cli/include/jack/cli/assemblypublisher.h`,
`cli/src/assemblypublisher.cpp`, `cli/src/compilador_vm_cli.cpp` e
`tests/assemblypublisher_tests.cpp`. Esses são os arquivos alterados
pela correção v2 em relação à base. A diferença específica v2.1 em
relação à v2 é somente a remoção da chave excedente em
`cli/src/compilador_vm_cli.cpp`.

### 25.4. Validação executada pelo Desenvolvedor

Ambiente desta execução: Linux x86_64, GCC 14.2.0, CMake 3.31.6.

Configuração usada:

``` bash
cmake -S . -B build-v2-corrected-linux \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build-v2-corrected-linux --parallel 2
ctest --test-dir build-v2-corrected-linux --output-on-failure
```

Resultados: build completo de `jack_cli` e dos alvos de teste; CTest
**5/5 PASS**: `comparadorxml_regression_tests`, `vmtranslator_tests`,
`vmtranslator_functional_tests`, `vmtranslator_cli_integration` e
`assemblypublisher_tests`. A execução de `jack_cli --help` terminou com
código 0.

Esta validação Linux confirma que a correção sintática não prejudicou a
compilação nem a suíte Linux. Não valida o ramo `_WIN32`. Não havia
cross-compiler MinGW disponível neste ambiente; portanto, não declaro
build Windows concluído.

### 25.5. Diagnóstico da configuração CTest com zero testes no Windows

A configuração anterior do responsável omitiu
`-DBUILD_VMTRANSLATOR_TESTS=ON`. O `CMakeLists.txt` define
`BUILD_VMTRANSLATOR_TESTS` com padrão `OFF`; os comandos
`enable_testing()` e os registros `add_test()` da suíte VMTranslator e
do `AssemblyPublisher`, incluindo `assemblypublisher_windows_tests` sob
`WIN32`, estão condicionados a essa opção. Assim, `ctest -N` com
`Total Tests: 0` decorreu de testes não habilitados, e não demonstra
falha ou aprovação de testes.

Para a próxima avaliação Windows, configurar com
`-DBUILD_VMTRANSLATOR_TESTS=ON`. Para incluir também
`comparadorxml_regression_tests`, acrescentar
`-DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`. A configuração deverá ser
nova/limpa para evitar cache de opções anteriores.

### 25.6. Comandos Windows recomendados para validação v2.1

Executar no checkout que recebeu o conteúdo integral do pacote v2.1, em
diretório de build novo:

``` powershell
cd E:\Projetos\Compiladores\compilador

cmake -S . -B build-assemblypublisher-v2.1-mingw `
    -G "MinGW Makefiles" `
    -DCMAKE_MAKE_PROGRAM="C:/Qt/Tools/mingw1310_64/bin/mingw32-make.exe" `
    -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe" `
    -DBUILD_GUI=OFF `
    -DBUILD_VMTRANSLATOR_TESTS=ON `
    -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON

cmake --build .\build-assemblypublisher-v2.1-mingw --parallel
ctest --test-dir .\build-assemblypublisher-v2.1-mingw -N
ctest --test-dir .\build-assemblypublisher-v2.1-mingw --output-on-failure
.\build-assemblypublisher-v2.1-mingw\jack_cli.exe --help
```

Antes do CTest, confirmar que `ctest -N` lista
`assemblypublisher_windows_tests`. Se não listar, interromper e
inspecionar o cache/configuração; não interpretar `No tests were found`
como aprovação.

### 25.7. Estado consolidado

  Item                                 Estado
  ------------------------------------ ---------------------------------------
  Diagnóstico da falha de sintaxe v2   Confirmado
  Correção mínima v2.1                 Aplicada
  Integridade do pacote v2.1           ZIP íntegro
  Rastreabilidade contra source(8)     Comparação concluída
  Build Linux v2.1                     Aprovado
  CTest Linux v2.1                     5/5 PASS
  `jack_cli --help` Linux              Código 0
  Build Windows/MinGW v2.1             Pendente
  `assemblypublisher_windows_tests`    Pendente
  CLI Windows                          Pendente
  Parecer global independente          Ainda inconclusivo até nova avaliação

**Nota de atualização temporal:** a tabela acima registra o estado no
momento da conclusão da seção 25, antes da execução Windows posterior
realizada pelo responsável. A seção 27 atualiza esse estado: build
Windows/MinGW v2.1 e CTest 6/6, incluindo `assemblypublisher_windows_tests`,
foram aprovados pelo responsável. A validação independente Windows pelo
Testador continuou pendente.

Nenhuma operação Git foi realizada. O encerramento formal do Incremento
06 permanece inalterado; esta correção continua sendo atividade
posterior e separada.

------------------------------------------------------------------------

## 26. Registro de mudanças --- atualização v2.1 (29/11/2026)

-   Acrescentada a seção 25 com o diagnóstico confirmado da chave
    excedente no writer Windows, a correção mínima, os hashes da entrega
    e a rastreabilidade contra `source(8).zip`.
-   Registrado build Linux completo, CTest 5/5 e execução
    `jack_cli --help`.
-   Identificada a causa de `ctest -N` retornar zero testes:
    `BUILD_VMTRANSLATOR_TESTS` não foi habilitado na configuração
    anterior.
-   Atualizados os comandos de validação Windows para habilitar a suíte,
    incluindo `assemblypublisher_windows_tests`.
-   Mantido o gate Windows/MinGW pendente; nenhuma aprovação
    multiplataforma foi declarada.
-   Nenhuma operação Git foi realizada.

## 27. Registro de validação Windows/MinGW v2.1 pelo responsável (29/11/2026)

Após a entrega v2.1, o responsável executou a configuração, compilação e
testes no ambiente Windows do projeto, usando MinGW Qt GCC 13.1.0 e o
gerador CMake `MinGW Makefiles`. A saída integral foi fornecida nesta
conversa.

### 27.1. Configuração

Comando executado com as duas opções de testes habilitadas:

``` powershell
cmake -S . -B build-assemblypublisher-v2.1-mingw `
    -G "MinGW Makefiles" `
    -DCMAKE_MAKE_PROGRAM="C:/Qt/Tools/mingw1310_64/bin/mingw32-make.exe" `
    -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe" `
    -DBUILD_GUI=OFF `
    -DBUILD_VMTRANSLATOR_TESTS=ON `
    -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
```

CMake detectou GNU 13.1.0 e concluiu configuração e geração sem erros.

### 27.2. Compilação

`cmake --build .\build-assemblypublisher-v2.1-mingw --parallel` concluiu
com sucesso. Foram construídos, entre outros,
`assemblypublisher_tests.exe`, `assemblypublisher_windows_tests.exe`,
`comparadorxml_regression_tests.exe`, `vmtranslator_tests.exe`,
`vmtranslator_functional_driver.exe` e `jack_cli.exe`. O alvo `jack_cli`
chegou a 100%.

### 27.3. Registro e execução dos testes

`ctest -N` listou seis testes, incluindo explicitamente
`assemblypublisher_windows_tests`. A execução
`ctest --output-on-failure` terminou com **100% tests passed, 0 tests
failed out of 6**:

  Teste                               Resultado
  ----------------------------------- -----------
  `comparadorxml_regression_tests`    PASS
  `vmtranslator_tests`                PASS
  `vmtranslator_functional_tests`     PASS
  `vmtranslator_cli_integration`      PASS
  `assemblypublisher_tests`           PASS
  `assemblypublisher_windows_tests`   PASS

Tempo total informado pelo CTest: 6,91 segundos.

### 27.4. Inicialização da CLI

`jack_cli.exe --help` executou e exibiu a sintaxe de uso, incluindo os
modos `--compile`, `compile`, `--translate` e `--help`. O comando
retornou ao prompt sem erro aparente. A saída comprova inicialização e
processamento de `--help`; não equivale a um teste operacional de
tradução/publicação de Assembly em cenário real.

### 27.5. Estado consolidado após a evidência Windows

  ---------------------------------------------------------------------------
  Item                                Estado              Proveniência
  ----------------------------------- ------------------- -------------------
  Diagnóstico da falha de sintaxe v2  Confirmado          Inspeção do
                                                          código/erro GCC

  Correção mínima v2.1                Aplicada            Desenvolvedor

  Integridade do pacote v2.1          ZIP íntegro         Verificação do
                                                          pacote

  Rastreabilidade contra `source(8)`  Comparação          Desenvolvedor
                                      concluída

  Build Linux v2.1                    PASS                Desenvolvedor,
                                                          Linux x86_64

  CTest Linux v2.1                    5/5 PASS            Desenvolvedor,
                                                          Linux x86_64

  Build Windows/MinGW v2.1            PASS                Responsável, log
                                                          fornecido em
                                                          29/11/2026

  CTest Windows/MinGW v2.1            6/6 PASS            Responsável, log
                                                          fornecido em
                                                          29/11/2026

  `assemblypublisher_windows_tests`   PASS                Responsável,
                                                          Windows/MinGW

  Inicialização `jack_cli --help`     PASS                Responsável,
  Windows                                                 Windows/MinGW

  Tradução/publicação real de         Não demonstrada por Pendente, se
  Assembly no Windows                 este log            exigida pelo plano
                                                          de testes

  Reavaliação independente do         Não realizada       Fora do escopo do
  Testador em Windows                                     log apresentado
  ---------------------------------------------------------------------------

A falha de compilação v2 foi corrigida e a v2.1 passou a compilar e
executar sua suíte CTest no ambiente Windows/MinGW do responsável.
Somada à validação Linux favorável já registrada, há evidência positiva
de compilação e testes automatizados nas duas plataformas. A
proveniência deve permanecer explícita: a bateria Linux foi executada
pelo Desenvolvedor e/ou Testador conforme as seções anteriores; a
bateria Windows aqui registrada foi executada pelo responsável, não pelo
Testador independente.

Nenhuma operação Git foi realizada. O encerramento formal do Incremento
06 permanece inalterado; a correção AssemblyPublisher continua sendo
atividade posterior e separada.

## 28. Correção da geração de Assembly Hack --- v2.2 candidata (29/11/2026)

### 28.1. Origem e rastreabilidade

Foi recebido o encaminhamento para investigar a rejeição de `M=M+D` pelo
assembler oficial durante a validação Windows da v2.1.

A base `source(8).zip` foi disponibilizada e verificada:

-   SHA-256:
    `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.
-   ZIP íntegro (`ZipFile.testzip()` sem erro).

Pacote de entrada v2.1:

-   `JackCompiler_AssemblyPublisher_Linux_fix_v2.1_Windows_compile_fix.zip`
-   SHA-256:
    `f322bbce961d240c591d7569508d67bf7068e51727c2cc3663c57d8cb105a5f9`.

### 28.2. Causa raiz

A causa foi localizada em
`core/src/vmtranslator/assemblycodewriter.cpp`, no caso
`ArithmeticOperation::Add` do método
`AssemblyCodeWriter::writeArithmetic`. A implementação emitia `M=M+D`;
foi alterada para `M=D+M`, preservando a sequência de desempilhamento e
a semântica da soma.

A inspeção também identificou que `tests/vmtranslator_tests.cpp`
esperava explicitamente `M=M+D`, e o emulador funcional interno aceitava
essa forma. Esses dois pontos permitiam que a regressão passasse pela
suíte.

Os casos `Sub`, `Neg`, `And`, `Or`, `Not`, `Eq`, `Gt` e `Lt` não
exigiram alteração de produção. Foram preservadas as formas `M=M-D`,
`M=M&D` e `M=M|D` conforme a orientação do encaminhamento.

### 28.3. Arquivos modificados

1.  `core/src/vmtranslator/assemblycodewriter.cpp` --- forma canônica de
    `add`.
2.  `tests/vmtranslator_tests.cpp` --- expectativa corrigida e cobertura
    das operações aritméticas/lógicas.
3.  `tests/vmtranslator_cli_integration.cmake` --- exige `M=D+M` e
    rejeita `M=M+D`.
4.  `tests/vmtranslator_functional_driver.cpp` --- cenário
    `ARITH-CANONICAL`.
5.  `tests/vmtranslator_functional_tests.py` --- validação de gramática
    C-instruction; `M+D` removido da tabela, com preservação de `M&D` e
    `M|D`.
6.  `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_2.md`
    --- relatório técnico da entrega.

### 28.4. Validação executada pelo Desenvolvedor --- Linux

Ambiente: Linux x86_64, kernel 6.18.57, GCC 14.2.0 Debian, CMake 3.31.6
e Python 3.13.5.

Comandos:

``` bash
cmake -S . -B build-v22-linux \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build-v22-linux -j2
ctest --test-dir build-v22-linux -N
ctest --test-dir build-v22-linux --output-on-failure
```

Resultados: configuração e build completos; cinco testes registrados;
CTest **5/5 PASS** (`comparadorxml_regression_tests`,
`vmtranslator_tests`, `vmtranslator_functional_tests`,
`vmtranslator_cli_integration`, `assemblypublisher_tests`). O novo
cenário `ARITH-CANONICAL` exercita `add`, `sub`, `neg`, `eq`, `gt`,
`lt`, `and`, `or` e `not`, verifica resultado final e valida a sintaxe
das C-instructions produzidas.

A CLI Linux também traduziu um VM mínimo com as nove operações.
Verificação de gramática sobre 81 C-instructions: PASS; `M=D+M` presente
e `M+D` ausente. Este verificador e o emulador interno não equivalem ao
assembler oficial.

### 28.5. Regressão POSIX do AssemblyPublisher

O código do AssemblyPublisher permaneceu byte a byte sem alteração em
relação à v2.1. Os harnesses POSIX de fault injection fornecidos com a
reavaliação independente v2.1 foram recompilados contra o
`assemblypublisher.cpp` da cópia v2.2. Os cenários executados pelo
Desenvolvedor cobriram EACCES na primeira movimentação, ENOSPC na
publicação, falha de rollback, colisões de backup, disputa por destino,
ENOSYS/EOPNOTSUPP/EINVAL, falhas write/fsync/close e EINTR. Os
resultados observados foram compatíveis com falha segura, preservação
dos arquivos concorrentes/originais e limpeza de temporário, conforme
detalhado no relatório v2.2.

Esses resultados são testes do Desenvolvedor com harnesses fornecidos
pelo Testador; não são uma nova avaliação independente.

### 28.6. Entrega

-   Pacote:
    `JackCompiler_AssemblyPublisher_v2.2_HackAssembly_fix_candidate.zip`
-   SHA-256:
    `d46616fc0b1c1d7c5b16a6caf2fc3c57f500583c092d05de59dd2f7cbe8336a9`
-   Relatório:
    `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_2.md`
-   SHA-256 do relatório:
    `aeef9135fb639cfd37b4f9e49fbc2ecb5fd9c8e92485768ad1c7dc25725027f7`
-   ZIP íntegro: 151 entradas, `testzip()` sem erro.

### 28.7. Pendências e estado

  ----------------------------------------------------------------------
  Validação                           Estado da v2.2
  ----------------------------------- ----------------------------------
  Build Linux                         PASS --- Desenvolvedor

  CTest Linux                         PASS --- 5/5

  Operações aritméticas/lógicas no    PASS
  teste funcional interno

  Regressão POSIX AssemblyPublisher   PASS nos cenários executados pelo
                                      Desenvolvedor

  Build Windows/MinGW                 Não executado nesta sessão

  CTest Windows, incluindo            Não executado nesta sessão
  `assemblypublisher_windows_tests`

  Tradução operacional dos cinco      Não executada
  Project 07 no Windows

  Aceitação dos cinco `.asm` pelo     Não executada
  assembler/CPU Emulator oficial

  Execução dos `.tst` oficiais e      Não executada
  comparação `.cmp`
  ----------------------------------------------------------------------

Os cinco arquivos `.vm` de Project 07, seus `.tst` e `.cmp` não estavam
presentes em `source(8).zip` nem no pacote v2.1 recebido. Não foram
reconstruídos. O ambiente de execução desta sessão não possui
MinGW/Windows nem o CPU Emulator oficial. As evidências Windows da v2.1
não foram promovidas para v2.2.

**Estado:** v2.2 candidata com validação parcial; causa raiz corrigida e
testes Linux favoráveis. Não declarar atividade integralmente concluída
nem aprovação multiplataforma até cumprir as pendências do
encaminhamento e nova avaliação independente.

Nenhuma operação Git (commit, tag, release ou push) foi realizada. O
encerramento formal do Incremento 06 permanece inalterado.

------------------------------------------------------------------------

## 29. Registro de mudanças --- atualização v2.2 candidata (29/11/2026)

-   Acrescentada a seção 28 com a causa raiz de `M=M+D`, correção no
    `AssemblyCodeWriter`, testes de regressão, evidências Linux, reteste
    POSIX, hashes da entrega e pendências Windows/Project 07.
-   Preservados integralmente os registros anteriores, inclusive o
    histórico da v2.1 e o encerramento do Incremento 06.
-   Nenhuma operação Git foi realizada.

## 30. Correção das computações lógicas Hack --- v2.3 candidata (29/11/2026)

### 30.1. Origem

A avaliação independente da v2.2
(`relatorio_avaliacao_independente_assemblypublisher_v2_2_2026-11-29`)
identificou no Assembly traduzido para `StackTest` as computações
`M=M&D` e `M=M|D`. O Testador registrou que a tabela canônica Hack
define `D&M` e `D|M`, mas não pôde executar o assembler/CPU Emulator
oficial para declarar rejeição em runtime.

Após confronto da sintaxe `comp` com a tabela canônica Hack, foi
estabelecido que as formas emitidas pelo tradutor deveriam ser `M=D&M` e
`M=D|M`. A ordem dos operandos no mnemônico textual não foi tratada como
livre, embora as operações lógicas sejam comutativas matematicamente.

### 30.2. Alterações implementadas

A correção foi aplicada sobre a cópia de trabalho correspondente à v2.2
candidata, preservando a correção `add` (`M=D+M`) e sem alterar o
AssemblyPublisher.

Arquivos alterados em relação à v2.2:

1.  `core/src/vmtranslator/assemblycodewriter.cpp` ---
    `ArithmeticOperation::And` passa a emitir `M=D&M`;
    `ArithmeticOperation::Or` passa a emitir `M=D|M`.
2.  `tests/vmtranslator_tests.cpp` --- exige as formas canônicas e
    verifica a ausência de `M=M&D` e `M=M|D`.
3.  `tests/vmtranslator_functional_tests.py` --- remove `M&D` e `M|D` da
    gramática/tabela funcional aceita; mantém `D&M` e `D|M`.
4.  `tests/vmtranslator_cli_integration.cmake` --- o arquivo VM de
    integração exercita `add`, `and` e `or`; a integração exige `M=D+M`,
    `M=D&M`, `M=D|M` e rejeita as formas não canônicas correspondentes.
5.  `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_3.md`
    --- relatório técnico desta correção.

Nenhum outro arquivo de produção foi alterado. A correção `add` da v2.2
foi preservada byte a byte no respectivo trecho; o AssemblyPublisher
permanece inalterado.

### 30.3. Validação executada pelo Desenvolvedor --- Linux

Ambiente: Linux x86_64, GCC/G++ 14.2.0 Debian, CMake 3.31.6 e Python
3.13.5. O pacote v2.3 foi extraído em diretório temporário e configurado
em uma árvore de build nova, com `BUILD_GUI=OFF`,
`BUILD_VMTRANSLATOR_TESTS=ON` e
`BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.

Comandos executados após extrair o pacote:

``` bash
cmake -S . -B build-clean \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build-clean -j2
ctest --test-dir build-clean --output-on-failure
```

Resultados:

-   Configuração CMake limpa: PASS.
-   Build completo limpo: PASS.
-   CTest: **5/5 PASS** (`comparadorxml_regression_tests`,
    `vmtranslator_tests`, `vmtranslator_functional_tests`,
    `vmtranslator_cli_integration`, `assemblypublisher_tests`).
-   Tempo total CTest: 0,78 segundo.
-   Teste operacional manual da CLI: `jack_cli --translate LogicOps.vm`
    retornou código 0 e publicou `.asm`.
-   Inspeção da saída manual: `M=D+M`, `M=D&M` e `M=D|M` presentes;
    `M=M&D` e `M=M|D` ausentes.

O teste manual utilizou uma entrada VM mínima com `add`, `and` e `or`.
Não equivale ao assembler oficial ou à execução do Project 07.

### 30.4. Rastreabilidade do pacote

Base imediata:
`JackCompiler_AssemblyPublisher_v2.2_HackAssembly_fix_candidate.zip`,
SHA-256:

`d46616fc0b1c1d7c5b16a6caf2fc3c57f500583c092d05de59dd2f7cbe8336a9`

Pacote candidato v2.3:

-   Arquivo:
    `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate.zip`
-   SHA-256:
    `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`
-   Entradas ZIP: 152.
-   Integridade: `ZipFile.testzip()` sem erro.

Relatório:

-   Arquivo: `relatorio_correcao_geracao_assembly_hack_v2_3.md`
-   SHA-256:
    `b9f4acd8327acdcfe798de953541ccfc2fedbe58b4512a0a9aafa2d02d8504a5`

Comparação automatizada v2.2 × v2.3:

-   Arquivos removidos: nenhum.
-   Arquivos adicionados: somente o relatório v2.3.
-   Arquivos alterados: exatamente os quatro arquivos de código/teste
    listados na seção 30.2.
-   `AssemblyPublisher` não foi alterado.

### 30.5. Pendências e estado

  ---------------------------------------------------------------------
  Validação                          Estado v2.3
  ---------------------------------- ----------------------------------
  Build Linux                        PASS --- Desenvolvedor

  CTest Linux                        PASS --- 5/5 --- Desenvolvedor

  Testes unitários/funcionais        PASS --- Desenvolvedor
  internos de `and` e `or`

  Integração CLI                     PASS --- Desenvolvedor

  Tradução manual CLI de `add`,      PASS --- Desenvolvedor
  `and`, `or`

  Build e CTest Windows/MinGW        NÃO EXECUTADOS nesta sessão

  Assembler oficial Nand2Tetris      NÃO EXECUTADO nesta sessão

  CPU Emulator oficial e             NÃO EXECUTADOS nesta sessão
  `.tst`/`.cmp` Project 07

  Avaliação independente v2.3        PENDENTE
  ---------------------------------------------------------------------

**Estado:** v2.3 candidata à avaliação independente, com correção lógica
implementada e validação Linux favorável. Não declarar homologação
integral nem aprovação oficial dos programas Project 07.

Nenhuma operação Git (commit, tag, release ou push) foi realizada. O
encerramento formal do Incremento 06 permanece inalterado.

## 31. Registro de mudanças --- atualização v2.3 candidata (29/11/2026)

-   Acrescentada a seção 30 com a correção de `and`/`or`, arquivos
    alterados, testes Linux, tradução operacional da CLI, hashes,
    comparação do pacote e pendências.
-   Preservadas integralmente as seções anteriores, inclusive o
    histórico da v2.2 e suas evidências independentes.
-   Nenhuma operação Git foi realizada.

------------------------------------------------------------------------

## 32. Avaliação independente da v2.3 --- correções Hack confirmadas e parecer global inconclusivo (29/11/2026)

### 32.1. Papel deste registro e documentos de referência

Esta seção registra, sob a perspectiva do **Desenvolvedor**, a conclusão
da implementação v2.3 e a análise do parecer independente. Não substitui
nem reescreve o Handoff do Testador.

Documentos recebidos e examinados:

-   Relatório independente:
    `relatorio_avaliacao_independente_assemblypublisher_v2_3_2026-11-29.md`.
-   Handoff do Testador:
    `handoff_testador_jackcompiler_atualizado_2026-11-29_assemblypublisher_v2_3.md`.

O relatório independente identifica o pacote avaliado:

-   Pacote:
    `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`.
-   SHA-256:
    `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.
-   Base declarada: `source(8).zip`.
-   SHA-256 da base:
    `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.
-   Relatório técnico do Desenvolvedor v2.3:
    `relatorio_correcao_geracao_assembly_hack_v2_3.md`, SHA-256
    `b9f4acd8327acdcfe798de953541ccfc2fedbe58b4512a0a9aafa2d02d8504a5`.
-   Handoff do Desenvolvedor encaminhado antes da avaliação independente:
    SHA-256
    `8ffe905dac60fe46d4e5a0a0662b1ef16ee978e27d526540c30291a5d5b244b1`.

O parecer formal do Testador é **INCONCLUSIVO**. O Desenvolvedor
concorda com essa classificação para o pacote como um todo. Essa
concordância não representa reprovação das correções de geração Hack:
elas foram confirmadas nos cenários avaliados. A inconclusão decorre das
pendências de homologação do `AssemblyPublisher` e de validação
independente Windows, detalhadas adiante.

### 32.2. Rastreabilidade e escopo confirmado da v2.3

A comparação direta v2.2 × v2.3 realizada pelo Testador confirmou:

-   v2.2: 151 arquivos regulares;
-   v2.3: 152 entradas;
-   nenhum arquivo removido;
-   um relatório técnico adicionado;
-   exatamente quatro arquivos de código/teste modificados:
    1.  `core/src/vmtranslator/assemblycodewriter.cpp`;
    2.  `tests/vmtranslator_cli_integration.cmake`;
    3.  `tests/vmtranslator_functional_tests.py`;
    4.  `tests/vmtranslator_tests.cpp`.

Na divisão de responsabilidades, o `VMTranslator` coordena a tradução,
enquanto o `AssemblyCodeWriter` emite as instruções Assembly Hack. A
alteração de produção da v2.3 ficou restrita ao gerador em
`assemblycodewriter.cpp`; o código de produção do `VMTranslator` não foi
alterado nessa comparação. O `AssemblyPublisher` tem responsabilidade
distinta: publicar/substituir o arquivo de destino, e seus dois arquivos
de produção permaneceram idênticos entre v2.2 e v2.3.

As alterações funcionais confirmadas foram:

  -----------------------------------------------------------------------
  Operação VM             Instrução não canônica  Instrução emitida na
                          anterior                v2.3
  ----------------------- ----------------------- -----------------------
  `add`                   `M=M+D`                 `M=D+M`

  `and`                   `M=M&D`                 `M=D&M`

  `or`                    `M=M|D`                 `M=D|M`
  -----------------------------------------------------------------------

A correção de `add`, introduzida na v2.2, foi preservada. Os testes
unitários, funcionais e de integração da v2.3 exigem as formas canônicas
e rejeitam as formas anteriores.

O Testador confirmou também que os arquivos de produção do
`AssemblyPublisher` são idênticos entre v2.2 e v2.3:

-   `cli/include/jack/cli/assemblypublisher.h` — SHA-256
    `c87ba0d897404d47f43e184346900553d9e821fd96072cae1a7f5a3a901d0075`;
-   `cli/src/assemblypublisher.cpp` — SHA-256
    `3d45969e3ece219d4753efc056051f55de2036abdf1a66e0be5d15411937406f`.

Assim, a v2.3 não introduziu alteração de produção no
`AssemblyPublisher`. Essa identidade delimita o escopo da mudança, mas
não substitui a execução das validações de plataforma que continuam
pendentes.

### 32.3. Validação Linux independente

O Testador executou a avaliação em Debian GNU/Linux 13 (trixie), x86_64,
kernel 6.18.57, GCC/G++ 14.2.0, CMake 3.31.6 e Python 3.13.5.

Resultados registrados no relatório independente:

-   configuração CMake limpa: PASS;
-   build completo: PASS;
-   CTest: **5/5 PASS**:
    -   `comparadorxml_regression_tests`;
    -   `vmtranslator_tests`;
    -   `vmtranslator_functional_tests`;
    -   `vmtranslator_cli_integration`;
    -   `assemblypublisher_tests`;
-   `jack_cli --help`: PASS;
-   tradução manual de entrada VM com `add`, `and` e `or`: PASS;
-   inspeção da saída: `M=D+M`, `M=D&M` e `M=D|M` presentes; `M=M+D`,
    `M=M&D` e `M=M|D` ausentes.

Esses resultados foram executados independentemente pelo Testador e
confirmam a compilação e a suíte Linux da v2.3 nos alvos descritos.

### 32.4. Project 07 --- tradução Windows e execução na IDE online oficial

O relatório registra que o responsável executou a CLI v2.3 no Windows e
traduziu os cinco programas oficiais do Project 07:

-   SimpleAdd;
-   StackTest;
-   BasicTest;
-   PointerTest;
-   StaticTest.

Os cinco comandos de tradução retornaram código 0 e produziram os
respectivos arquivos `.asm`. O Testador analisou os registros, hashes e
capturas fornecidos pelo responsável.

Em seguida, os arquivos `.asm` foram carregados na IDE online oficial
Nand2Tetris, no ambiente CPU Emulator. Foram utilizados os scripts
`.tst` específicos de cada projeto. As Diff Tables observadas
coincidiram com os respectivos arquivos `.cmp` oficiais:

  Projeto       Script oficial      Resultado
  ------------- ------------------- -----------
  SimpleAdd     `SimpleAdd.tst`     PASS
  StackTest     `StackTest.tst`     PASS
  BasicTest     `BasicTest.tst`     PASS
  PointerTest   `PointerTest.tst`   PASS
  StaticTest    `StaticTest.tst`    PASS

**Resultado funcional Project 07: 5/5 PASS.**

Esta evidência confirma que, nos cinco programas e scripts examinados, a
CLI Windows produziu Assembly aceito pela IDE online oficial e os
programas apresentaram os resultados esperados. A execução e as capturas
foram fornecidas pelo responsável e analisadas pelo Testador; não foram
uma sessão automatizada controlada diretamente pelo Testador.

Não foi utilizada ferramenta local independente Assembler/CPUEmulator.
Portanto, o handoff registra precisamente a validação pela IDE online
oficial, sem afirmar que um executável local do assembler foi utilizado.

### 32.5. Evidência de build Windows fornecida pelo responsável

Na validação Windows realizada pelo responsável nesta etapa, a
configuração CMake selecionou explicitamente MinGW Qt GCC 13.1.0. O
build completo dos alvos `jack_core` e `jack_cli` foi concluído com
sucesso, e a CLI iniciou e apresentou seu menu.

A execução CTest daquela configuração retornou `No tests were found`. A
causa identificada no CMake e registrada pelo Testador é que
`BUILD_VMTRANSLATOR_TESTS` possui padrão `OFF`; a opção não havia sido
habilitada naquela configuração. Consequentemente, esse resultado não é
aprovação nem reprovação de testes Windows.

A configuração Windows com a opção de testes habilitada, o registro e a
execução da suíte completa não foram realizados independentemente pelo
Testador. O relatório v2.3 também não declara um CTest Windows executado
pelo responsável como parte da validação funcional Project 07. Não
promover o build/CTest Windows de versões anteriores para esta
candidata.

### 32.6. AssemblyPublisher --- situação e riscos preservados

O `AssemblyPublisher` não sofreu alteração de produção entre v2.2 e
v2.3. Na v2.3, o teste `assemblypublisher_tests` passou como parte do
CTest Linux independente 5/5.

Entretanto, o relatório independente registra expressamente que:

-   os testes dinâmicos extensos de concorrência, falhas EACCES/ENOSPC,
    rollback, reserva de backup, `renameat2`, `write`, `fsync`, `close`
    e EINTR executados na v2.1 não foram repetidos na v2.3;
-   a regressão dinâmica Windows/MinGW do `AssemblyPublisher` não foi
    executada;
-   build/CTest Windows/MinGW independentes pelo Testador não foram
    executados.

Não atribuir automaticamente à v2.3 os resultados dinâmicos históricos
da v2.1. A identidade dos arquivos de produção demonstra que o código
não mudou entre essas versões, mas o parecer independente delimitou
expressamente sua evidência àquilo que foi executado na candidata
avaliada.

Permanecem os riscos residuais históricos:

1.  agente com permissão no diretório pode substituir o pathname
    temporário após o fechamento e antes da publicação, dentro do modelo
    de ameaça de diretório não controlado;
2.  não há `fsync()` explícito do diretório pai após rename, portanto
    não se promete durabilidade da entrada de diretório diante de queda
    de energia;
3.  a conclusão não deve ser generalizada para plataformas POSIX não
    Linux sem validação específica, incluindo macOS e BSD.

### 32.7. Parecer do Desenvolvedor

**Concordância com o parecer INCONCLUSIVO do Testador para a v2.3 como
pacote completo.**

A análise do Desenvolvedor é:

-   **Correção de `add`, `and` e `or`: tecnicamente confirmada nos
    cenários avaliados.** As formas canônicas são emitidas, as formas
    anteriores são rejeitadas pelos testes pertinentes e os cinco
    programas do Project 07 passaram pela tradução e execução funcional
    reportadas.
-   **VMTranslator / Project 07: validação funcional favorável, limitada
    aos cinco programas oficiais examinados.** Não equivale a uma prova
    de correção de todos os comandos VM ou de todos os programas
    possíveis.
-   **Build e CTest Linux: aprovados independentemente pelo Testador.**
-   **Build Windows: há build bem-sucedido pelo responsável com GCC
    13.1.0, mas o CTest da configuração inicial não registrou testes
    porque a opção de habilitação não foi ligada.** A validação Windows
    independente permanece pendente.
-   **AssemblyPublisher: sem alteração de produção na v2.3, mas a
    regressão dinâmica específica da candidata e a validação nativa
    Windows permanecem pendentes.**

Não identifico, com base nesses documentos, um defeito novo de produção
na correção Hack que justifique reabrir sua implementação. A pendência é
de validação e homologação do pacote completo, não uma reprovação da
correção de mnemônicos.

Por isso, a v2.3 deve permanecer identificada como **candidata com
correções Hack funcionalmente validadas nos cenários examinados, mas com
parecer global INCONCLUSIVO**. Não declarar homologação integral
multiplataforma, encerramento global da frente `AssemblyPublisher` ou
autorização para release.

### 32.8. Próximas ações técnicas recomendadas

Para resolver as pendências que sustentam o parecer inconclusivo:

1.  Realizar configuração Windows limpa com MinGW GCC 13.1.0 e
    `BUILD_VMTRANSLATOR_TESTS=ON`, além de
    `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
2.  Confirmar com `ctest -N` que os testes esperados estão registrados,
    incluindo `assemblypublisher_windows_tests`.
3.  Executar build completo e CTest no Windows, registrando logs e
    proveniência.
4.  Executar a regressão dinâmica nativa Windows do `AssemblyPublisher`,
    cobrindo publicação normal, destino existente, concorrência, falhas
    e recuperação/rollback conforme o plano de testes aplicável.
5.  Reavaliar se a evidência dinâmica POSIX existente pode ser
    formalmente vinculada à v2.3 por identidade criptográfica dos
    arquivos de produção, ou repetir os harnesses contra a árvore
    extraída da v2.3. A decisão sobre suficiência dessa evidência
    pertence ao processo de validação independente.

Essas ações não exigem, neste momento, alteração de código de produção.
Se os testes revelarem defeito reproduzível, o Testador deverá registrar
a evidência e encaminhá-la ao Desenvolvedor para análise e correção
dentro de escopo autorizado.

### 32.9. Estado consolidado da v2.3

  ---------------------------------------------------------------------
  Dimensão                           Estado
  ---------------------------------- ----------------------------------
  Implementação `add` / `and` / `or` Concluída

  Rastreabilidade direta v2.2 × v2.3 Confirmada pelo Testador

  Build Linux independente           PASS

  CTest Linux independente           5/5 PASS

  Tradução dos cinco Project 07 no   5/5 PASS, executada pelo
  Windows                            responsável e evidenciada

  Execução dos cinco `.tst` na IDE   5/5 PASS, evidenciada pelo
  online oficial                     responsável

  Comparação com os cinco `.cmp`     5/5 PASS

  Build Windows pelo responsável     PASS, GCC 13.1.0

  CTest da configuração Windows      Nenhum teste registrado; não é
  apresentada pelo responsável       resultado PASS/FAIL

  Build/CTest Windows independente   Pendente
  pelo Testador

  Regressão dinâmica Windows do      Pendente
  AssemblyPublisher

  Repetição dos testes dinâmicos     Não executada pelo Testador
  extensos do AssemblyPublisher na
  v2.3

  Parecer independente geral         INCONCLUSIVO

  Parecer do Desenvolvedor           Concorda com INCONCLUSIVO para o
                                     pacote completo

  Defeito novo de produção na        Nenhum
  correção Hack identificado pelo
  relatório

  Homologação integral / release     Não declarada
  ---------------------------------------------------------------------

Nenhuma operação Git foi realizada. Não houve commit, tag, release ou
push nesta atualização documental.

------------------------------------------------------------------------

## 33. Registro de mudanças --- avaliação independente v2.3 (29/11/2026)

-   Incorporado o resultado da avaliação independente da v2.3, mantendo
    o parecer do Testador **INCONCLUSIVO** para o pacote completo.
-   Registradas a confirmação das correções `add`, `and` e `or`, a
    comparação v2.2 × v2.3 e a identidade dos arquivos de produção do
    `AssemblyPublisher`.
-   Registrados build e CTest Linux independentes 5/5.
-   Registrada a tradução dos cinco programas Project 07 no Windows e a
    execução dos respectivos scripts `.tst` na IDE online oficial, com
    resultados coincidentes com os `.cmp`, preservando a proveniência
    das evidências fornecidas pelo responsável.
-   Registrado separadamente o build Windows GCC 13.1.0 do responsável e
    o fato de que a configuração CTest então usada não registrou testes.
-   Mantidas como pendências a validação independente Windows e a
    regressão dinâmica nativa Windows do `AssemblyPublisher`.
-   Preservados os riscos residuais POSIX e a distinção entre correção
    funcional Hack validada e homologação global do pacote.
-   Manifestada concordância do Desenvolvedor com o parecer
    INCONCLUSIVO, sem identificar necessidade atual de nova alteração de
    produção na correção Hack.
-   Revisado o resumo inicial para refletir a validação Windows/MinGW
    v2.1 6/6 executada pelo responsável, sem transferir esse resultado
    para a v2.3.
-   Explicitadas as responsabilidades de `VMTranslator`,
    `AssemblyCodeWriter` e `AssemblyPublisher`, preservando a distinção
    entre geração de Assembly Hack e publicação do arquivo.
-   Registrados na seção 32.1 os hashes do relatório v2.3 e do handoff
    anterior à avaliação independente.
-   Esclarecido que a tabela de estado da seção 25.7 é histórica e foi
    atualizada pela evidência posterior da seção 27.
-   Corrigidos espaços finais excedentes sem alterar o conteúdo das
    tabelas, listas ou resultados técnicos.
-   Nenhuma operação Git foi realizada.
