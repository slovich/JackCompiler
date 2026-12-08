# Handoff --- Analista

**Projeto:** JackCompiler\
**Repositório informado:** `slovich/JackCompiler`\
**Papel:** análise técnica, requisitos, especificações, critérios de
aceitação e delimitação de escopo.\
**Atualização:** 08/12/2026 (revisão complementar após homologação de B e C)\\
**Fase mais recente incorporada:** Assembler Hack — Incrementos A, B e C implementados; B e C formalmente homologados pelo responsável em 08/12/2026. A permanece com parecer independente **INCONCLUSIVO para homologação integral**, sem homologação isolada registrada. O parecer do Testador para C é **APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA** (`OBS-C-002-TOCTOU`), aceita pelo responsável na homologação. A seção 21 registra a atualização posterior e prevalece sobre a fotografia histórica da seção 20. Permanecem válidos os registros anteriores da VMTranslator, inclusive o encerramento formal do Incremento 06 e a frente posterior AssemblyPublisher/v2.3 (seções 14, 16 e 17).

> Este handoff registra o contexto conhecido a partir dos documentos e
> comunicações disponíveis. Não substitui a conferência do checkout
> atual, do Git, dos testes ou da documentação oficial do repositório.

## 1. Papel e limites do Analista

Atuar na análise e especificação do JackCompiler: requisitos, regras da
linguagem, comportamento esperado, critérios de aceitação, ambiguidades
e delimitação de escopo.

O Analista não deve:

-   implementar ou alterar código;
-   alterar documentação oficial sem autorização;
-   tratar propostas como decisões aprovadas;
-   presumir funcionalidades ou comportamentos não documentados ou não
    verificados;
-   confundir a existência de `SymbolTable`, `VMWriter` ou
    `VMCodeGenerator` com uma etapa completa de análise semântica;
-   confundir aprovação técnica de uma fase com autorização para iniciar
    a fase seguinte;
-   declarar publicação sem confirmação separada de commit, tag, release
    e push.

Deve distinguir explicitamente:

-   decisões aprovadas pelo responsável;
-   implementação comunicada pelo Desenvolvedor;
-   validações e pareceres emitidos pelo Testador;
-   testes executados pelo responsável;
-   verificações realizadas diretamente pelo Analista.

## 2. Primeiro passo antes de uma nova atividade

Antes de qualquer atividade dependente do histórico ou de decisões
anteriores:

1.  Consultar este handoff e os handoffs atualizados do Desenvolvedor e
    do Testador.
2.  Consultar as conversas e os documentos de contexto do projeto
    pertinentes à atividade.
3.  Confirmar o estado do repositório/checkout quando a análise depender
    da implementação vigente.
4.  Usar inicialmente `docs/tecnico/linguagem-jack.md`,
    `docs/tecnico/arquitetura.md` e `docs/tecnico/testes.md`,
    confrontando afirmações relevantes com código e testes quando
    necessário.
5.  Se faltarem informações, consultar o Arquiteto de Documentação ou
    solicitar o documento de estado atualizado.

Não presumir que pacotes, branches, commits ou resultados históricos
representam o checkout atual.

## 3. Contexto arquitetural conhecido

-   `jack_core` é o núcleo C++17 compartilhado e independente de Qt.
-   `jack_cli` é independente de Qt.
-   A GUI Qt é uma camada distinta; não presumir que uma funcionalidade
    integrada à CLI também esteja integrada à GUI.
-   O fluxo Jack → VM é distinto do fluxo VM → Assembly Hack.
-   `VMWriter` participa da geração Jack → VM; não é o tradutor VM →
    Assembly.
-   A presença de `SymbolTable`, `VMWriter` e `VMCodeGenerator` não
    comprova, isoladamente, uma etapa completa de análise semântica.
-   A CLI mantém funcionalidades não interativas próprias, como
    `--compile`; o menu interativo é reservado aos analisadores e
    funcionalidades relacionadas conforme decisões anteriores.

Esses fatos são contexto arquitetural comunicado e devem ser
reconfirmados no checkout antes de orientar alterações.

## 4. Estado consolidado conhecido --- componentes anteriores

### 4.1. Geração Jack → VM

-   A geração VM foi reportada como implementada e integrada ao fluxo
    não interativo da CLI por meio do `VMCodeGenerator`.
-   `SymbolTable` e `VMWriter` possuem histórico de implementação e
    testes unitários isolados: 8/8 e 14/14, respectivamente, conforme
    resultados históricos fornecidos pelo responsável.
-   Esses resultados não equivalem a uma validação exaustiva da
    linguagem Jack nem comprovam uma etapa completa de análise
    semântica.
-   O fluxo Jack → VM deve ser preservado conforme DEC-VMT-01 durante a
    evolução do VMTranslator.

### 4.2. Comparador XML

Segundo os relatórios do Desenvolvedor e do Testador, o Comparador XML
foi implementado no `jack_core`, com integração à CLI e dependência
encapsulada `pugixml 1.16`.

Arquivos principais reportados:

-   `core/include/jack/xml/comparadorxml.h`
-   `core/src/xml/comparadorxml.cpp`

Comportamento e decisões reportados:

-   comparação de XML léxico (`<tokens>`) e sintático (`<class>`);
-   comparação estrutural, ordem dos elementos, atributos e conteúdo
    textual;
-   ignora whitespace estrutural entre elementos, preservando o texto
    terminal;
-   ignora comentários, declaração XML e instruções de processamento;
-   rejeita DTD efetivo e não resolve recursos externos;
-   exportações do compilador com sufixos `_lexico` e `_sintatico`;
-   interface final no menu: opção 10 --- Comparador Léxico; opção 11
    --- Comparador Sintático;
-   cada operação solicita os caminhos do XML de referência e do XML
    gerado.

Não fazem parte do escopo final, por decisão anterior, comando
`compare-xml`, comparação por diretórios, busca automática ou comparação
em lote.

O Testador encerrou a avaliação funcional em 28/11/2026 com parecer
favorável, dentro dos cenários testados. O handoff do Testador contém a
matriz, proveniência e limitações detalhadas.

### 4.3. Runtime da CLI Windows

Foi reportada a integração das opções `-static-libgcc` e
`-static-libstdc++` somente ao alvo `jack_cli`, em Windows com
compilador GNU. `libwinpthread-1.dll` permanece dependência externa a
distribuir. Confirmar CMake e pacote atuais antes de orientar uma
entrega.

## 5. VMTranslator --- Parte 1: estado técnico consolidado (29/11/2026)

### 5.1. Estado e conclusão

**APROVADA TECNICAMENTE**

A VMTranslator Parte 1 foi implementada e integrada, submetida à
avaliação independente e aprovada pelo Testador em 29/11/2026. O
encerramento técnico foi recomendado e está apto a ser formalizado
documentalmente.

A aprovação se limita ao escopo, checkout e evidências examinados. Não
equivale a garantia de ausência de defeitos fora dos cenários testados,
nem a confirmação de publicação no Git.

### 5.2. Escopo implementado

Conforme o handoff do Desenvolvedor, a Parte 1 contempla:

-   parser incremental de comandos VM;
-   tradução dos comandos aritméticos e lógicos previstos na
    especificação;
-   tradução de comandos de acesso à memória e segmentos previstos;
-   validação do nome-base usado pelo segmento `static`;
-   integração à CLI pelo comando `--translate`;
-   publicação segura do arquivo Assembly;
-   compatibilidade Windows, inclusive caminhos com espaços e Unicode.

Componentes implementados no `jack_core`, conforme o Desenvolvedor:

-   `VMParser`;
-   `AssemblyCodeWriter`;
-   `VMTranslator`.

A publicação é coordenada pela camada CLI/`AssemblyPublisher`. O core
permanece independente de Qt e de filesystem conforme os contratos
documentados pelo Desenvolvedor.

### 5.3. Decisões arquiteturais que permanecem obrigatórias

**DEC-VMT-01 --- preservação do fluxo Jack → VM:**

-   `--compile` continua atendendo Jack → VM;
-   `--translate` recebe exclusivamente arquivo(s) `.vm` ou diretório(s)
    de arquivos VM;
-   `--compile-asm` está fora do escopo;
-   não há comando combinado Jack → VM → Assembly;
-   VM → Assembly e Jack → VM são fluxos independentes;
-   não se deve exigir refatoração do `VMWriter`, mudança de suas
    interfaces ou reestruturação do fluxo Jack → VM;
-   o VMTranslator não deve introduzir regressões no compilador
    existente.

A Parte 2 não deve ser tratada como implementada. Comandos de fluxo de
controle, funções, chamadas, retornos e bootstrap permanecem fora da
Parte 1.

### 5.4. Especificação e adendo

A avaliação independente foi conduzida com base na especificação
revisada da VMTranslator Parte 1 e no Adendo Técnico PUB-01 a PUB-14,
ambos formalmente aprovados pelo responsável.

O Analista deve tratar esses documentos como referências normativas da
Parte 1. Não reinterpretar ou ampliar seus requisitos sem nova decisão
do responsável.

### 5.5. Resultados da avaliação --- resumo para o papel do Analista

Os resultados abaixo são consolidados a partir do handoff do Testador e
confrontados com o handoff do Desenvolvedor. O Analista registra o
estado e a proveniência, mas não reivindica ter executado esses testes.

  -----------------------------------------------------------------------
  Verificação                  Resultado consolidado Proveniência
  ---------------------- --------------------------- --------------------
  CTest Linux                               4/4 PASS Executado pelo
                                                     Testador

  CTest Windows                             5/5 PASS Executado pelo
                                                     responsável

  Build dos alvos                               PASS Executado pelo
  Windows                                            responsável

  PUB-01 a PUB-14               14/14 contemplados e Avaliação do
                                           aprovados Testador; mistura
                                                     integração, testes
                                                     complementares,
                                                     testes Win32 reais e
                                                     simulações

  Nand2Tetris Project 07               5/5 aprovados Testador traduziu;
                                                     responsável executou
                                                     os scripts no Hack
                                                     CPU Emulator online
                                                     e informou aprovação

  Compilação Project 11        6/6 diretórios; 11/11 Executado pelo
                                         arquivos VM Testador no checkout
                                                     de avaliação

  Equivalência              11/11 arquivos idênticos Executado pelo
  individual/diretório                   byte a byte Testador
  Project 11

  Regressão Jack → VM       Sem regressão atribuível Conclusão limitada
                           identificada nos cenários ao escopo testado
                                          examinados
  -----------------------------------------------------------------------

Projetos Project 07 aprovados:

-   `SimpleAdd`;
-   `StackTest`;
-   `BasicTest`;
-   `PointerTest`;
-   `StaticTest`.

### 5.6. Ressalvas que devem permanecer registradas

1.  **PUB-11:** comprova bloqueio real por handle incompatível com
    exclusão/substituição, mas não cobre todas as configurações
    possíveis de ACL e permissões NTFS.
2.  **PUB-13:** a mensagem de diagnóstico inclui referência ao
    temporário, mas a asserção do teste não verifica integralmente o
    caminho informado; o código informa esse caminho.
3.  **PUB-06 a PUB-09 e PUB-12 a PUB-13:** utilizam simulações
    controladas/injeção de falhas; não reproduzem falhas físicas do
    sistema operacional.
4.  **Project 11 / Square:** movimentação foi relatada como funcional;
    redimensionamento não funcionou. A mesma limitação foi reproduzida
    com o compilador oficial no emulador online, conforme relato do
    responsável. Não atribuir a limitação ao JackCompiler sem nova
    evidência.
5.  **Proveniência da execução online Project 11:** o Testador compilou
    localmente os 11 fontes Jack e confirmou arquivos VM não vazios e
    equivalência byte a byte entre compilação individual e por
    diretório. Entretanto, os arquivos VM usados pelo responsável na
    execução online foram descritos como copiados do ambiente online
    Nand2Tetris de referência. Portanto, não afirmar que a execução
    online, por si só, validou os 11 arquivos produzidos pelo checkout
    local.
6.  **Proveniência Project 07:** a tradução dos cinco projetos foi
    realizada pelo Testador; a execução dos scripts no Hack CPU Emulator
    online foi realizada pelo responsável e reportada ao Testador.
7.  **Limite geral:** aprovação restrita aos cenários e ambientes
    avaliados; não é prova exaustiva de correção.

Essas ressalvas delimitam a força das evidências e não foram
consideradas impeditivas pelo Testador.

### 5.7. Rastreabilidade e estado Git

-   Checkout de avaliação do Testador: `source(2).zip`.
-   SHA-256 registrado do pacote:
    `070581910c09b2d45b4a6a10f3c2c10b53c24ba2e865e940db189ca8858b22b5`.
-   O Testador conferiu byte a byte os 13 arquivos tocados pelos pacotes
    de incremento/correção em relação à composição esperada.
-   Complemento de publicação:
    `JackCompiler_Complemento_Testes_Publicacao_PUB04-05-09-10-11-12(1).zip`.
-   SHA-256 registrado do complemento:
    `33795829029a852b27ec784613fcd23ff1f3b74b271d0995313a4188c2ebb58f`.
-   Não há commit/hash Git confirmado para a versão avaliada.
-   Não há tag, release ou push confirmado para esta etapa.
-   O fluxo acordado prevê que o GitKeeper assuma ao final da etapa para
    realizar a correção e o envio ao repositório.

Não associar a aprovação a commit, tag, release ou binário posterior
ainda não identificado. Uma versão futura do repositório não é
automaticamente idêntica ao checkout avaliado.

### 5.8. Estado da Parte 1 e da Parte 2 — fotografia histórica

> A tabela abaixo preserva a fotografia documental desta atualização histórica. Seus estados relativos aos Incrementos 05 e 06 foram posteriormente superados pelas seções 13, 14 e 15; a atividade AssemblyPublisher / Assembly Hack é uma frente posterior independente, registrada nas seções 16 e 17.

  ---------------------------------------------------------------------
  Item                               Estado
  ---------------------------------- ----------------------------------
  Especificação Parte 1              Aprovada

  Adendo PUB-01 a PUB-14             Aprovado

  Implementação e avaliação da Parte Concluídas; parecer técnico
  1                                  favorável do Testador

  Operações Git de encerramento da   Não confirmadas neste handoff
  Parte 1

  Incrementos 01 a 03 da Parte 2     Concluídos/avaliados conforme
                                     registros anteriores, com
                                     ressalvas próprias

  Incremento 04 --- `call` e         Implementação concluída; parecer
  `return`                           independente **APROVADO COM
                                     RESSALVAS** para snapshot
                                     específico

  Continuidade após Incremento 04    Autorizada pelo responsável

  Incremento 05 --- Bootstrap        Concluído por decisão do responsável;
                                     parecer independente APROVADO COM
                                     RESSALVAS para snapshot identificado
                                     por SHA-256

  Incremento 06 --- integração       Especificação proposta nesta atualização;
  final, unidades, CLI, múltiplos    implementação não autorizada
  arquivos e publicação

  Commit, tag, release ou push dos   Não confirmados
  incrementos recentes
  ---------------------------------------------------------------------

O registro acima foi atualizado após manifestação posterior do responsável, que declarou o Incremento 05 concluído para fins de continuidade e solicitou a especificação do Incremento 06. A solicitação de especificação não equivale a autorização para implementar o Incremento 06 nem confirma publicação Git.

## 6. Separação de responsabilidades entre handoffs

Os três handoffs têm propósitos complementares e não devem competir como
documentos que tentam descrever tudo sob a mesma perspectiva:

-   **Analista (este documento):** requisitos, especificações, decisões,
    escopo, critérios de aceitação, distinção entre aprovação e
    autorização e contexto necessário à próxima análise.
-   **Desenvolvedor:** implementação efetiva, arquivos alterados,
    arquitetura concreta, decisões técnicas de implementação, correções,
    builds e comandos executados pelo Desenvolvedor/responsável, riscos
    técnicos e estado de entrega.
-   **Testador:** plano e execução de testes, casos, resultados,
    ambientes, evidências, proveniência, limitações de cobertura e
    parecer independente.

Este handoff resume resultados de validação apenas para preservar o
contexto decisório do Analista. A matriz detalhada PUB, os comandos de
reprodução e os casos de teste pertencem ao handoff do Testador. A
descrição detalhada de classes, arquivos e mecanismos de implementação
pertence ao handoff do Desenvolvedor.

## 7. Documentos de referência recebidos nesta atualização

-   `analista(5).md` --- versão anterior deste handoff, preservada como
    histórico.
-   `desenvolvedor(20261129-094438).md` --- handoff atualizado do
    Desenvolvedor, incluindo a implementação do Incremento 04, a
    correção DEF-INC04-01 e a reavaliação independente.
-   `testador(20261129-094438).md` --- handoff mais recente do Testador
    fornecido nesta atualização, incluindo a seção 16.8 e o parecer
    revisado do Incremento 04.
-   `prompt_atualizacao_analista_incremento04_2026-11-29(1).md` ---
    sugestão do Desenvolvedor para a atualização deste handoff;
    utilizada como orientação, sem substituir a análise do Analista.
-   `JackCompiler_VMTranslator_Incremento04_Especificacao_Operacional_Consolidada_v2.md`
    --- especificação aprovada do Incremento 04 e decisões DEC-INC04-01
    a DEC-INC04-06.
-   `VMTranslator.pdf` --- especificação técnica de referência,
    incluindo o protocolo de Bootstrap.
-   Especificação revisada da VMTranslator Parte 1 e Adendo Técnico
    PUB-01 a PUB-14 --- documentos aprovados pelo responsável.

**Nota de consistência:** o handoff do Desenvolvedor referencia o
relatório/handoff `testador(20261129-093550).md`. Para esta atualização
do Analista, foi considerado o arquivo mais recente fornecido nesta
conversa (`testador(20261129-094438).md`), especialmente sua seção 16.8,
confrontada com a seção 17.12 do handoff do Desenvolvedor. A diferença é
de versão documental de referência; não foi identificada divergência
substantiva entre os dois registros quanto ao parecer revisado e às
ressalvas aqui consolidadas.

## 8. Orientação para continuidade — registro histórico

> As orientações abaixo foram redigidas antes da conclusão dos Incrementos 05 e 06. Devem ser lidas como registro histórico e não como instruções vigentes: os estados posteriores estão nas seções 13 a 17. Em particular, não solicitar novamente autorização para os Incrementos 05/06 já encerrados, nem confundir a frente posterior v2.3 com um novo incremento aprovado.

Antes e durante as atividades da VMTranslator Parte 2:

1.  Consultar este handoff e as versões mais recentes dos handoffs do
    Desenvolvedor e do Testador.
2.  Confirmar o checkout efetivo, branch, commit e estado Git quando a
    análise depender da implementação vigente; os ZIPs avaliados do
    Incremento 04 não continham `.git`.
3.  Preservar DEC-VMT-01 e a separação entre Jack → VM e VM → Assembly.
4.  Para o Incremento 05, trabalhar exclusivamente sobre o escopo
    Bootstrap já previsto para essa etapa; não antecipar a integração
    final da CLI, tradução de unidades/diretórios e publicação
    reservadas ao Incremento 06.
5.  Utilizar a especificação técnica `VMTranslator.pdf` como referência
    disponível para o protocolo de bootstrap, confrontando-a com os
    contratos aprovados e com o estado efetivo da implementação.
6.  Não presumir a existência de uma especificação operacional autônoma
    do Incremento 05: ela não foi identificada entre os documentos
    examinados nesta atualização. Se o Desenvolvedor identificar lacuna
    ou conflito que afete o comportamento esperado, deverá solicitar
    esclarecimento antes de ampliar o escopo.
7.  Encaminhar a entrega do Incremento 05 ao Testador para avaliação
    independente, preservando a proveniência dos snapshots, builds e
    execuções.
8.  Não iniciar o Incremento 06 sem autorização expressa posterior.

**Estado de autorização:** o responsável autorizou expressamente o
início do desenvolvimento do Incremento 05. Esta autorização não decorre
do parecer do Testador; decorre da manifestação atual do responsável. O
Analista não implementa nem executa o incremento.

## 9. Entregas esperadas do Analista

-   análises e especificações com escopo, premissas e referências;
-   requisitos e regras identificados;
-   critérios de aceitação verificáveis;
-   casos-limite e ambiguidades;
-   decisões que dependem do responsável;
-   distinção entre fatos observados, decisões aprovadas e propostas;
-   handoff atualizado para o Arquiteto de Documentação.

------------------------------------------------------------------------

## Registro de mudanças --- 29/11/2026

-   Atualizado o contexto consolidado do Analista com a conclusão
    técnica da VMTranslator Parte 1.
-   Confrontados os handoffs do Desenvolvedor e do Testador para
    preservar a separação de papéis e evitar divergências de
    proveniência.
-   Registrados os resultados resumidos de CTest, PUB-01 a PUB-14,
    Project 07 e regressão Jack → VM.
-   Preservadas as ressalvas PUB-11, PUB-13, cenários simulados, Square
    e proveniência dos arquivos VM usados na execução online do Project
    11.
-   Registrada a ausência de commit/tag/release/push confirmado e a
    pendência de operações Git pelo GitKeeper.
-   Explicitado que a Parte 2 permanece não iniciada e depende de
    autorização expressa do responsável.
-   Nenhuma especificação ou implementação nova foi iniciada.

------------------------------------------------------------------------

## 10. VMTranslator --- Parte 2, Incremento 04: chamadas e retornos

### 10.1. Estado e decisão do responsável

O Incremento 04 --- `call` e `return` --- teve sua implementação
concluída e foi submetido à avaliação independente. O parecer revisado
do Testador é **APROVADO COM RESSALVAS**, restrito ao snapshot corrigido
e aos cenários examinados.

O responsável informou que a implementação e os testes do Incremento 04
foram concluídos e autorizou o início do desenvolvimento do Incremento
05. Para fins de continuidade do projeto, o Incremento 04 é tratado como
concluído no escopo entregue e avaliado, preservando-se integralmente o
parecer e suas ressalvas.

Essa autorização de continuidade é uma decisão do responsável; não
transforma o parecer do Testador em aprovação sem ressalvas nem amplia a
identidade do snapshot validado.

### 10.2. Requisitos e decisões operacionais aprovados

A especificação operacional consolidada v2 foi aprovada pelo
responsável, incluindo as seis decisões DEC-INC04-01 a DEC-INC04-06:

  ---------------------------------------------------------------------
  Decisão                            Regra aprovada
  ---------------------------------- ----------------------------------
  DEC-INC04-01                       `GLOBAL$ret.0` permanece
                                     absolutamente reservado. Uma
                                     chamada em contexto `GLOBAL` que
                                     candidate esse índice o consome
                                     sem atribuí-lo; a chamada utiliza
                                     o próximo índice. O programa não
                                     pode declarar ou materializar o
                                     símbolo reservado.

  DEC-INC04-02                       `nArgs` usa validação decimal
                                     estrita, no intervalo 0 a 32767,
                                     reaproveitando a validação
                                     existente no Parser, sem
                                     duplicação no Writer.

  DEC-INC04-03                       Chamadas a funções externas são
                                     permitidas; não se exige que o
                                     destino de `call` esteja declarado
                                     na unidade local.

  DEC-INC04-04                       `return` em contexto global é
                                     rejeitado antes da emissão. O
                                     contexto de função é reiniciado em
                                     `GLOBAL` a cada arquivo.

  DEC-INC04-05                       Cada endereço de retorno é
                                     planejado uma única vez na
                                     pré-análise, associado à
                                     ocorrência estática específica de
                                     `call` e reutilizado durante a
                                     emissão.

  DEC-INC04-06                       Colisões de símbolos de retorno
                                     gerados com funções, labels
                                     qualificados e símbolos `static`
                                     são detectadas antes da emissão;
                                     símbolos do programa não são
                                     renomeados silenciosamente.
  ---------------------------------------------------------------------

Os protocolos normativos de `call` e `return` permanecem os definidos na
especificação v2. Este handoff não os reespecifica nem propõe
otimizações ou alterações.

### 10.3. Implementação comunicada pelo Desenvolvedor

Segundo o handoff atualizado do Desenvolvedor:

-   `call f nArgs` e `return` foram implementados no caminho
    `VMTranslator::translateUnit()`;
-   a pré-análise planeja endereços de retorno por ocorrência estática,
    permite chamadas externas e verifica colisões;
-   a validação de `nArgs` foi reutilizada do Parser, sem alteração do
    Parser e sem validação paralela no Writer;
-   `return` preserva os valores auxiliares em R13/R14 e restaura o
    frame na ordem contratual;
-   a correção DEF-INC04-01 separou a existência de função corrente do
    texto usado como nome, permitindo a função válida `GLOBAL` sem
    confundi-la com o contexto global.

Arquivos reportados pelo Desenvolvedor:

**Incremento 04 original --- alterados** - `CMakeLists.txt` -
`core/include/jack/vmtranslator/assemblycodewriter.h` -
`core/src/vmtranslator/assemblycodewriter.cpp` -
`core/src/vmtranslator/vmtranslator.cpp` -
`tests/vmtranslator_tests.cpp`

**Incremento 04 original --- criados** -
`tests/vmtranslator_functional_driver.cpp` -
`tests/vmtranslator_functional_tests.py`

**Correção DEF-INC04-01 --- alterados adicionalmente** -
`core/src/vmtranslator/vmtranslator.cpp` -
`tests/vmtranslator_tests.cpp`

O inventário detalhado de implementação pertence ao handoff do
Desenvolvedor; a lista acima é mantida apenas para rastreabilidade do
contexto analítico.

### 10.4. Validação independente e proveniência

O Testador reavaliou o snapshot `source(4)(1).zip`, SHA-256:

`8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`

O hash difere do snapshot histórico `source(4).zip`
(`e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552`).
Não há comprovação de identidade integral entre os dois snapshots; o ZIP
reavaliado não continha `.git`.

Resumo do parecer e dos resultados:

  -----------------------------------------------------------------------
  Verificação             Resultado               Proveniência
  ----------------------- ----------------------- -----------------------
  Build dos cinco alvos   PASS                    Testador, Linux/GCC
                                                  14.2.0

  CTest                   5/5 PASS                Testador, execução
                                                  independente em Linux

  Regressão DEF-INC04-01  PASS                    Testador, suíte
                                                  independente

  INC04-FUNC-01           PASS                    Testador, emulador Hack
                                                  independente

  INC04-FUNC-02           PASS                    Testador, emulador Hack
                                                  independente

  CTest Windows           6/6 PASS                Informado pelo
                                                  responsável; sem
                                                  `LastTest.log` ou
                                                  transcrição integral na
                                                  reavaliação
  -----------------------------------------------------------------------

No cenário INC04-FUNC-01, as capturas C0--C5 verificaram diretamente
`ARG`, `LCL` e `SP` durante chamadas e retornos; os valores finais
`temp0..temp6` foram `23,1,1,1,1,1,1`.

No cenário INC04-FUNC-02, foram observados cinco frames simultâneos,
retornos em ordem LIFO, profundidade final zero e resultado 10.

Os cenários funcionais foram executados em emulador Hack independente
implementado pelo Testador, não no Hack CPU Emulator oficial.

O parecer anterior **REPROVADO**, emitido antes da correção
DEF-INC04-01, foi substituído pelo parecer revisado somente para o
snapshot corrigido identificado acima.

### 10.5. Ressalvas preservadas

1.  Divergência de hash entre `source(4).zip` e `source(4)(1).zip`, sem
    comprovação de identidade integral.
2.  CTest Windows 6/6 é relato do responsável; não foi acompanhado de
    log integral na reavaliação independente.
3.  Os cenários funcionais foram executados em emulador Hack
    independente, e não no Hack CPU Emulator oficial.

Não foram identificadas divergências substantivas entre os handoffs
atualizados do Desenvolvedor e do Testador quanto ao parecer revisado e
às suas três ressalvas. A referência do Desenvolvedor a uma versão
anterior do handoff do Testador não altera a avaliação: este registro
considera o arquivo mais recente fornecido nesta atualização.

### 10.6. Limites preservados após o Incremento 04

Permanecem fora do Incremento 04:

-   Bootstrap;
-   inicialização de `SP=256`;
-   chamada automática de `Sys.init`;
-   integração definitiva da CLI com `translateUnit()`;
-   ampliação de `translateFile()`;
-   tradução de diretórios como funcionalidade nova;
-   alterações no fluxo Jack → VM, `VMWriter`, `SymbolTable` ou
    `VMCodeGenerator`.

A integração final, a tradução de unidades/múltiplos arquivos, a CLI e a
publicação permanecem reservadas ao Incremento 06, conforme a divisão de
etapas registrada.

Nenhuma operação Git, commit, tag, release ou push foi confirmada nos
documentos examinados.

------------------------------------------------------------------------

## 11. VMTranslator --- Parte 2, Incremento 05: Bootstrap

> **Nota de atualização:** esta seção foi redigida antes da entrega e avaliação do Incremento 05. Seu registro de lacuna documental e de início autorizado é histórico e foi superado pela seção 13, que incorpora a especificação v1.1, a implementação comunicada, o parecer independente e a decisão posterior do responsável de considerar o incremento concluído.

### 11.1. Autorização

Em manifestação nesta conversa, o responsável considerou concluídos a
implementação e os testes do Incremento 04 e **autorizou expressamente o
início do desenvolvimento do Incremento 05 --- Bootstrap**.

Esta é uma autorização específica para iniciar o Incremento 05. Não é
autorização para o Incremento 06 nem para alterações fora do escopo do
Bootstrap.

### 11.2. Escopo registrado para o Incremento 05

A divisão de etapas aprovada anteriormente identifica:

-   **Incremento 05:** Bootstrap.
-   **Incremento 06:** tradução de unidades, integração final, CLI,
    múltiplos arquivos e publicação.

A especificação técnica `VMTranslator.pdf` descreve o protocolo de
Bootstrap como:

1.  inicializar `SP = 256`;
2.  executar uma chamada completa `call Sys.init 0`, e não um salto
    direto (`goto`);
3.  preservar o comportamento de chamada e frame definido para `call`.

A referência técnica indica, após a sequência de Bootstrap, os valores
`SP = 261`, `LCL = 261` e `ARG = 256`. Também registra que a geração do
Bootstrap está associada à entrada por diretório que contenha `Sys.vm`;
entradas de arquivo VM individual não recebem Bootstrap.

Esses pontos são registrados como baseline documental existente, não
como confirmação de implementação atual nem como ampliação autônoma de
requisitos.

### 11.3. Fronteira com o Incremento 06

O Incremento 05 não deve antecipar a integração final da CLI, a política
completa de processamento de diretórios/unidades, a publicação de
Assembly ou outras funções atribuídas ao Incremento 06.

A decisão operacional sobre como a seleção de entrada e a presença de
`Sys.vm` serão conectadas ao fluxo final deve respeitar a divisão de
responsabilidades entre os incrementos. Qualquer necessidade de
antecipar essa integração deverá ser submetida ao responsável, não
presumida pelo Desenvolvedor.

### 11.4. Lacuna documental identificada

Nos documentos examinados para esta atualização, a divisão de seis
incrementos e o protocolo básico de Bootstrap estão documentados na
solicitação anterior do Analista e em `VMTranslator.pdf`. Não foi
identificada uma especificação operacional autônoma do Incremento 05 com
matriz de testes e decisões individualizadas equivalente à especificação
v2 do Incremento 04.

O início do desenvolvimento está autorizado pelo responsável, mas essa
lacuna deve permanecer visível. O Desenvolvedor deverá confrontar a
implementação com o protocolo documentado e solicitar esclarecimento se
encontrar ambiguidade que afete o escopo, a condição de geração do
Bootstrap ou a fronteira com o Incremento 06. O Analista não presume
decisões adicionais nem cria requisitos novos neste handoff.

### 11.5. Restrições arquiteturais

Permanecem obrigatórias:

-   preservar DEC-VMT-01 e o fluxo Jack → VM;
-   manter `--compile` no fluxo Jack → VM;
-   não introduzir comando combinado Jack → VM → Assembly;
-   preservar os contratos aprovados dos Incrementos 01 a 04;
-   reutilizar o protocolo `call` aprovado para a chamada de `Sys.init`;
-   não declarar integração final da CLI ou publicação como parte do
    Incremento 05 sem decisão expressa.

------------------------------------------------------------------------

## 12. Registro de mudanças --- atualização de 29/11/2026

-   Atualizado o resumo inicial para refletir a conclusão do Incremento
    04 e a autorização expressa para iniciar o Incremento 05.
-   Atualizada a tabela de estado da VMTranslator Parte 2, distinguindo
    Incrementos 04, 05 e 06.
-   Substituída a orientação anterior que aguardava autorização da Parte
    2; a nova autorização é específica ao Incremento 05.
-   Incorporados ao contexto analítico os contratos e as seis decisões
    DEC-INC04-01 a DEC-INC04-06 aprovados para o Incremento 04.
-   Registrados, em nível resumido, a correção DEF-INC04-01, os arquivos
    reportados pelo Desenvolvedor e os resultados independentes do
    Testador.
-   Preservadas as três ressalvas do parecer revisado do Incremento 04 e
    a divergência de hash entre snapshots.
-   Registrada a distinção entre a autorização atual do responsável e o
    parecer independente do Testador.
-   Registrado o baseline documental de Bootstrap e a fronteira com o
    Incremento 06, sem criar especificação operacional nova.
-   Nenhuma implementação, alteração de código, operação Git, commit,
    tag, release ou push foi realizada pelo Analista.


---

## 13. VMTranslator --- Parte 2, Incrementos 05 e 06 (atualização de 29/11/2026)

### 13.1. Incremento 05 --- decisão de encerramento e proveniência

O responsável declarou o Incremento 05 --- Bootstrap concluído para fins de continuidade e solicitou a preparação das especificações do Incremento 06. Essa manifestação é a decisão de encerramento considerada neste handoff. Ela não altera o parecer independente nem transforma as ressalvas em aprovação sem ressalvas.

A especificação normativa aprovada foi **Especificação Operacional: Bootstrap, versão 1.1**. O Desenvolvedor comunicou a implementação do mecanismo interno por meio da infraestrutura já existente `VMTranslationOptions::bootstrap` e `VMTranslator::translateUnit()`, sem criar API paralela e sem integrar definitivamente a CLI.

Snapshot avaliado pelo Testador:

- Pacote: `source(5)_incremento05_bootstrap_impl(1).zip` (o handoff do Desenvolvedor referencia `source(5)_incremento05_bootstrap_impl.zip`).
- SHA-256 confirmado pelo Testador: `5d60816acc75928e13d4ec6d4ecaa326c008fe774a8f4487ef2b7992454f2e43`.
- O ZIP não contém metadados Git; a identidade da avaliação é pelo hash do pacote, não por commit, branch ou tag.

O Testador emitiu parecer **APROVADO COM RESSALVAS**, restrito a esse snapshot e aos cenários avaliados. Resultados registrados:

- Linux, GCC 14.2.0, CMake 3.31.6 e Python 3.13.5; build independente concluído.
- CTest independente: 5/5 PASS (`comparadorxml_regression_tests`, `vmtranslator_tests`, `vmtranslator_functional_tests`, `vmtranslator_cli_integration` e `assemblypublisher_tests`).
- BOOT-11 a BOOT-14: 4/4 PASS.
- Validação funcional do Assembly em emulador Hack independente: entrada de `Sys.init` com `SP=261`, `LCL=261`, `ARG=256`, preservação de `THIS`/`THAT` e retorno ao ponto esperado.
- Windows CTest 6/6 foi informado pelo responsável; não foi reproduzido independentemente pelo Testador.

Ressalvas que permanecem:

1. Build/CTest Windows 6/6 é evidência fornecida pelo responsável, não execução independente do Testador.
2. A validação funcional usou emulador Hack independente, não o Hack CPU Emulator oficial; a especificação admitia emulador equivalente.
3. A identidade do snapshot é vinculada ao hash do ZIP, pois não havia `.git`.
4. A repetição do Bootstrap foi exercitada diretamente no Writer; a opção pública booleana faz `translateUnit()` acionar o mecanismo uma vez por invocação.

Não foram identificados defeitos normativos reproduzidos no escopo avaliado. O parecer não certifica outros snapshots ou ambientes.

### 13.2. Contratos de Bootstrap incorporados ao contexto

Conforme a especificação v1.1 e os handoffs do Desenvolvedor e Testador:

- quando `VMTranslationOptions.bootstrap=true`, inicializar `SP=256`;
- emitir chamada completa equivalente a `call Sys.init 0`, reutilizando o protocolo `writeCall()` do Incremento 04;
- usar `GLOBAL$ret.0` exclusivamente como endereço de retorno do Bootstrap;
- impedir que o programa VM defina/materialize o símbolo reservado;
- chamadas ordinárias em contexto `GLOBAL` respeitam a reserva e utilizam `.1` ou o próximo índice aplicável;
- emitir o Bootstrap uma única vez por unidade;
- sem Bootstrap, não emitir prólogo, chamada automática de `Sys.init` nem definição de `GLOBAL$ret.0`.

A API confirmada no snapshot avaliado:

```cpp
struct VMTranslationOptions {
    bool bootstrap = false;
};

VMTranslationResult translateUnit(
    const std::vector<VMTranslationInput>& files,
    const VMTranslationOptions& options = {});
```

Esta confirmação é sobre o snapshot avaliado, não uma verificação do checkout atual.

### 13.3. Fronteira da etapa final

A divisão de trabalho estabelecida para a VMTranslator Parte 2 é:

- Incrementos 01–05: contexto/pré-análise, fluxo de controle, funções/locais, chamadas/retornos e Bootstrap.
- Incremento 06: integração final da tradução por unidade com a CLI, processamento de arquivos/diretórios e múltiplos arquivos, seleção automática do Bootstrap a partir da presença de `Sys.vm` em diretório, e publicação integrada do Assembly.

O Incremento 06 é o último incremento da divisão atual da VMTranslator Parte 2. Isso encerra essa etapa específica, não o projeto JackCompiler como um todo.

### 13.4. Baseline de comportamento já documentado para o Incremento 06

O handoff do Desenvolvedor da Parte 1 já registra a interface não interativa:

```text
jack_cli --translate <arquivo.vm|diretorio>
```

E os seguintes comportamentos de diretório:

- processar somente arquivos `.vm` diretamente no diretório informado;
- não realizar busca recursiva;
- ordenar alfabeticamente os arquivos;
- gerar um único arquivo `<diretorio>/<diretorio>.asm`;
- manter contadores globais de tradução entre os arquivos;
- preservar o nome-base de cada arquivo para a identificação do segmento `static`.

O baseline de Bootstrap descrito em `VMTranslator.pdf` e reiterado na avaliação do Incremento 05 é:

- diretório que contém `Sys.vm`: solicitar Bootstrap;
- entrada por arquivo VM individual: não solicitar Bootstrap;
- diretórios sem `Sys.vm`: não solicitar Bootstrap.

O Incremento 06 deverá conectar esses comportamentos ao `translateUnit()` sem alterar os contratos aprovados dos Incrementos 01–05. Os detalhes de saída para entrada por arquivo individual devem preservar o comportamento de publicação já existente na Parte 1; não há, neste handoff, evidência suficiente para redefinir esse caminho.

### 13.5. Limites e cautelas documentais

- A implementação definitiva da CLI com `translateUnit()` não foi realizada no Incremento 05.
- A seleção automática por `Sys.vm`, o processamento definitivo de unidades/diretórios/múltiplos arquivos e a publicação integrada permanecem para o Incremento 06.
- Não ampliar a sintaxe da CLI para aceitar listas arbitrárias de arquivos ou novos switches sem decisão do responsável; a interface documentada é um argumento `<arquivo.vm|diretorio>`.
- Não modificar `--compile`, `VMWriter`, `SymbolTable`, `VMCodeGenerator` ou o fluxo Jack → VM como parte desta etapa.
- Não confundir `translateFile()` com a tradução de uma unidade multi-arquivo; o contrato de pré-análise global dos Incrementos 01–05 deve ser preservado.
- Não declarar que o Incremento 06 foi iniciado ou autorizado. Nesta atualização foi solicitada a especificação; a implementação depende de aprovação da especificação e autorização expressa posterior.
- Não há commit, tag, release ou push confirmado para os snapshots dos Incrementos 04 e 05.

### 13.6. Referências documentais consideradas

- `desenvolvedor(20261129-105157).md`, seção 19 --- implementação e recomendação técnica do Incremento 05.
- `testador(20261129-105157).md`, seção 16.9 --- avaliação independente do Incremento 05.
- `Resumo_Implementacao_Incremento05_para_Analista(1).md` --- resumo técnico do Desenvolvedor.
- `JackCompiler_VMTranslator_Incremento04_Especificacao_Operacional_Consolidada_v2.md` --- contratos anteriores de `call`, `return`, pré-análise e símbolos.
- `VMTranslator.pdf` --- protocolo de Bootstrap e referência acadêmica.
- Handoff anterior do Analista, seções 1–12 --- contexto histórico preservado.

### 13.7. Registro de mudanças desta atualização

- Atualizado o resumo inicial e o estado da Parte 2 para registrar a conclusão do Incremento 05 por decisão do responsável.
- Incorporados o snapshot/hash, o parecer independente APROVADO COM RESSALVAS, os resultados Linux/Windows e as ressalvas do Testador.
- Registrados os contratos normativos e a API de Bootstrap confirmados no snapshot avaliado.
- Delimitado o Incremento 06 como etapa final da VMTranslator Parte 2, sem confundi-lo com o encerramento de todo o JackCompiler.
- Consolidado o baseline conhecido para CLI, diretórios, ordenação, nome de saída de diretório, `static` e seleção automática de Bootstrap.
- Registrado que esta atualização prepara a especificação do Incremento 06, mas não autoriza sua implementação.
- Nenhuma implementação, alteração de código ou operação Git foi realizada pelo Analista.


---

## 14. VMTranslator — Parte 2, Incremento 06: integração final da CLI (29/11/2026)

### 14.1. Referências confrontadas e limite deste registro

Esta atualização foi elaborada após confronto dos handoffs mais recentes recebidos:

- `desenvolvedor(20261129-122612).md`, especialmente seção 21;
- `testador(20261129-122612).md`, especialmente seção 16.10 e matriz CLI-06;
- `analista(7).md`, versão anterior deste handoff;
- Especificação Operacional do Incremento 06, revisão v1.2, SHA-256 `28154fd0febef1085ce81ab4c763803b07517871db37e13a7be87acaa5781715`.

O Analista registra requisitos, decisões, fronteiras de escopo, estado decisório e síntese de conformidade. A descrição detalhada dos arquivos e mecanismos de implementação permanece no handoff do Desenvolvedor; a matriz de testes, comandos, evidências e limitações de cobertura permanece no handoff do Testador.

Este documento não representa inspeção do checkout atual nem verificação independente de código, build, testes ou Git pelo Analista.

### 14.2. Escopo normativo do Incremento 06

A Especificação Operacional v1.2 define a integração da tradução por unidade com a CLI, sem alterar os contratos dos Incrementos 01 a 05.

Requisitos funcionais centrais:

- manter a interface `jack_cli --translate <arquivo.vm|diretorio>`;
- aceitar arquivo `.vm` individual ou diretório;
- para arquivo individual, traduzir uma unidade de um único arquivo, sem Bootstrap, inclusive quando o arquivo se chamar `Sys.vm`;
- para diretório, coletar somente arquivos regulares `.vm` minúsculos diretamente no nível superior, sem recursão, ordená-los deterministicamente e traduzi-los em uma única unidade;
- para diretório, ativar Bootstrap somente quando existir `Sys.vm` exato diretamente no nível superior;
- não ativar Bootstrap quando `Sys.vm` estiver ausente ou existir apenas em subdiretório;
- preservar pré-análise global, contexto GLOBAL reiniciado por arquivo, contadores globais da unidade, qualificação de labels, identificação de `static` pelo nome-base e demais contratos anteriores;
- publicar o Assembly por meio do mecanismo seguro já previsto, sem saída parcial em caso de falha;
- diretório sem arquivos `.vm`: retornar erro e não publicar nem alterar o destino;
- preservar `--compile` no fluxo Jack → VM e `--help`, sem criar comando combinado ou `--compile-asm`.

A decisão do responsável sobre `NestedCall` foi a Abordagem A: manter a regra geral. Como `NestedCall` é executado como diretório contendo `Sys.vm` no nível superior, recebe Bootstrap. O roteiro acadêmico também tolera execução sem Bootstrap porque prepara previamente o estado equivalente; isso não cria exceção à regra da CLI.

### 14.3. Implementação comunicada e identidade da avaliação

O Desenvolvedor registra que os Incrementos 01 a 06 foram implementados e recomenda o encerramento técnico do Incremento 06.

O snapshot avaliado pelo Testador foi:

- pacote: `source(7)_incremento06_cli_integracao(2).zip`;
- SHA-256: `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.

A identidade do parecer é limitada a esse snapshot. Não há, nos handoffs recebidos, commit Git, tag ou release associados a ele.

### 14.4. Estado de validação — síntese analítica

O Testador emitiu parecer **APROVADO COM RESSALVAS**, restrito ao snapshot e aos cenários examinados.

Resultados consolidados, preservando a proveniência:

| Frente | Resultado | Proveniência |
|---|---|---|
| Build/CTest Linux, 5/5 | PASS | Execução independente do Testador |
| CTest Windows, 6/6 | PASS | Execução do responsável, apresentada por transcrição |
| Matriz CLI-06-01 a CLI-06-17 | Aprovada | Avaliação do Testador; ressalva específica em CLI-06-15 |
| Project 08 | 6/6 PASS | Emulador Hack independente, com comparação aos `.cmp` oficiais |
| Regressão Project 07 | 5/5 PASS | Emulador Hack independente, com comparação aos `.cmp` oficiais |
| Caminhos com espaços e Unicode | PASS em Linux e Windows | Windows executado pelo responsável |
| Preservação de `--compile` e `--help` | PASS nos cenários examinados | Testes do snapshot |

O resultado funcional de Project 08 abrange BasicLoop, FibonacciSeries, SimpleFunction, NestedCall, FibonacciElement e StaticsTest. Não foi criada exceção específica para NestedCall.

### 14.5. Ressalvas que não podem ser apagadas na consolidação

1. **CLI-06-15 — falha de publicação integrada à CLI:** o cenário de fault injection integrado foi reproduzido pelo Testador em Linux. No Windows, os testes nativos do `AssemblyPublisher` passaram, mas o mesmo cenário integrado não foi repetido. Não afirmar que esse caso específico foi validado nas duas plataformas.
2. **Emulador Hack:** Project 07 e Project 08 foram executados em emulador independente, não no Hack CPU Emulator oficial. Os resultados foram comparados com os arquivos `.cmp` oficiais. A especificação admitia emulador equivalente.
3. **Proveniência Windows:** CTest 6/6 e o cenário Windows de caminho Unicode foram executados pelo responsável, não diretamente pelo Testador em Windows.
4. **Console Windows:** foi observada corrupção visual de caracteres acentuados na mensagem do console. A resolução do caminho Unicode e a publicação foram concluídas; o Testador classificou a ocorrência como observação de codificação do console, não falha funcional da tradução.
5. **Limite do parecer:** a aprovação não certifica alterações posteriores, outro checkout, commit ou binário que não tenha sido identificado como o mesmo snapshot.

A matriz detalhada, os casos individuais e os registros de execução são mantidos no handoff/relatório do Testador; este resumo não os substitui.

### 14.6. Estado decisório do Incremento 06

| Dimensão | Estado |
|---|---|
| Especificação Operacional v1.2 | Aprovada pelo responsável e tratada como normativa na avaliação |
| Implementação do Incremento 06 | Declarada concluída pelo Desenvolvedor |
| Parecer independente | APROVADO COM RESSALVAS, restrito ao snapshot indicado |
| Recomendação do Desenvolvedor | Favorável ao encerramento, aceitando as ressalvas |
| Encerramento formal pelo responsável | Pendente de manifestação expressa nos handoffs recebidos |
| Git: commit/tag/release/push | Não realizados nem confirmados nesta etapa |

Portanto, o estado correto é: **Incremento 06 implementado e avaliado favoravelmente com ressalvas; apto à decisão formal do responsável, mas ainda não registrado como formalmente encerrado neste handoff**. O parecer do Testador e a recomendação do Desenvolvedor não substituem a decisão do responsável.

**Nota de atualização:** o estado pendente acima representa a situação documental conhecida quando esta seção foi redigida. Foi posteriormente superado pela decisão expressa do responsável, registrada na seção 15 deste handoff. A seção 14.6 é preservada como registro histórico, não como estado decisório vigente.

### 14.7. Sequenciamento da consolidação documental e da entrega

O responsável esclareceu a ordem de trabalho posterior à avaliação funcional:

1. **GitKeeper:** os requisitos e operações Git serão tratados pelo GitKeeper logo após a conclusão de toda a fase de atualização documental. O Analista não deve executar, presumir nem registrar commit, tag, release ou push como realizados.
2. **README de entrega:** será atualizado durante a fase documental. Não deve ser classificado como funcionalidade pendente do VMTranslator nem como atividade do Analista fora do escopo documental que lhe for atribuído.
3. **Vídeo de demonstração:** será produzido após o Git push para o repositório. Até que o push seja confirmado pelo responsável/GitKeeper, o vídeo permanece uma atividade posterior planejada, não uma entrega concluída nem requisito funcional ausente da aplicação.

Essa sequência é uma decisão de processo comunicada pelo responsável. Ela não altera o escopo funcional da VMTranslator nem o parecer técnico do Testador.

### 14.8. Fronteiras de responsabilidade após esta atualização

- **Analista:** manter requisitos, decisões, especificações, critérios de aceitação, fronteiras de escopo e estado decisório coerentes entre os documentos; não implementar, testar ou executar Git.
- **Desenvolvedor:** manter o registro da implementação, arquivos, mecanismos, builds e recomendação técnica em seu próprio handoff.
- **Testador:** manter a matriz de testes, evidências, proveniência, limitações e parecer independente em seu próprio handoff.
- **GitKeeper:** tratar as operações Git após a fase documental, conforme o fluxo definido pelo responsável.
- **Fase documental:** atualizar o README de entrega e consolidar os documentos pertinentes.
- **Após o push:** produzir o vídeo de demonstração.

### 14.9. Orientação para a próxima atividade

Antes de iniciar nova atividade dependente do estado do projeto:

1. consultar as versões mais recentes dos três handoffs;
2. considerar a decisão formal de encerramento já registrada na seção 15; não solicitar nova manifestação sobre o mesmo encerramento;
3. preservar o hash do snapshot avaliado e suas ressalvas;
4. não presumir que o checkout atual ou uma versão futura do repositório seja idêntica ao snapshot avaliado;
5. respeitar a sequência GitKeeper → fase documental/README → push → vídeo, sem antecipar etapas;
6. não iniciar novo incremento ou ampliar o escopo sem decisão e autorização expressas.

### 14.10. Registro de mudanças desta atualização

- Atualizado o cabeçalho para refletir a implementação dos Incrementos 01 a 06 e o parecer do Incremento 06.
- Incorporados ao contexto analítico os requisitos normativos e as decisões relevantes da Especificação v1.2.
- Registrados o snapshot avaliado, o parecer independente, os resultados resumidos e suas proveniências.
- Preservadas as ressalvas CLI-06-15, do emulador independente, da execução Windows pelo responsável e da codificação visual do console.
- Registrada, à época, a distinção entre implementação concluída e aprovação técnica com ressalvas; a pendência de encerramento então anotada foi superada pela decisão formal posteriormente registrada na seção 15.
- Registrada a sequência definida pelo responsável para GitKeeper, atualização documental/README e vídeo após o push.
- Nenhuma implementação, teste, alteração de código ou operação Git foi realizada pelo Analista.

---

## 15. Decisão formal do responsável — encerramento do Incremento 06 (29/11/2026)

### 15.1. Manifestação e alcance

Em 29/11/2026, às 09h18min54s (horário de Brasília, UTC−03:00), o responsável declarou expressamente: **“APROVADO O ENCERRAMENTO DO INCREMENTO 06”**.

Com essa manifestação, o **Incremento 06 — integração final da CLI da VMTranslator Parte 2 — está formalmente encerrado**. A decisão é limitada ao snapshot efetivamente avaliado pelo Testador:

- Pacote: `source(7)_incremento06_cli_integracao(2).zip`.
- SHA-256: `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
- Especificação normativa: revisão v1.2, SHA-256 `28154fd0febef1085ce81ab4c763803b07517871db37e13a7be87acaa5781715`.

A decisão não amplia o parecer independente: permanece **APROVADO COM RESSALVAS**, nos limites do snapshot e dos cenários examinados. O responsável aceitou expressamente as três ressalvas técnicas apresentadas como limitações conhecidas e não impeditivas para o encerramento. As ressalvas e sua proveniência permanecem registradas na seção 14.5 e no handoff do Testador; não devem ser apagadas ou convertidas em validações não realizadas.

### 15.2. Efeitos e limites da decisão

- O Incremento 06 está formalmente encerrado para o snapshot identificado acima.
- A decisão não certifica alterações posteriores, outro checkout, commit, binário ou pacote diferente do snapshot avaliado.
- A decisão não autoriza novos incrementos nem alterações fora do escopo aprovado.
- A decisão não autoriza nem confirma operações Git. Nenhum commit, tag, release ou push foi realizado ou confirmado por esta manifestação.
- Permanece válida a sequência de entrega definida pelo responsável: concluir a atualização documental, encaminhar requisitos e operações Git ao GitKeeper, realizar o push e somente depois produzir o vídeo de demonstração.

O encerramento da VMTranslator Parte 2 não significa encerramento do projeto JackCompiler como um todo.

### 15.3. Situação dos handoffs dos agentes na data desta atualização

Foram consultadas as versões mais recentes disponíveis nesta conversa:

- `desenvolvedor(20261129-122612).md`, seção 21.10: ainda registra **“Decisão formal do responsável — Pendente de manifestação expressa”** e afirma que o incremento não deve ser descrito como formalmente encerrado até manifestação do responsável.
- `testador(20261129-122612).md`, seção 16.10: mantém o parecer **APROVADO COM RESSALVAS** e declara que o parecer técnico não encerra formalmente o Incremento 06, pois a decisão pertence ao responsável.

Assim, ambos os handoffs ainda aguardam documentalmente uma decisão que já foi tomada. Essa divergência é de atualização documental, não uma divergência técnica sobre os testes ou sobre o snapshot. Os registros dos agentes não foram alterados nesta atualização; a necessidade de atualizar seus estados decisórios deve ser comunicada aos respectivos responsáveis pelos handoffs.

### 15.4. Registro de mudanças

- Atualizado o cabeçalho para indicar o encerramento formal do Incremento 06.
- Preservada a seção 14.6 como registro histórico e identificada sua pendência como superada pela decisão formal desta seção.
- Atualizada a orientação da seção 14.9 para não solicitar novamente uma decisão já tomada.
- Registrada a declaração expressa do responsável, data/hora, snapshot, hash e limites da decisão.
- Registrado que os handoffs mais recentes do Desenvolvedor e do Testador ainda mantêm o estado anterior de pendência.
- Nenhuma implementação, teste, alteração de código ou operação Git foi realizada pelo Analista.

## 16. Atividade posterior — AssemblyPublisher e conformidade da Assembly Hack (29/11/2026)

### 16.1. Natureza e fronteira histórica

Esta frente surgiu após o encerramento formal do Incremento 06 da VMTranslator Parte 2, registrado na seção 15. Trata-se de atividade posterior e independente, relacionada à correção do `AssemblyPublisher` e à conformidade das instruções Assembly Hack emitidas pela VMTranslator.

A atividade posterior:

- não reabre nem altera retroativamente o encerramento do Incremento 06;
- não modifica a identidade do snapshot ao qual aquele encerramento se aplica (`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`);
- não constitui automaticamente um novo incremento da divisão original da VMTranslator Parte 2;
- não autoriza, por si só, implementação adicional, operações Git, commit, tag, release ou push.

O Incremento 06 permanece formalmente encerrado nos limites e com as ressalvas registrados na seção 15. A frente v2.3 tem identidade, evidências, parecer e pendências próprios.

### 16.2. Evolução da candidata — síntese cronológica

A evolução deve ser entendida em duas linhas relacionadas, mas distintas: a estratégia de publicação POSIX do `AssemblyPublisher` e a conformidade da geração de Assembly Hack.

| Versão | Registro analítico |
|---|---|
| v1 | Primeira correção do `AssemblyPublisher`, considerada insuficiente após a identificação de `DEF-POSIX-01`, `DEF-POSIX-02` e `DEF-POSIX-03`. |
| v2 | Estratégia POSIX reformulada, com garantia forte restrita ao Linux; POSIX não Linux passa a retornar `ENOTSUP`, sem fallback considerado inseguro. |
| v2.1 | Correção sintática em `cli/src/compilador_vm_cli.cpp`, sem alteração da estratégia do `AssemblyPublisher`. Build e CTest Windows 6/6 foram informados pelo responsável para essa versão específica. |
| v2.2 | Correção da forma de Assembly Hack emitida para `add`. |
| v2.3 | Correção adicional das formas emitidas para `and` e `or`, preservando a correção de `add`. |

A estratégia POSIX foi reformulada na v2 e não deve ser confundida com as correções posteriores do gerador Assembly Hack. Os arquivos de produção do `AssemblyPublisher` foram confirmados pelo Testador como byte a byte idênticos entre v2.2 e v2.3; portanto, a v2.3 não representa uma nova implementação de produção do publicador.

Os detalhes de implementação, arquivos alterados e mecanismos pertencem ao handoff do Desenvolvedor. A matriz, os registros de execução e a proveniência pertencem ao handoff/relatório do Testador.

### 16.3. Correções confirmadas na geração Assembly Hack

As formas canônicas confirmadas nos cenários avaliados são:

| Operação VM | Assembly Hack |
|---|---|
| `add` | `M=D+M` |
| `and` | `M=D&M` |
| `or` | `M=D|M` |

Essas correções não devem ser descritas como funcionalidades pendentes. A confirmação é delimitada aos cenários efetivamente avaliados e não equivale, isoladamente, à homologação integral da candidata v2.3.

### 16.4. Candidata v2.3 — identidade e síntese das evidências

Candidata avaliada:

- Pacote: `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`.
- SHA-256: `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.

O parecer independente e a concordância do Desenvolvedor distinguem os seguintes resultados:

| Frente | Resultado | Proveniência e limite |
|---|---|---|
| Build e CTest Linux | **5/5 PASS** | Execução independente do Testador na candidata v2.3. |
| Correções `add`, `and` e `or` | Confirmadas | Saídas canônicas verificadas nos cenários unitários, funcionais e de integração avaliados. |
| Project 07 | **5/5 PASS** | CLI v2.3 executada no Windows pelo responsável; os cinco Assembly foram executados na IDE online oficial e comparados aos `.cmp`. Evidências fornecidas pelo responsável e analisadas pelo Testador. |
| Build Windows | PASS | Build MinGW GCC 13.1.0 executado pelo responsável. |
| CTest da configuração Windows apresentada | Nenhum teste registrado | `No tests were found`; a opção de habilitação da suíte não estava ativa. Não é resultado PASS nem FAIL. |
| Build/CTest Windows independentes | Pendente | Não executados independentemente pelo Testador para a v2.3. |
| Regressão dinâmica nativa Windows do `AssemblyPublisher` | Pendente | Não executada na v2.3. |

O resultado Project 07 refere-se a SimpleAdd, StackTest, BasicTest, PointerTest e StaticTest. A execução dos scripts `.tst` na IDE online oficial e a comparação com os arquivos `.cmp` foram evidenciadas pelo responsável e analisadas pelo Testador; não devem ser descritas como uma sessão executada pessoalmente pelo Testador.

O CTest Windows 6/6 informado para a v2.1 pertence àquela versão e não pode ser transferido como evidência de CTest Windows da v2.3. Da mesma forma, a aprovação Linux independente não substitui a homologação Windows.

### 16.5. Parecer global e interpretação

O parecer independente da candidata v2.3 permanece **INCONCLUSIVO para o pacote completo**. O Desenvolvedor concorda com essa classificação global.

A inconclusão não representa reprovação das correções Hack. `add`, `and` e `or` foram confirmados nos cenários avaliados; a inconclusão decorre das pendências de homologação do `AssemblyPublisher` e da validação independente Windows.

Assim, o estado analítico correto é: **correções Hack confirmadas nos cenários avaliados; validação independente Linux favorável; evidências Project 07 fornecidas pelo responsável e analisadas pelo Testador; homologação integral da candidata v2.3 ainda inconclusiva**. Não declarar a candidata homologada, aprovada integralmente ou validada em todas as plataformas.

### 16.6. Pendências de homologação preservadas

Continuam pendentes os seguintes gates:

1. Build e CTest Windows/MinGW independentes, com `BUILD_VMTRANSLATOR_TESTS=ON` e `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
2. Confirmação, por `ctest -N`, do registro dos testes esperados, inclusive `assemblypublisher_windows_tests`. Se os testes não aparecerem, a configuração deve ser corrigida antes de interpretar qualquer resultado.
3. Regressão dinâmica nativa Windows do `AssemblyPublisher`.
4. Decisão sobre vincular formalmente à v2.3 a matriz dinâmica POSIX anterior, mediante identidade criptográfica dos arquivos de produção, ou repetir essa matriz na árvore extraída da v2.3.

Também permanecem reconhecidas as limitações e premissas POSIX já documentadas:

- a estratégia pressupõe diretório de publicação confiável e controlado; após o `close()` do temporário e antes da publicação, um agente com permissão no diretório pode substituir o pathname temporário;
- não há `fsync()` explícito do diretório pai após a renomeação, portanto não se promete durabilidade da entrada do diretório após queda de energia;
- a garantia forte da estratégia POSIX está restrita ao Linux; não há homologação POSIX não Linux, como macOS/BSD.

Este handoff registra essas limitações e pendências sem reavaliar tecnicamente os riscos nem declarar sua resolução. Os detalhes e evidências permanecem nos handoffs do Desenvolvedor e do Testador.

### 16.7. Ausência de nova decisão analítica aprovada

A atualização do contexto não identifica decisão analítica nova aprovada pelo responsável nesta frente. As formas canônicas e a evolução da candidata são registros de correções comunicadas e confirmadas nos cenários avaliados, não uma nova especificação funcional.

Consequentemente:

- esta atualização não cria nova especificação operacional;
- não aprova novo incremento da VMTranslator;
- não autoriza implementação adicional;
- não declara homologação da candidata v2.3;
- não autoriza commit, tag, release ou push.

A atualização documental poderá ser encaminhada posteriormente ao GitKeeper para conferência e preparação do versionamento, sem autorização implícita para operações Git.

### 16.8. Fronteiras de responsabilidade

- **Analista:** requisitos, decisões, escopo, critérios de aceitação e contexto decisório; mantém a distinção entre correções confirmadas e homologação global pendente.
- **Desenvolvedor:** implementação, arquivos alterados, mecanismos técnicos, correções e builds.
- **Testador:** matriz de testes, resultados, ambientes, evidências, proveniência e parecer independente.

Este handoff resume somente os resultados necessários à continuidade analítica. Não substitui os relatórios técnicos, as matrizes de teste ou os registros completos dos outros agentes.

---

## 17. Orientação de continuidade — frente AssemblyPublisher / Assembly Hack

Antes de qualquer atividade futura relacionada à candidata v2.3:

1. Consultar as versões mais recentes dos handoffs do Desenvolvedor e do Testador e os relatórios específicos da candidata.
2. Manter o Incremento 06 como formalmente encerrado, restrito ao snapshot e às ressalvas da seção 15; não reabrir nem reclassificar esse encerramento por causa da frente posterior.
3. Tratar a v2.3 como candidata com correções `add`, `and` e `or` confirmadas nos cenários avaliados, mas com parecer global **INCONCLUSIVO**.
4. Preservar a proveniência distinta das evidências Linux independentes, das evidências Project 07 fornecidas pelo responsável e analisadas pelo Testador, e do build Windows executado pelo responsável.
5. Manter os quatro gates de homologação e as limitações POSIX listados na seção 16.6; não atribuir à v2.3 resultados dinâmicos da v2.1 sem decisão formal de vinculação por identidade criptográfica ou repetição na árvore v2.3.
6. Não criar requisitos ou especificações funcionais para `add`, `and` ou `or` com base apenas nesta atividade, pois as correções correspondentes já foram confirmadas nos cenários avaliados.
7. Não iniciar novo incremento, ampliar escopo ou autorizar implementação adicional sem decisão expressa do responsável.
8. Não presumir commit, tag, release ou push. O encaminhamento ao GitKeeper para conferência e preparação do versionamento não equivale a autorização para executar operações Git.

### Registro de mudanças — atualização AssemblyPublisher / VMTranslator v2.3 (29/11/2026)

- Atualizado o resumo inicial para refletir a frente posterior e independente e o parecer global INCONCLUSIVO da candidata v2.3.
- Identificada a fotografia de estado da seção 5.8 e a orientação da seção 8 como registros históricos superados pelas seções posteriores.
- Preservado expressamente o encerramento formal do Incremento 06, seu snapshot, seu parecer e seus limites.
- Organizada a evolução v1, v2, v2.1, v2.2 e v2.3 sem transformar o handoff do Analista em relatório de implementação.
- Registradas as formas canônicas confirmadas para `add`, `and` e `or`.
- Resumidas as evidências v2.3 com proveniência e limites, distinguindo Linux independente, Project 07 informado pelo responsável, build Windows do responsável e ausência de CTest Windows registrado.
- Mantido o parecer INCONCLUSIVO para o pacote completo, sem converter a inconclusão em reprovação das correções Hack ou em homologação integral.
- Explicitados os quatro gates de homologação e as limitações POSIX remanescentes.
- Registrado que não há nova decisão analítica aprovada, nova especificação operacional ou novo incremento autorizado.
- Corrigidos os resíduos de trailing whitespace identificados; preservadas as quebras Markdown intencionais em outros pontos do documento.
- Nenhuma alteração foi feita nos handoffs do Desenvolvedor ou do Testador, no código, nos testes ou nos arquivos de build. Nenhuma operação Git foi executada.
---

## 18. Linux CLI 0.5 — homologação técnica (06/12/2026)

### 18.1. Escopo e identidade

Esta etapa foi considerada tecnicamente encerrada de forma favorável pelo Analista, limitada ao ambiente Ubuntu Server 24.04.5 LTS AMD64 e ao binário compilado da tag `Versão_CLI_0.5`, commit `23c14ddabaa35d5f1bcd5d05c92c583870867da0`. O checkout estava em detached HEAD; o código-fonte não foi alterado para viabilizar a compilação Linux.

Ambiente reportado: Oracle VirtualBox, Ubuntu Server 24.04.5 LTS mínimo e sem GUI, GCC/G++ 13.3.0, CMake 3.28.3 e GNU Make 4.3. Configuração Release: `BUILD_GUI=OFF`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`, `BUILD_VMTRANSLATOR_TESTS=ON`. Build concluído com sucesso conforme relato.

### 18.2. Testes e executável

CTest Linux reportado: **5/5 PASS**:
- `comparadorxml_regression_tests`;
- `vmtranslator_tests`;
- `vmtranslator_functional_tests`;
- `vmtranslator_cli_integration`;
- `assemblypublisher_tests`.

`assemblypublisher_windows_tests` não se aplica ao ambiente Linux.

Executável: `build-linux-release/jack_cli`, ELF 64-bit x86-64, dinamicamente vinculado, sem Qt, com pugixml estaticamente vinculada. Dependências reportadas: `libstdc++.so.6`, `libm.so.6`, `libgcc_s.so.1`, `libc.so.6`, `/lib64/ld-linux-x86-64.so.2` e `linux-vdso.so.1`. ABI reportada: `GLIBC_2.38` e `GLIBCXX_3.4.32`. Não inferir compatibilidade universal com outras distribuições.

### 18.3. Funcionalidades e pacote

Modo interativo: seleção/visualização de arquivos Jack; análise léxica, sintática e completa; exportação XML léxica e sintática; testes individuais ou em lote; comparação XML.

Modo não interativo: `--compile` (Jack → VM), `--translate` (VM → Assembly Hack), `--help` e `-h`.

A opção 8 utiliza diretório padrão dependente de `JACK_PROJECT_ROOT`. Fora da árvore original, pode receber caminho absoluto externo contendo `validos/` e `invalidos/`. Não foi necessário incluir `tests/inputs` no pacote.

Pacote exclusivamente `.tar.gz`: `jack-cli-compiler-linux-x64.tar.gz`, aproximadamente 439 KB, preparado em `~/JackCompiler-0.5/package-linux/`. Estrutura reportada:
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

`LICENSE` e `LICENSE.pt-BR` foram recuperados do checkout Windows e seus hashes comparados com os originais. A licença da pugixml foi incluída devido à vinculação estática. A tradução portuguesa da GPL é informativa; prevalece o original. O pacote foi extraído fora da árvore original; extração, permissão de execução, `./jack_cli --help`, abertura do menu interativo e comparação de hashes dos seis arquivos foram reportados como PASS. Foi transferido à máquina Windows por pasta compartilhada VirtualBox.

### 18.4. Decisões de escopo

- O instalador automatizado continua planejado e aprovado, mas sua implementação está pendente.
- Pacotes específicos por distribuição (`.deb`, `.rpm`, Arch e equivalentes) foram descartados. Isso não cancela o instalador automatizado futuro.
- Não haverá homologação em outras distribuições. Isso está fora do escopo, não é pendência.
- Não será verificada a relação/equivalência com correções posteriores v2.2/v2.3. Isso não é pendência nem bloqueio de release.
- A homologação técnica permanece limitada ao Ubuntu Server 24.04.5 LTS AMD64.

### 18.5. Documentação, Git e parecer

O Arquiteto de Documentação revisou `docs/instalacao/instalacao-linux.md`, `docs/contexto/decisoes-e-pendencias.md` e `docs/usuario/manual-cli.md`.

O GitKeeper informou os commits:
- `fbbe0f34ebb65cabfb7bdbbccce8ac6e30d82db7` — `docs: documentar distribuição Linux da CLI 0.5`;
- `9027b8f` — `docs: refinar documentação da CLI Linux 0.5`.

Push para `origin/main` confirmado pelo GitKeeper. A tag `Versão_CLI_0.5` não foi alterada; não houve nova tag ou GitHub Release. Essas são informações recebidas, não operações executadas pelo Analista. A publicação do binário e o GitHub Release permanecem etapas posteriores.

**Parecer do Analista: FAVORÁVEL AO ENCERRAMENTO DA ETAPA TÉCNICA DE PREPARAÇÃO, COMPILAÇÃO, EMPACOTAMENTO E HOMOLOGAÇÃO LINUX DA CLI 0.5**, limitado ao ambiente, fonte, binário e procedimentos identificados nesta seção. Não equivale à publicação oficial.

---

## 19. Assembler Hack — última funcionalidade planejada para a CLI (início em 07/12/2026)

### 19.1. Estado e papel do Analista

O responsável informou que o Assembler Hack será a última funcionalidade a ser implementada na CLI. Após sua conclusão, o projeto estará apto a avançar para o primeiro release oficial, deixando a condição de pre-release, sujeito à validação, documentação e publicação correspondentes.

O material do professor, **Assembler — Montador Hack**, com 14 páginas, foi utilizado como base para a especificação encaminhada ao Desenvolvedor.

Estado nesta atualização:
- desenvolvimento iniciado;
- especificação encaminhada ao Desenvolvedor;
- implementação, testes e avaliação independente ainda não reportados;
- nenhum encerramento técnico ou release declarado.

O Analista registra requisitos, decisões, limites e critérios; não implementa, não executa build/testes e não realiza Git.

### 19.2. Decisão permanente de integração

O responsável esclareceu expressamente que a decisão de não criar diretório/repositório Git independente para o Assembler já havia sido tomada desde a implementação do gerador de código VM e do gerador de código Assembly. O Assembler será integrado ao JackCompiler existente, preservando o propósito de construir um ambiente de desenvolvimento completo para Jack.

O professor já conhece a decisão e a dedução acadêmica correspondente já foi aplicada à avaliação. Portanto:
- não reabrir a discussão sobre criar um repositório `assembler`;
- não tratar a integração como pendência;
- não recomendar repositório independente;
- manter a funcionalidade na arquitetura e no repositório JackCompiler.

### 19.3. Objetivo e organização acadêmica

O objetivo é traduzir arquivos Assembly Hack `.asm` em código de máquina `.hack`, executável no CPU Emulator.

O material organiza o trabalho em duas etapas:
1. montador para programas sem símbolos, com A-instructions numéricas e C-instructions;
2. montador completo com rótulos, variáveis e símbolos predefinidos, utilizando duas passagens.

Essa divisão é organização conceitual de desenvolvimento/validação; não deve ser convertida automaticamente em incrementos formais aprovados.

### 19.4. Interface proposta e compatibilidade

A especificação encaminhada propõe:

```text
jack_cli --assemble caminho/Programa.asm
```

Comportamento proposto: receber arquivo `.asm` individual e gerar `.hack` no mesmo diretório, com o mesmo nome-base. Não introduzir diretórios, recursividade ou listas arbitrárias de arquivos sem decisão do responsável.

O nome `--assemble` é uma proposta operacional presente na especificação encaminhada. Se o Desenvolvedor apontar conflito ou sugerir alteração, o Analista deverá avaliar e submeter a questão ao responsável; não presumir que o nome esteja irrevogavelmente aprovado.

Preservar os comandos e fluxos existentes:
- `--compile`: Jack → VM;
- `--translate`: VM → Assembly Hack;
- `--help` e `-h`;
- menu interativo e demais funcionalidades.

Não introduzir `--compile-asm` nem comando combinado sem decisão expressa. As responsabilidades Jack → VM, VM → Assembly e Assembly → código de máquina permanecem distintas.

### 19.5. Formato de saída e instruções

O arquivo `.hack` deverá conter uma instrução por linha, cada uma com exatamente 16 bits (`0`/`1`). Linhas vazias, comentários `//` (inclusive ao final de linha) e rótulos não produzem linhas de saída.

**A-instruction:** `@valor`; intervalo numérico de 0 a 32767; codificação `0` seguido do valor em 15 bits.

**C-instruction:** formato textual geral `dest=comp;jump`, com campos opcionais conforme a sintaxe Hack; formato binário `111accccccdddjjj`.

Exemplo do material: `MD=M+1` → `1111110111011000`.

#### Tabela `comp`

| Mnemônico | a | cccccc |
|---|---:|---|
| `0` | 0 | `101010` |
| `1` | 0 | `111111` |
| `-1` | 0 | `111010` |
| `D` | 0 | `001100` |
| `A` | 0 | `110000` |
| `M` | 1 | `110000` |
| `!D` | 0 | `001101` |
| `!A` | 0 | `110001` |
| `!M` | 1 | `110001` |
| `-D` | 0 | `001111` |
| `-A` | 0 | `110011` |
| `-M` | 1 | `110011` |
| `D+1` | 0 | `011111` |
| `A+1` | 0 | `110111` |
| `M+1` | 1 | `110111` |
| `D-1` | 0 | `001110` |
| `A-1` | 0 | `110010` |
| `M-1` | 1 | `110010` |
| `D+A` | 0 | `000010` |
| `D+M` | 1 | `000010` |
| `D-A` | 0 | `010011` |
| `D-M` | 1 | `010011` |
| `A-D` | 0 | `000111` |
| `M-D` | 1 | `000111` |
| `D&A` | 0 | `000000` |
| `D&M` | 1 | `000000` |
| `D\|A` | 0 | `010101` |
| `D\|M` | 1 | `010101` |

#### Tabela `dest`

| Mnemônico | Bits |
|---|---|
| nenhum | `000` |
| `M` | `001` |
| `D` | `010` |
| `MD` ou `DM` | `011` |
| `A` | `100` |
| `AM` | `101` |
| `AD` | `110` |
| `AMD` ou `ADM` | `111` |

É obrigatório aceitar `DM` como equivalente a `MD` e `ADM` como equivalente a `AMD`: os arquivos `Rect.asm` e `Pong.asm` utilizam essas ordens.

#### Tabela `jump`

| Mnemônico | Bits |
|---|---|
| nenhum | `000` |
| `JGT` | `001` |
| `JEQ` | `010` |
| `JGE` | `011` |
| `JLT` | `100` |
| `JNE` | `101` |
| `JLE` | `110` |
| `JMP` | `111` |

### 19.6. Responsabilidades conceituais dos componentes

O material descreve:

**Parser**
- percorrer o arquivo (`hasMoreInstructions()`, `advance()`);
- classificar A, C e L (`A_INSTRUCTION`, `C_INSTRUCTION`, `L_INSTRUCTION`);
- extrair `symbol()` de `@xxx` ou `(xxx)`;
- extrair `dest()`, `comp()` e `jump()`;
- remover comentários e espaços e ignorar linhas vazias;
- reconhecer rótulos na primeira passagem.

**Code**
- converter `comp`, `dest` e `jump` nos campos binários correspondentes.

**SymbolTable**
- inicializar símbolos predefinidos;
- disponibilizar operações equivalentes a `addEntry(symbol,address)`, `contains(symbol)` e `getAddress(symbol)`.

A organização efetiva de classes, arquivos, namespaces e APIs deverá respeitar a arquitetura existente e ser documentada pelo Desenvolvedor. O Analista não presume nomes ou interfaces internas não aprovados.

### 19.7. Primeira etapa — programas sem símbolos

Os casos indicados pelo professor são:

| Arquivo | Comportamento esperado |
|---|---|
| `Add.asm` | soma; RAM[0] = 5 |
| `MaxL.asm` | maior entre RAM[0] e RAM[1] em RAM[2] |
| `RectL.asm` | retângulo na tela, altura indicada por RAM[0] |
| `PongL.asm` | jogo Pong; recomendado |

Add, MaxL e RectL são obrigatórios segundo o material; PongL é recomendado. Nesta etapa, os programas de teste não utilizam rótulos nem variáveis.

### 19.8. Segunda etapa — símbolos e duas passagens

Símbolos predefinidos:
- `R0`–`R15` = 0–15;
- `SP=0`, `LCL=1`, `ARG=2`, `THIS=3`, `THAT=4`;
- `SCREEN=16384`;
- `KBD=24576`.

**Primeira passagem**
- contador ROM inicia em zero;
- instruções A e C incrementam o contador;
- rótulos não incrementam o contador;
- `(XXX)` registra `XXX` no endereço da próxima instrução;
- não gera código binário.

**Segunda passagem**
- `@xxx` numérico usa o valor;
- símbolo existente usa o endereço registrado;
- símbolo não encontrado é variável, alocada a partir de 16, sequencialmente;
- instruções C são codificadas pelas tabelas;
- rótulos não geram código.

O uso de rótulos antes de sua declaração deve funcionar por causa das duas passagens.

Arquivos indicados:
- `Max.asm`: rótulos e símbolos predefinidos;
- `Rect.asm`: rótulos, variáveis `n` e `addr`, `SCREEN` e `DM=`;
- `Pong.asm`: milhares de rótulos e variáveis.

Max e Rect são obrigatórios; Pong é recomendado. As saídas `.hack` de Max, Rect e Pong devem ser idênticas às saídas correspondentes de MaxL, RectL e PongL, respectivamente.

### 19.9. Validação e evidências

O material recomenda gerar `.hack`, comparar com o Assembler oficial Nand2Tetris ou Web IDE usando `diff` e executar os programas no CPU Emulator.

Verificações funcionais:
- Add: RAM[0] = 5;
- Max: maior valor entre RAM[0] e RAM[1] em RAM[2];
- Rect: desenho do retângulo conforme RAM[0];
- Pong: jogo executável e controlável pelas setas.

A comparação byte a byte com a referência e a execução no emulador são frentes distintas; uma não substitui a outra. O relatório do Testador deverá registrar ambientes, arquivos, comandos, resultados e proveniência.

O PDF também menciona vídeo acadêmico de até 15 minutos, com apresentação da arquitetura, etapas, comparação e execução, além de README com link. Isso pertence à entrega acadêmica descrita pelo professor. Não foi assumido como obrigação do Desenvolvedor na especificação técnica do JackCompiler; eventual vídeo e organização da entrega acadêmica serão coordenados separadamente pelo responsável.

### 19.10. Restrições arquiteturais e integração

A especificação encaminhada preserva:
- C++17;
- `jack_core` independente de Qt;
- `jack_cli` independente de Qt;
- GUI Qt separada;
- inclusão explícita de novos `.cpp` em `CORE_SOURCES` no `CMakeLists.txt`;
- regressão das funcionalidades existentes;
- ausência de dependência Qt no Assembler.

O Assembler não é o VMTranslator. O fluxo VM → Assembly Hack permanece distinto de Assembly Hack → código de máquina.

### 19.11. Organização sugerida e critérios de aceitação

A especificação enviada organiza o trabalho em blocos:
- **A:** parser, codificação e programas sem símbolos;
- **B:** tabela de símbolos e montagem em duas passagens;
- **C:** integração à CLI, regressão, documentação e validação final.

Esses blocos são uma proposta de sequenciamento técnico, não incrementos formais previamente aprovados.

Critérios gerais para a futura avaliação:
1. codificação A-instruction no intervalo válido;
2. codificação de todas as entradas `comp`, `dest` e `jump`;
3. aceitação de `DM`/`MD` e `ADM`/`AMD`;
4. remoção correta de comentários, espaços e linhas vazias;
5. montagem correta dos programas sem símbolos;
6. resolução de rótulos, símbolos predefinidos e variáveis em duas passagens;
7. identidade dos `.hack` com as referências;
8. execução funcional no CPU Emulator;
9. integração sem regressões nos comandos e funcionalidades existentes;
10. tratamento controlado de erros e ausência de publicação parcial, conforme a especificação encaminhada;
11. documentação consistente com a implementação entregue.

### 19.12. Especificação encaminhada ao Desenvolvedor

Foi elaborado e encaminhado o documento **“ESPECIFICAÇÃO DE DESENVOLVIMENTO — ASSEMBLER HACK / Última funcionalidade da CLI — JackCompiler”**. Ele contém contexto, restrições, proposta de CLI, instruções A/C, tabelas, responsabilidades conceituais, duas etapas de montagem, testes acadêmicos, critérios de validação, regressão, documentação e pedido de análise de incompatibilidades com a arquitetura, além de solicitação de handoff com identificação do snapshot/hash.

Esse envio não comprova implementação. O próximo registro do Analista deverá considerar o retorno efetivo do Desenvolvedor, em particular incompatibilidades, ambiguidades, decisões necessárias ao responsável, escopo implementado e identidade do snapshot. Depois, incorporar o parecer independente do Testador com proveniência.

### 19.13. Relação com o primeiro release oficial

O responsável estabeleceu como objetivo que, após a conclusão do Assembler, o projeto esteja apto ao primeiro release oficial. Isso é marco de planejamento, não declaração antecipada de que a implementação, homologação, documentação ou publicação estejam concluídas.

Não declarar:
- implementação concluída sem handoff do Desenvolvedor;
- homologação aprovada sem avaliação do Testador;
- encerramento sem decisão do responsável quando aplicável;
- commit, tag, push ou GitHub Release sem confirmação do GitKeeper/responsável;
- binário publicado sem evidência específica.

### 19.14. Orientação de continuidade

À medida que o responsável trouxer os resultados de cada etapa:
1. atualizar o handoff com fatos e proveniência;
2. distinguir especificação, implementação, testes do responsável, avaliação independente e decisão formal;
3. preservar a integração ao JackCompiler existente;
4. tratar `--assemble` como proposta operacional até confirmação quando houver divergência;
5. não transformar blocos A/B/C em incrementos formais sem aprovação;
6. não ampliar escopo por inferência;
7. não executar código, build, testes ou Git no papel de Analista;
8. não confundir os três fluxos: Jack → VM, VM → Assembly Hack e Assembly Hack → `.hack`;
9. avaliar a aptidão para release somente após as evidências técnicas e documentais;
10. manter o Arquiteto de Documentação atualizado quando solicitado.

### 19.15. Registro de mudanças — 07/12/2026

- Atualizado o cabeçalho do handoff.
- Incorporada a homologação Linux CLI 0.5, com ambiente, fonte, testes, binário, pacote, decisões de escopo e parecer.
- Registrada a decisão permanente de integrar o Assembler ao JackCompiler existente, sem repositório independente.
- Incorporados os requisitos do material do professor, incluindo as duas etapas, tabelas de codificação, símbolos e casos de teste.
- Registrada a exigência de aceitar `DM`/`MD` e `ADM`/`AMD`.
- Identificado `--assemble` como proposta operacional da especificação encaminhada, sem presumir que seja decisão imutável.
- Registrado o envio da especificação ao Desenvolvedor e o estado inicial da etapa.
- Separadas conclusão técnica, aptidão para o primeiro release oficial e publicação efetiva.
- Nenhuma implementação, teste, alteração de código ou operação Git foi realizada pelo Analista.


---

## 20. Assembler Hack — atualização analítica de 08/12/2026

### 20.1. Escopo, arquitetura e sequência

O Assembler Hack é a última funcionalidade prevista para a CLI no
planejamento atual. Seu objetivo é traduzir arquivos Assembly Hack
(`.asm`) em código de máquina Hack (`.hack`), executável no CPU Emulator.

A decisão arquitetural permanente é integrar o Assembler ao
JackCompiler existente. Não criar repositório ou projeto Git separado.
A implementação deve preservar:

- C++17;
- `jack_core` independente de Qt;
- `jack_cli` independente de Qt;
- GUI Qt como camada separada;
- os fluxos distintos Jack → VM, VM → Assembly Hack e Assembly Hack →
  código de máquina Hack;
- os comandos/fluxos existentes `--compile` e `--translate`.

A sequência A/B/C, que na seção 19.11 aparecia como organização sugerida,
foi posteriormente adotada nos handoffs técnicos como sequência efetiva
de implementação:

1. **Incremento A:** parser, codificação das instruções Hack e montagem
   sem resolução de símbolos;
2. **Incremento B:** tabela de símbolos Hack independente, resolução de
   labels e alocação de variáveis em duas passagens;
3. **Incremento C:** integração à CLI, comando `--assemble`, publicação
   segura do `.hack`, diagnósticos, regressão e homologação.

A existência de A e B não significa que o Assembler esteja integrado à
CLI nem que a funcionalidade completa esteja concluída.

### 20.2. Requisitos acadêmicos e decisões aprovadas

O material do professor estabelece, entre outros requisitos:

- uma instrução binária de 16 bits por linha;
- comentários `//`, linhas vazias e labels sem emissão de instrução;
- A-instruction numérica entre 0 e 32767;
- codificação C no formato `111accccccdddjjj`;
- tabelas `comp`, `dest` e `jump`;
- símbolos predefinidos `R0`–`R15`, `SP`, `LCL`, `ARG`, `THIS`, `THAT`,
  `SCREEN` e `KBD`;
- duas passagens para registrar labels e resolver símbolos;
- variáveis desconhecidas alocadas a partir de RAM 16.

São requisitos acadêmicos explícitos os sinônimos `DM` como equivalente
 a `MD`, e `ADM` como equivalente a `AMD`. A ausência de evidência
específica nos relatórios atuais não comprova defeito, mas impede afirmar
que esses casos foram cobertos na avaliação independente.

As decisões P-01 a P-07 da especificação operacional do Incremento B
foram aprovadas pelo responsável e devem ser preservadas:

- **P-01 — gramática:** identificadores ASCII convencionais Hack,
  case-sensitive;
- **P-02 — duplicidades/colisões:** rejeitar labels duplicados e
  colisões com símbolos predefinidos;
- **P-03 — label final:** aceitar label final, desde que o endereço
  referenciado seja codificável por A-instruction;
- **P-04 — RAM:** variáveis somente no intervalo 16–16383; esgotamento
  deve produzir erro;
- **P-05 — símbolo desconhecido:** símbolo válido não predefinido e não
  resolvido como label, usado em `@NOME`, é variável automática;
- **P-06 — erros:** interromper no primeiro erro, informando a linha
  física;
- **P-07 — arquitetura:** preservar interfaces públicas do A quando
  possível; manter tabela de símbolos Hack própria, sem reutilizar a
  tabela de símbolos Jack e sem dependência Qt.

Essas decisões estão aprovadas. Não reabri-las sem solicitação expressa
do responsável.

### 20.3. Incremento A — estado e parecer

**Implementação:** concluída no escopo técnico comunicado pelo
Desenvolvedor.

Escopo registrado:
- Parser, Code e Assembler;
- codificação de A-instructions numéricas e C-instructions;
- reconhecimento de L-instructions sem resolução de símbolos;
- integração ao `jack_core`, sem Qt.

Snapshot avaliado:
- `JackCompiler_IncrementoA_Assembler_sem_simbolos.zip`;
- SHA-256:
  `d0ea2d6ba2fea26d77b21f99de637187627e865efb517b52bfe869de9db162ad`.

Validação e proveniência:
- build Windows/MinGW informado pelo responsável: sucesso;
- avaliação independente Debian GNU/Linux 13 x86_64, GCC 14.2.0,
  CMake 3.31.6;
- CTest independente: 6/6 PASS, incluindo `assembler_tests`;
- comparações com referências disponíveis: `Add.asm`, `MaxL.asm`,
  `RectL.asm` e `PongL.asm`, todas idênticas nos casos relatados.

O parecer independente do Incremento A foi **INCONCLUSIVO PARA
HOMOLOGAÇÃO INTEGRAL**, devido à ausência de avaliação independente
Windows e de execução no CPU Emulator oficial. A inconclusão não é
reprovação do componente e não impediu a continuidade para B. Não
reclassificar A como integralmente homologado.

Foi observada uma limitação de contrato: `Assembler::assemble()` pode
escrever instruções válidas no `ostream` antes de encontrar erro
posterior. A montagem retorna falha e diagnóstico, mas o fluxo pode
conter conteúdo parcial. O requisito de impedir a publicação de `.hack`
parcial deve ser atendido pela camada de integração/publicação, sem
presumir que a interface do Assembler tenha sido alterada.

### 20.4. Incremento B — decisões, implementação e correção

**Implementação corrigida:** concluída no escopo aprovado, conforme
handoff do Desenvolvedor.

A implementação acrescentou:
- `SymbolTable` Hack independente;
- validação da gramática de símbolos;
- montagem em duas passagens;
- resolução de labels anteriores e posteriores;
- símbolos predefinidos;
- alocação automática de variáveis a partir da RAM 16;
- rejeição de duplicidades, colisões, símbolos inválidos e esgotamento
  da RAM.

Na primeira avaliação independente do B, o snapshot original foi
**REPROVADO** por DEF-B-001: whitespace interno em identificadores era
removido, fazendo entradas inválidas como `@FOO BAR` e `(FOO BAR)` serem
aceitas como `FOOBAR`.

O responsável autorizou a correção restrita a esse achado. O Desenvolvedor
alterou `core/src/assembler/assemblerparser.cpp` e
`tests/assembler_tests.cpp`. O snapshot corrigido submetido à
reavaliação foi:

- `JackCompiler_IncrementoB_DEF-B-001_correcao_snapshot(1).zip`;
- SHA-256:
  `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`.

A primeira reprovação permanece como registro histórico do snapshot
original. Não deve ser apagada nem confundida com o parecer da versão
corrigida.

### 20.5. Incremento B — avaliação independente

O Testador avaliou o snapshot corrigido em cópia isolada no Debian GNU/Linux
13 x86_64, GCC 14.2.0 e CMake 3.31.6. Resultados registrados:

- configuração CMake: PASS;
- build completo: PASS;
- CTest: 6/6 PASS (`comparadorxml_regression_tests`,
  `vmtranslator_tests`, `vmtranslator_functional_tests`,
  `vmtranslator_cli_integration`, `assemblypublisher_tests` e
  `assembler_tests`);
- DEF-B-001 não reproduzido;
- espaços/tabs internos em operandos A e labels rejeitados sem emissão
  Hack; whitespace externo/estrutural permitido aceito nos casos
  exercitados;
- LF/CRLF consistentes e diagnóstico de linha física correto no caso
  multilinha avaliado;
- casos representativos de P-01, labels forward/backward, duplicidade,
  colisões e símbolos predefinidos aprovados;
- 23 símbolos predefinidos verificados;
- primeira variável em RAM 16, reutilização de endereço, alocação até
  16383 e rejeição por esgotamento verificadas;
- `@32767` aceito; `@32768` e `@-1` rejeitados;
- casos representativos de codificação A/C aprovados;
- `Add.hack`, `Max.hack` e `Rect.hack` idênticos às referências
  disponíveis;
- equivalências MaxL/Max, RectL/Rect e PongL/Pong preservadas nos
  materiais disponíveis.

Não havia `Pong.hack` no pacote; portanto, não afirmar comparação binária
com referência oficial `.hack` de Pong.

**Parecer independente:** **APROVADO**, restrito ao snapshot corrigido
identificado e aos testes executados. O parecer não é homologação formal
pelo responsável e não certifica outros snapshots, ambientes ou
cobertura não executada.

O responsável informou build Windows/MinGW e CTest 7/7 PASS após integrar
a correção no checkout local. Essa é evidência do responsável, não teste
independente Windows do Testador.

Limitações expressas do parecer:
- Windows/MinGW independente pelo Testador: não executado;
- CPU Emulator oficial: não executado;
- cobertura exaustiva de todas as combinações P-01 e campos C: não
  executada;
- `DM`/`ADM`: não explicitamente cobertos no relatório da reavaliação;
- comparação oficial `Pong.hack`: referência ausente;
- `--assemble`: fora do escopo e não implementado/avaliado.

A aprovação técnica do Testador não substitui a decisão de homologação
formal do responsável. Até os handoffs de 08/12/2026, essa homologação
formal de B permanece pendente.

### 20.6. Incremento C — escopo futuro e critérios analíticos

**Estado:** planejado; não iniciado nos handoffs atualizados de
Desenvolvedor e Testador em 08/12/2026.

O comando previsto na especificação é:

```text
jack_cli --assemble caminho/Programa.asm
```

O escopo operacional a consolidar deve abranger:
- aceitar arquivo `.asm` individual;
- gerar `.hack` no mesmo diretório e com o mesmo nome-base;
- atualizar `--help` e diagnósticos/códigos de saída;
- preservar `--compile`, `--translate`, `--help` e o menu interativo;
- não introduzir dependência Qt no core ou na CLI;
- documentar o fluxo e seus limites;
- não adicionar suporte a diretórios/recursividade sem decisão expressa.

Critério crítico de publicação: somente disponibilizar/substituir o
arquivo final `.hack` depois que a montagem inteira terminar com sucesso.
Uma montagem inválida não pode publicar arquivo parcial nem destruir um
`.hack` anterior. Falhas de abertura, escrita, fechamento ou publicação
devem ser tratadas; temporários devem ser limpos quando houver falha.
A solução deve ser verificada contra o `AssemblyPublisher` vigente, sem
presumir que a implementação existente satisfaça automaticamente as
necessidades do Assembler. Atomicidade da publicação não deve ser
confundida com durabilidade após queda de energia.

A regressão do Incremento C deverá abranger, no mínimo:
- montagem válida e inválida;
- arquivo inexistente e extensão inválida;
- destino `.hack` preexistente e preservação do conteúdo em falha;
- falhas de gravação/publicação e fault injection;
- caminhos com espaços;
- ajuda, diagnósticos e códigos de saída;
- regressão dos fluxos `--compile`, `--translate` e menu interativo;
- testes do Assembler, AssemblyPublisher, VMTranslator, Comparador XML
  e integração CLI, conforme os targets/opções existentes no snapshot
  efetivamente utilizado.

A validação global ainda deverá obter evidência explícita para `DM` e
`ADM`, cobrir de forma adequada as tabelas `comp`, `dest` e `jump`,
verificar limites ROM/endereços de labels, e executar os programas
acadêmicos aplicáveis no CPU Emulator oficial ou registrar formalmente
as limitações aceitas pelo responsável. A execução no CPU Emulator é
validação acadêmica ponta a ponta; não deve ser confundida com os testes
unitários do núcleo.

A avaliação independente do Testador deverá ocorrer sobre snapshot
identificado por hash, em cópia isolada, com resultados e limitações
registrados. A decisão de homologação/encerramento cabe ao responsável.

### 20.7. Quadro de estado em 08/12/2026

| Elemento | Estado analítico |
|---|---|
| Arquitetura de integração ao JackCompiler existente | Decisão permanente aprovada |
| Incremento A — implementação | Concluída |
| Incremento A — avaliação independente | INCONCLUSIVA para homologação integral |
| Incremento B — implementação corrigida | Concluída no escopo aprovado |
| Incremento B — avaliação independente | APROVADO para snapshot SHA-256 `378a7215...92d33d` |
| Incremento B — homologação formal | Pendente do responsável |
| `DM`/`ADM` — evidência específica | Pendente de comprovação explícita |
| CPU Emulator oficial | Não executado nas avaliações A/B registradas |
| Teste independente Windows do B | Não executado pelo Testador |
| Cobertura exaustiva das tabelas C | Não demonstrada |
| Incremento C / `--assemble` | Planejado; não iniciado |
| Integração Assembler à CLI | Não implementada nos handoffs recebidos |
| Primeiro release oficial | Objetivo futuro; sem publicação confirmada |

### 20.8. Parecer do Analista e orientações de continuidade

Com base nos handoffs atualizados do Desenvolvedor e do Testador, o
Analista considera adequado registrar A como implementação concluída
com homologação integral inconclusiva, e B como implementação corrigida
tecnicamente aprovada pelo Testador no snapshot identificado. Não há
fundamento para reabrir A ou B apenas pelas lacunas de evidência listadas;
elas devem permanecer visíveis e ser tratadas conforme decisão do
responsável e planejamento da integração final.

Antes de declarar o Assembler integralmente concluído, permanecem
necessários: comprovação explícita de `DM`/`ADM`, validação acadêmica no
CPU Emulator oficial ou aceitação formal da limitação, avaliação
independente Windows se exigida pelo responsável, cobertura adequada das
tabelas de codificação e integração/publicação segura por meio do
Incremento C.

O Analista não declara homologação formal de B, encerramento de A/B,
início de C, publicação de binário, commit, tag, release ou push. Esses
estados dependem de confirmação/decisão de seus responsáveis.

### 20.9. Proveniência e responsabilidades

- **Desenvolvedor:** handoff `desenvolvedor(20261208-161128).md`, seção
  34 (implementação A/B, correção DEF-B-001, snapshot, estado e
  recomendações para C).
- **Testador:** handoff `testador(20261208-161129).md`, seção 18
  (reavaliação independente B, artefatos, ambiente, resultados,
  limitações e parecer).
- **Analista:** este registro consolida requisitos, decisões aprovadas,
  critérios e estado decisório. Não representa inspeção do checkout,
  execução de build/testes ou operação Git pelo Analista.

### 20.10. Registro de mudanças — 08/12/2026

- Atualizado o cabeçalho e a fase mais recente incorporada.
- Confrontados os handoffs atualizados do Desenvolvedor, Testador e a
  versão anterior deste handoff.
- Incorporados os resultados de A e B, hashes, proveniência, pareceres e
  limitações sem apagar o histórico da primeira reprovação de B.
- Consolidada a aprovação das decisões P-01 a P-07.
- Atualizada a sequência A/B/C, distinguindo a proposta histórica da
  execução já realizada e da etapa C ainda não iniciada.
- Reafirmada a pendência de comprovação explícita de `DM`/`ADM`, CPU
  Emulator oficial, cobertura exaustiva e validação independente Windows.
- Nenhuma implementação, alteração de código, build, teste ou operação
  Git foi realizada pelo Analista.


## 21. Atualização analítica após homologação dos Incrementos B e C — 08/12/2026

### 21.1. Finalidade e fontes confrontadas

Esta seção complementa a fotografia histórica da seção 20, que foi redigida antes da conclusão do Incremento C e antes da decisão formal do responsável sobre B e C. A seção 20 permanece preservada como registro histórico; nos pontos de estado atual, esta seção 21 prevalece.

Foram confrontados:

- handoff anterior do Analista: `JackCompiler_Handoff_Analista_Atualizado_2026-12-08.md` (versão de 1.881 linhas, anterior à homologação de B/C);
- handoff do Desenvolvedor: `desenvolvedor(20261208-193351).md`;
- handoff do Testador: `testador(20261208-193352).md`, especialmente as seções 18 e 19;
- comunicação posterior do responsável, registrada no contexto desta conversa, confirmando a homologação formal de B e C em 08/12/2026.

O Analista não executou novamente os testes, não inspecionou o checkout local, não comparou os ZIPs por conta própria e não realizou operações Git. Os resultados abaixo são consolidação documental com proveniência atribuída ao Desenvolvedor, ao Testador e ao responsável.

### 21.2. Estado consolidado dos incrementos

| Incremento | Implementação reportada | Parecer técnico independente | Decisão do responsável | Estado atual registrado pelo Analista |
|---|---|---|---|---|
| A — parser/codificação sem símbolos | Concluída e incorporada como base dos incrementos posteriores | **INCONCLUSIVO para homologação integral** | Não há homologação isolada registrada | Base implementada; não declarar homologação isolada |
| B — tabela de símbolos e duas passagens | Concluída após correção DEF-B-001 | **APROVADO** para o snapshot corrigido | **HOMOLOGADO em 08/12/2026** | Homologado no snapshot identificado abaixo |
| C — integração CLI e publicação segura | Concluída | **APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA** | **HOMOLOGADO em 08/12/2026**, com aceitação expressa de `OBS-C-002-TOCTOU` | Homologado no snapshot identificado abaixo, mantendo a ressalva |

A decisão de homologação é do responsável. Não deve ser atribuída ao Testador nem usada para reescrever seus pareceres técnicos. A aprovação técnica e a homologação formal são registros diferentes e coexistentes.

### 21.3. Incremento B — resultado e identidade do snapshot

O Testador reavaliou o snapshot corrigido após a identificação de `DEF-B-001`, que consistia na remoção indevida de whitespace interno em identificadores. Na primeira avaliação, o snapshot original foi reprovado por esse defeito. A reavaliação do novo snapshot não reproduziu o problema: operandos A e labels com espaços/tabs internos foram rejeitados sem emissão Hack, enquanto whitespace externo/estrutural dos casos previstos continuou aceito.

Identidade do snapshot corrigido homologado:

- Arquivo: `JackCompiler_IncrementoB_DEF-B-001_correcao_snapshot(1).zip`.
- SHA-256: `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`.
- Ambiente independente: Debian GNU/Linux 13 x86_64, GCC 14.2.0, CMake 3.31.6.
- Configuração e build: PASS.
- CTest: 6/6 PASS.
- Comparações binárias disponíveis: `Add.hack`, `Max.hack` e `Rect.hack` idênticos às referências; `MaxL`/`Max`, `RectL`/`Rect` e `PongL`/`Pong` equivalentes conforme os materiais disponíveis.
- Parecer do Testador: **APROVADO**, limitado ao snapshot, ambiente e casos exercitados.
- Decisão posterior do responsável: **HOMOLOGADO em 08/12/2026**.

Limitações que permanecem: avaliação independente Windows não executada para B; CPU Emulator oficial não executado; referência oficial `Pong.hack` indisponível; cobertura exaustiva das combinações de gramática e das tabelas C não demonstrada. O handoff do Testador não apresenta evidência específica identificável de execução dos aliases `DM` e `ADM`; portanto, o Analista mantém esse ponto como **evidência não localizada**, sem inferir que a implementação esteja incorreta e sem reabrir B automaticamente.

### 21.4. Incremento C — integração CLI, correções e resultado independente

O Incremento C integrou o Assembler ao executável `jack_cli` por meio do comando:

```text
jack_cli --assemble caminho/Programa.asm
```

A saída `.hack` é produzida no mesmo diretório e com o mesmo nome-base. O escopo preserva os fluxos `--compile` e `--translate`, o menu interativo e a separação entre core C++17 independente de Qt, CLI independente de Qt e GUI Qt. Não houve criação de executável ou repositório separado para o Assembler.

A avaliação independente original identificou problemas na validação de argumentos excedentes em `--help` e no tratamento de caminhos Unicode de `--compile` no Windows. Ambos foram corrigidos e reavaliados. O parecer final do Testador para o snapshot corrigido é **APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA**.

Identidade do snapshot corrigido homologado:

- Arquivo: `JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002_snapshot.zip`.
- SHA-256: `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`.
- Linux: build PASS; CTest 8/8 PASS.
- Windows: build PASS; CTest 9/9 PASS, com execução relatada pelo responsável e transcrição de console fornecida ao Testador; os logs brutos não foram anexados ao pacote do Testador.
- `OBS-C-001` (`--help` com argumentos excedentes): corrigido e validado.
- `OBS-C-002-UNICODE` (caminhos/conteúdo Unicode em `--compile` no Windows): corrigido e validado.
- `OBS-C-002-TOCTOU` (janela potencial na reserva/abertura do temporário no Publisher Windows): permanece como observação estática residual. Os testes de Publisher passaram, mas não houve teste de estresse que demonstre a inexistência absoluta da janela.
- `OBS-C-003`: problema do script auxiliar de avaliação, não defeito do produto.

O responsável homologou C em 08/12/2026 aceitando expressamente `OBS-C-002-TOCTOU`. A aceitação não significa que o risco foi corrigido, eliminado ou considerado inexistente. Também não significa que CPU Emulator, GUI Qt, falhas físicas reais de disco/flush/fsync/close ou estresse TOCTOU tenham sido testados.

### 21.5. Ressalvas e limites de evidência que permanecem

Os pontos abaixo permanecem como limitações de evidência ou validações não executadas. Não devem ser convertidos em defeitos confirmados sem reprodução:

1. **CPU Emulator oficial:** não executado nas avaliações independentes A/B/C aqui consolidadas.
2. **`Pong.hack` oficial:** não estava disponível para comparação; houve comparação de equivalência `PongL.asm`/`Pong.asm` nos materiais disponíveis, não comparação com referência oficial `.hack`.
3. **`DM` e `ADM`:** requisito acadêmico conhecido, mas a evidência específica de teste não foi localizada no handoff do Testador. Solicitar confirmação documental ao Testador, se o responsável considerar necessário antes do release.
4. **GUI Qt:** fora do escopo das avaliações do Assembler; builds de avaliação foram configurados sem GUI (`BUILD_GUI=OFF`).
5. **Falhas físicas de armazenamento:** falhas reais de disco, flush, fsync e close não foram executadas; testes simulados/injetados não equivalem a falhas físicas.
6. **TOCTOU:** não houve estresse concorrente suficiente para eliminar a incerteza; o risco foi aceito pelo responsável para homologação de C.
7. **Cobertura exaustiva:** não foi demonstrada cobertura exaustiva de todas as combinações `comp`, `dest` e `jump`, nem de toda a gramática.
8. **Windows independente em B:** não executado pelo Testador; não confundir com builds/testes Windows relatados pelo responsável para C.
9. **Fixtures no snapshot C corrigido:** o Testador relata que fixtures Nand2Tetris ausentes no ZIP corrigido foram complementados somente na cópia isolada de avaliação Linux. Não declarar que o ZIP, isoladamente, continha todos os fixtures para `assembler_tests`.

Essas limitações não invalidam automaticamente as homologações já decididas. Qualquer validação complementar deve ser delimitada pelo responsável e não implica reabrir os incrementos homologados.

### 21.6. Estado da frente Assembler e recomendações do Analista

Do ponto de vista de requisitos e implementação reportada, os três incrementos previstos foram concluídos. B e C receberam homologação formal do responsável. A foi incorporado como base de B/C, mas não possui homologação isolada; seu parecer independente permanece inconclusivo para homologação integral.

O Analista recomenda:

- considerar concluída a implementação funcional do Assembler na CLI, dentro do escopo A/B/C e das limitações documentadas;
- não abrir nova tarefa de implementação nem reabrir B/C sem justificativa técnica objetiva e decisão do responsável;
- manter `OBS-C-002-TOCTOU` explícito em documentação e materiais de release;
- solicitar ao Testador apenas a confirmação pontual da evidência de `DM`/`ADM`, se isso for condição definida pelo responsável; não repetir automaticamente a avaliação integral;
- transferir a próxima frente para consolidação documental e preparação do primeiro release;
- manter separados encerramento técnico, preparação de release, autorização de versionamento Git e publicação efetiva.

A recomendação de encerramento técnico não deve ser apresentada como decisão administrativa já formalizada, a menos que o responsável a confirme expressamente. A homologação de B/C, por si só, não confirma encerramento administrativo, commit, push, tag, release ou publicação de binários.

### 21.7. Próximas responsabilidades e dependências

1. **Responsável pelo projeto:** confirmar se aceita as lacunas restantes (`DM`/`ADM`, CPU Emulator e outras limitações) como restrições documentadas para o primeiro release e se declara formalmente encerrada a frente Assembler.
2. **Testador:** se solicitado, confirmar se `DM` e `ADM` foram efetivamente exercitados na avaliação de B ou C e registrar a evidência sem atribuir ao relatório uma execução que não ocorreu.
3. **Arquiteto de Documentação:** conferir o estado atual dos documentos oficiais (`README.md`, arquitetura, testes, manual CLI, instalação/compilação e demais documentos aplicáveis), incorporar o Assembler e os resultados A/B/C, preservar a ressalva TOCTOU e alinhar os handoffs. O Analista não afirma que esses documentos já foram atualizados nem que o Arquiteto aceitou a transferência.
4. **Desenvolvedor/responsável:** preparar, quando autorizado, os artefatos e instruções de distribuição; não presumir que o snapshot homologado já corresponde ao checkout atual.
5. **GitKeeper:** somente após autorização explícita, verificar branch, working tree, histórico, identidade do snapshot e preparar proposta de commit/tag/publicação. Nenhuma operação Git está confirmada nesta atualização.
6. **Responsável:** aprovar os materiais finais e autorizar separadamente qualquer publicação.

### 21.8. Registro de proveniência e mudanças desta atualização

- Desenvolvedor: `desenvolvedor(20261208-193351).md`, seções 3 a 7, para implementação, hashes, correções, builds, estado operacional e distinções de homologação.
- Testador: `testador(20261208-193352).md`, seção 18, para reavaliação independente de B; seção 19, para avaliação independente de C, limitações e parecer.
- Responsável: comunicação de 08/12/2026 confirmando homologação formal de B e C, com aceitação explícita da ressalva TOCTOU em C.
- Analista: consolidação de requisitos, estados, decisões, ressalvas, recomendações e responsabilidades. Nenhuma execução de código, build, teste ou operação Git foi realizada pelo Analista.

**Registro de atualização:** esta seção corrige o estado futuro descrito na seção 20.7–20.10 sem apagar os registros históricos. Em particular, o texto anterior que indicava C como não iniciado e B como pendente de homologação deve ser interpretado apenas como fotografia anterior à conclusão e à decisão do responsável em 08/12/2026.
