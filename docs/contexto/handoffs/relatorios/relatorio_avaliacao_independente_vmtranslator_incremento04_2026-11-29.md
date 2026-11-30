# Relatório de Avaliação Independente --- JACK Compiler

## VMTranslator / Parte 2 / Incremento 04 --- `call` e `return`

**Data da avaliação:** 29/11/2026\
**Responsável pela avaliação:** Testador independente\
**Parecer:** **REPROVADO**\
**Escopo:** Incremento 04, preservação dos incrementos anteriores e
regressões explicitamente solicitadas.

------------------------------------------------------------------------

## 1. Resumo executivo

A implementação do Incremento 04 compila em ambiente independente Linux.
A suíte CTest executada pelo Testador passou **5/5**, incluindo o novo
teste funcional. Os dois cenários funcionais da especificação também
foram executados pelo Testador com Assembly efetivamente produzido pelo
`VMTranslator`, usando um emulador independente de CPU Hack. Os
resultados numéricos, as capturas de `ARG`, `LCL` e `SP`, os cinco
frames recursivos e o desenrolamento LIFO foram confirmados.

A revisão estática confirma que os protocolos de `call` e `return`, o
planejamento dos endereços de retorno, a reserva `GLOBAL$ret.0`, a
validação de `nArgs`, a aceitação de chamadas externas e a rejeição de
`return` no contexto global estão, em geral, implementados conforme os
contratos examinados.

Entretanto, foi reproduzido um defeito: **uma função cujo nome válido é
exatamente `GLOBAL` é tratada como se não houvesse função corrente**. O
Parser aceita `function GLOBAL 0`, mas a pré-análise rejeita o `return`
seguinte como se estivesse no contexto global. A especificação não
reserva nem exclui o nome `GLOBAL` da gramática de símbolos de função.
Portanto, a implementação rejeita uma unidade VM válida e viola o
contrato de `return` dentro de função.

Como há defeito funcional confirmado em requisito obrigatório, o parecer
é **REPROVADO**. A aprovação dos testes automatizados e dos cenários
funcionais não elimina essa não conformidade.

## 2. Identificação, integridade e proveniência

### 2.1 Pacote do Incremento 04

Arquivo recebido:
`JackCompiler_VMTranslator_Parte2_Incremento04_Call_Return(1).zip`

SHA-256 calculado:

``` text
b94b09afa1b952824981347a62e5ed21cf154c137a6247f215912c67303acd66
```

O hash coincide com o informado na solicitação. O pacote contém os nove
itens abaixo:

  -------------------------------------------------------------------------------------------
  Caminho                                                 Papel
  ------------------------------------------------------- -----------------------------------
  `INCREMENTO_04_README.txt`                              instruções e limites da entrega

  `CMakeLists.txt`                                        registro do driver e do teste
                                                          funcional

  `core/include/jack/vmtranslator/assemblycodewriter.h`   interface e contexto do Writer

  `core/src/vmtranslator/assemblycodewriter.cpp`          emissão de `call` e `return`

  `core/src/vmtranslator/vmtranslator.cpp`                pré-análise e emissão planejada

  `tests/vmtranslator_tests.cpp`                          testes unitários e de integração

  `tests/vmtranslator_functional_driver.cpp`              geração dos fixtures funcionais

  `tests/vmtranslator_functional_tests.py`                emulador/teste funcional fornecido
                                                          na entrega

  `docs/contexto/handoffs/desenvolvedor.md`               handoff do Desenvolvedor
  -------------------------------------------------------------------------------------------

O Parser não foi alterado pelo pacote do Incremento 04. A revisão
confirmou que o caminho de parsing de `call` reutiliza a validação
numérica já existente.

### 2.2 Base de código utilizada

O handoff do Desenvolvedor identifica como base `source(4).zip`,
SHA-256:

``` text
e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552
```

Esse arquivo específico não estava entre os materiais disponíveis nesta
avaliação. Para compilar e testar o incremento, o Testador reconstruiu
uma cópia de avaliação a partir dos materiais anteriores disponíveis:

  ---------------------------------------------------------------------------------------------------------------------------------------
  Material                                                           SHA-256
  ------------------------------------------------------------------ --------------------------------------------------------------------
  `solicitacao(3).zip` --- checkout-base anterior                    `2749245657434f02534d9e57417642ddf38157e55bfe985292125e7ddeb2fe0f`

  `JackCompiler_VMTranslator_Parte2_Incremento03_Functions(1).zip`   `84b573bc04ffa33c509b64977c6907a74935a85c6b081b1e6f4c707c4dbae51f`

  pacote do Incremento 04                                            `b94b09afa1b952824981347a62e5ed21cf154c137a6247f215912c67303acd66`
  ---------------------------------------------------------------------------------------------------------------------------------------

A aplicação foi feita nesta ordem: checkout-base, overlay do Incremento
03 e overlay do Incremento 04. Nenhum arquivo original foi alterado. O
manifesto determinístico dos 154 arquivos da árvore-fonte reconstruída
tem SHA-256:

``` text
2213ca377452eb639786d802ab74fbe6aae8e1443e414628274fe7d8afefef3f
```

**Limitação de proveniência:** não foi possível comparar a árvore
reconstruída byte a byte com o `source(4).zip` identificado no handoff
do Desenvolvedor, pois esse ZIP não foi fornecido nesta etapa. O build
independente comprova a compilação da árvore reconstruída e do overlay
recebido, não a identidade integral com aquele snapshot ausente.

### 2.3 Build Windows recebida

Arquivo: `build-cli(2).zip`\
SHA-256:

``` text
4e77f05835985a6841c6072f1659e96b40e6d2d67317f2cc9e35d08c3af7312b
```

O `LastTest.log` interno registra **5 testes**, não os seis testes
indicados na solicitação para `build-inc04`. Também não contém
`vmtranslator_functional_driver.exe` nem o teste
`vmtranslator_functional_tests`. O diretório de build é `build-cli`, e o
registro de execução é das 04:33.

Assim, esse arquivo não corrobora a execução Windows 6/6 descrita na
solicitação. O resultado Windows 6/6 permanece classificado como
**evidência fornecida pelo responsável**, sem reprodução independente
pelo Testador e sem correspondência demonstrada com o ZIP de build
recebido.

### 2.4 Divergência documental de aprovação

A solicitação atual e o handoff do Desenvolvedor tratam as seis decisões
DEC-INC04-01 a DEC-INC04-06 como aprovadas. Já o artefato da
especificação consolidada v2 localizado no contexto documental ainda
contém a caixa de aprovação formal desmarcada e classifica as decisões
como aprovadas em princípio, com formalização pendente.

Para esta avaliação, os seis contratos foram tratados como critérios
normativos, conforme a solicitação mais recente do responsável. A
divergência de estado documental fica registrada para reconciliação, mas
não foi usada para flexibilizar os testes.

## 3. Ambiente e metodologia

### 3.1 Ambiente independente

-   Sistema: Linux.
-   Compilador: GNU GCC 14.2.0.
-   CMake: 3.31.6.
-   Python: 3.13.5.
-   Padrão C++: C++17.
-   GUI: desabilitada.

### 3.2 Configuração e build

Configuração:

``` bash
cmake -S <checkout> -B build-tester \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
```

Build:

``` bash
cmake --build build-tester --target \
  jack_cli vmtranslator_tests vmtranslator_functional_driver \
  assemblypublisher_tests comparadorxml_regression_tests -j2
```

Todos os alvos solicitados foram compilados com sucesso.

### 3.3 CTest

Comando:

``` bash
ctest --test-dir build-tester --output-on-failure
```

Resultado independente:

  Teste                              Resultado
  ---------------------------------- -----------
  `comparadorxml_regression_tests`   PASS
  `vmtranslator_tests`               PASS
  `vmtranslator_functional_tests`    PASS
  `vmtranslator_cli_integration`     PASS
  `assemblypublisher_tests`          PASS

**Resultado: 5/5 PASS, 0 falhas.**

O teste `assemblypublisher_windows_tests` é específico de Windows e não
foi executado na build Linux.

### 3.4 Procedimento

1.  Conferência do hash e inventário do pacote incremental.
2.  Reconstrução temporária da base com os incrementos anteriores
    disponíveis.
3.  Inspeção estática dos arquivos alterados e dos contratos do Parser.
4.  Configuração, compilação e CTest independentes.
5.  Execução dos fixtures funcionais da especificação, traduzidos pela
    API `VMTranslator::translateUnit()`.
6.  Execução do Assembly em um emulador independente de CPU Hack
    implementado separadamente para esta avaliação.
7.  Testes de regressão Jack → VM com Project 11.
8.  Reprodução isolada do defeito de contexto `GLOBAL`.

Não foram alterados arquivos de produção, realizados commits, tags,
releases ou operações Git.

## 4. Revisão estática

### 4.1 Parser e validação de `nArgs`

O Parser não foi modificado no Incremento 04. A revisão confirmou que
`function` e `call` compartilham o caminho de validação numérica:

-   `std::from_chars`, base decimal;
-   consumo integral do token;
-   rejeição de conversão inválida ou fora do intervalo;
-   aceitação de 0 a 32767;
-   rejeição de negativos, não numéricos, ausentes, excedentes e valores
    acima do limite;
-   `+1` rejeitado;
-   estado de erro terminal persistente.

A matriz INC04-PAR-01 a INC04-PAR-12 está representada nos testes
adicionados. A validação não foi duplicada no Writer.

### 4.2 Protocolo `call`

`AssemblyCodeWriter::writeCall()` executa a sequência exigida:

1.  empilha o endereço de retorno;
2.  empilha LCL;
3.  empilha ARG;
4.  empilha THIS;
5.  empilha THAT;
6.  calcula `ARG = SP - 5 - nArgs`;
7.  define `LCL = SP`;
8.  salta para o nome original da função chamada;
9.  declara o label de retorno imediatamente após o salto.

A ordem dos quatro segmentos salvos está correta e o label de retorno é
emitido imediatamente depois do salto.

### 4.3 Protocolo `return`

`AssemblyCodeWriter::writeReturn()`:

-   preserva `endFrame=LCL` em R13;
-   lê `*(endFrame-5)` e preserva `retAddr` em R14 antes de escrever em
    `*ARG`;
-   desempilha o valor de retorno para `*ARG`;
-   define `SP=ARG+1`;
-   restaura THAT, THIS, ARG e LCL, nessa ordem;
-   salta usando o endereço preservado em R14.

A sequência estática corresponde ao protocolo normativo. Os testes
funcionais também exercitaram o caso de zero argumentos, no qual a
preservação antecipada de `retAddr` é essencial.

### 4.4 Pré-análise, símbolos e emissão

A implementação:

-   parseia todos os arquivos antes de iniciar a emissão;
-   reinicia o contexto de função em `GLOBAL` a cada arquivo;
-   mantém um contador de endereços de retorno global à unidade;
-   usa `makeReturnAddressSymbol()` para formar os nomes;
-   associa o endereço planejado ao índice concreto do comando `call`;
-   emite o endereço previamente planejado, sem recalcular o contador no
    Writer;
-   consome o candidato `GLOBAL$ret.0` sem atribuí-lo a uma chamada
    comum em contexto global;
-   rejeita a definição/materialização de `GLOBAL$ret.0`;
-   detecta colisões entre endereços planejados, funções, labels
    qualificados e símbolos `static`;
-   permite destinos externos de `call` sem declaração local;
-   rejeita `return` no contexto identificado como `GLOBAL` antes da
    emissão.

A leitura integral e a pré-análise antecedem
`writer_.beginTranslation()` e a emissão, preservando a ausência de
saída parcial para erros de parsing e pré-análise.

### 4.5 Arquitetura e limites

-   O Parser e sua API pública foram preservados.
-   `jack_core` continuou compilando sem dependência de Qt.
-   `VMWriter`, `SymbolTable`, `VMCodeGenerator` e `AssemblyPublisher`
    não foram alterados pelo pacote do Incremento 04.
-   `translateFile()` continua sem traduzir os comandos da Parte 2; a
    implementação usa `translateUnit()`, conforme o escopo.
-   A CLI não foi integrada a `translateUnit()`, bootstrap e `Sys.init`
    continuam fora do incremento.

A ausência dessas funcionalidades não foi classificada como defeito,
pois estão reservadas a incrementos posteriores.

## 5. Testes funcionais independentes do Assembly

A especificação exige executar o Assembly produzido, não apenas
inspecioná-lo ou interpretar VM. O Testador executou os dois fixtures
normativos em um emulador independente de CPU Hack, implementado em
Python 3.13.5. O emulador faz montagem de símbolos/labels, execução de
instruções A e C Hack, ALU de 16 bits, destinos e saltos, e permite
capturar PC, SP, LCL, ARG, THIS e THAT.

Os arquivos VM foram transcritos dos fixtures da especificação, com
labels de captura C0--C5 adicionados nos pontos definidos. O Assembly
foi gerado pelo `VMTranslator` compilado nesta avaliação.

### 5.1 INC04-FUNC-01 --- chamada aninhada e restauração de frame

**Resultado: PASS.**

Hashes:

  --------------------------------------------------------------------------------------------------------
  Artefato                            SHA-256
  ----------------------------------- --------------------------------------------------------------------
  VM de entrada                       `816c59b5239671d3daa7ca18a048926a29f955b349e83985635662af3b3e293e`

  Assembly produzido                  `9e238d7bc5b2f23f0a2270d5c81269abb6030e8ee903358b39ffc40c8f7b438a`
  --------------------------------------------------------------------------------------------------------

Estado inicial do harness: SP=256, LCL=261, ARG=256, THIS=77, THAT=88.
ARG₀ e LCL₀ foram registrados para comparação.

Capturas diretas:

  --------------------------------------------------------------------------------------------
  Ponto                                ARG          LCL           SP         THIS         THAT
  --------------------------- ------------ ------------ ------------ ------------ ------------
  C0 --- antes de                      256          261          258           77           88
  `call Worker.compute 2`                                                         

  C1 --- entrada de                    256          263          264           77           88
  `Worker.compute`, após                                                          
  local                                                                           

  C2 --- antes de                      256          263          265         1234         2345
  `call Helper.transform 1`                                                       

  C3 --- entrada de                    264          270          270         1234         2345
  `Helper.transform`                                                              

  C4 --- continuação após              256          263          265         1234         2345
  retorno interno                                                                 

  C5 --- continuação após              256          261          257           77           88
  retorno externo                                                                 
  --------------------------------------------------------------------------------------------

Verificações adicionais:

-   `temp0..temp6` (RAM\[5..11\]): `23, 1, 1, 1, 1, 1, 1`;
-   resultado retornado em RAM\[256\] no ponto C5: `23`;
-   THIS e THAT foram restaurados nos dois níveis;
-   ARG e LCL foram restaurados aos valores do frame chamador;
-   SP assumiu os valores exigidos em C0--C5.

Todos os valores observados coincidiram com os esperados.

### 5.2 INC04-FUNC-02 --- recursão com cinco ativações

**Resultado: PASS.**

Hashes:

  --------------------------------------------------------------------------------------------------------
  Artefato                            SHA-256
  ----------------------------------- --------------------------------------------------------------------
  VM de entrada                       `87ebdda62f7d9a517c159e9d367dd9515bce6ab776675166e9ce3261ff4ed37f`

  Assembly produzido                  `6df78ff7d7471772827d80a49df517061ac8b0374fbaab63d7ed9b5142f3d396`
  --------------------------------------------------------------------------------------------------------

Foram observadas cinco entradas simultâneas em `Rec.sum`, com frames
distintos:

    Ativação   LCL   ARG   SP na entrada
  ---------- ----- ----- ---------------
           1   262   256             262
           2   270   264             270
           3   278   272             278
           4   286   280             286
           5   294   288             294

O endereço de retorno da chamada inicial foi armazenado no frame
inicial; as quatro ativações recursivas armazenaram o endereço da mesma
ocorrência estática `Rec.sum$ret.1` em slots próprios. O trace observou
as continuações recursivas na ordem LIFO, com LCL:

``` text
286 → 278 → 270 → 262
```

Em seguida, o controle alcançou `Test.main$ret.0`, com LCL=261, ARG=256
e SP=257.

Verificações finais:

-   `temp0..temp3` (RAM\[5..8\]): `0, 5, 5, 10`;
-   cinco ativações simultâneas;
-   cinco valores LCL distintos;
-   cinco retornos concluídos;
-   profundidade final zero;
-   resultado final 10;
-   execução alcançou `TEST_END`.

Todos os critérios funcionais foram atendidos.

### 5.3 Natureza da evidência funcional

O emulador usado nesta avaliação foi implementado separadamente pelo
Testador e executou as instruções Assembly geradas. Não foi o Hack CPU
Emulator oficial. A especificação admite harness independente de
execução Hack, desde que a semântica e o procedimento sejam
documentados. O código do emulador, os fixtures, os Assembly e os logs
estão preservados no pacote de evidências associado ao relatório.

## 6. Testes adicionais e regressões

### 6.1 Teste de contexto `GLOBAL` --- defeito reproduzido

Entrada:

``` vm
function GLOBAL 0
return
```

O Parser aceita o primeiro comando como `Function`, símbolo `GLOBAL`,
contagem 0. Entretanto, `VMTranslator::translateUnit()` retorna falha ao
analisar o `return`:

``` text
Comando 'return' não é permitido fora de uma função (contexto GLOBAL).
Input.vm:2:1
```

Nenhum Assembly é emitido.

A causa está no uso do mesmo valor textual `"GLOBAL"` para representar
tanto a ausência de função corrente quanto uma função cujo nome legítimo
seja `GLOBAL`. A linha que atualiza o contexto aceita o nome original da
função, mas a verificação posterior usa igualdade textual com o
sentinela para concluir que não há função declarada.

A especificação define nomes de função pela gramática de símbolo Hack:

``` regex
[A-Za-z_.$:][A-Za-z0-9_.$:]*
```

`GLOBAL` satisfaz a gramática e não aparece entre os nomes/convenções
reservados. Portanto, não há base normativa para rejeitá-lo como nome de
função.

### 6.2 Project 11 --- regressão Jack → VM

O Testador compilou os seis diretórios oficiais com o `jack_cli` da
build independente:

-   Seven;
-   ConvertToBin;
-   Square;
-   Average;
-   Pong;
-   ComplexArrays.

Resultado: **6/6 diretórios compilados; 11/11 arquivos VM gerados**.

Os 11 arquivos gerados foram comparados byte a byte com os artefatos VM
correspondentes embutidos em `build-cli(2).zip`. Resultado: **11/11
idênticos**. Isso constitui uma verificação de regressão do fluxo Jack →
VM em relação aos artefatos previamente fornecidos, não uma comparação
com saídas oficiais independentes do compilador Nand2Tetris.

### 6.3 Outras regressões

-   Incrementos 01, 02 e 03: suíte `vmtranslator_tests` aprovada.
-   VMTranslator Parte 1: testes de aritmética, lógica, memória e static
    presentes na suíte passaram.
-   Comparador XML: `comparadorxml_regression_tests` PASS.
-   AssemblyPublisher: `assemblypublisher_tests` PASS.
-   Integração CLI existente: `vmtranslator_cli_integration` PASS.
-   `jack_cli --help`: executado pelo Testador, código de saída 0.
-   Integração final da CLI com `translateUnit()` não foi testada nem
    exigida nesta etapa, pois pertence ao Incremento 06.

## 7. Defeito encontrado

### DEF-INC04-01 --- Função válida chamada `GLOBAL` é confundida com o contexto global

-   **Gravidade:** Média.
-   **Componente:** `core/src/vmtranslator/vmtranslator.cpp`.
-   **Requisitos relacionados:** DEC-INC04-04; seções 4.2, 5.6 e 6.3 da
    especificação.
-   **Cenário de reprodução:**

``` vm
function GLOBAL 0
return
```

-   **Resultado esperado:** o Parser aceita a declaração; a pré-análise
    reconhece que existe uma função corrente chamada `GLOBAL`; o
    `return` é permitido e traduzido.
-   **Resultado observado:** o Parser aceita a declaração, mas a
    pré-análise rejeita o `return` como se ainda estivesse fora de
    qualquer função.
-   **Evidência:** reprodução independente com `VMParser` e
    `VMTranslator::translateUnit()`. Diagnóstico em `Input.vm:2:1`;
    saída Assembly vazia.
-   **Localização no código:** em `vmtranslator.cpp`, o contexto recebe
    `currentFunction = *command.symbol` ao encontrar `function`; depois,
    o `return` é rejeitado quando `currentFunction == "GLOBAL"`. A mesma
    string representa dois estados semânticos diferentes.
-   **Impacto:** uma unidade VM válida com função de nome `GLOBAL` não
    pode utilizar `return`. A implementação viola o contrato de que
    `return` é permitido quando existe função declarada no arquivo.
-   **Recomendação objetiva:** distinguir o estado "nenhuma função
    declarada no arquivo corrente" do nome da função, sem depender
    exclusivamente da comparação textual com `"GLOBAL"`.
    Alternativamente, só se o responsável decidir alterar a gramática,
    declarar `GLOBAL` como nome proibido e fazer o Parser rejeitá-lo
    explicitamente; essa proibição não consta na especificação atual e
    não deve ser presumida pelo Testador.

Nenhuma correção foi aplicada pelo Testador.

## 8. Ressalvas e limitações de evidência

1.  **Base exata:** o `source(4).zip` citado no handoff do Desenvolvedor
    não foi fornecido. A avaliação independente usou a reconstrução
    documentada a partir do checkout-base anterior e dos overlays dos
    Incrementos 03 e 04.
2.  **Windows:** a solicitação informa build e CTest 6/6 pelo
    responsável. O ZIP de build recebido não corresponde a esse
    conjunto: seu log registra 5 testes e não inclui o driver/teste
    funcional do Incremento 04. Não houve execução Windows independente.
3.  **Emulador:** os cenários foram executados em emulador independente
    de CPU Hack, não no Hack CPU Emulator oficial. A semântica de
    execução e os traces estão documentados e preservados.
4.  **CLI:** a integração definitiva com `translateUnit()` continua fora
    do escopo do Incremento 04.
5.  **Bootstrap:** não foi implementado nem testado como funcionalidade;
    `GLOBAL$ret.0` foi verificado como reservado.
6.  **Formalização da especificação:** a solicitação e o handoff do
    Desenvolvedor declaram aprovação das decisões, enquanto a cópia v2
    consultada ainda registra formalização pendente.

As limitações 1, 2, 3 e 6 são ressalvas de
proveniência/ambiente/documentação. A limitação 4 e a exclusão 5 são
fronteiras deliberadas de escopo. **DEF-INC04-01 é defeito funcional
confirmado**, não mera ressalva.

## 9. Parecer final

**REPROVADO**

A implementação atende aos protocolos `call` e `return` nos cenários
funcionais executados, passa a suíte independente Linux 5/5, preserva os
incrementos anteriores nos testes executados e demonstrou corretamente
chamadas aninhadas e recursão com cinco frames.

Apesar disso, foi confirmado o defeito DEF-INC04-01: a função válida
`GLOBAL` é confundida com a ausência de função corrente e não pode
executar `return`. Como a especificação não reserva esse identificador e
exige que o contexto seja atualizado para o nome original da função, a
não conformidade impede aprovação.

O parecer não invalida os resultados positivos de build, CTest e
execução funcional; apenas conclui que eles não cobrem esse caso válido.

### Recomendação de continuidade

1.  Encaminhar DEF-INC04-01 ao Desenvolvedor para correção mínima.
2.  Acrescentar teste de Parser/pré-análise para `function GLOBAL 0`
    seguido de `return`, além de teste para o contexto de labels/calls
    desse nome se o responsável mantiver `GLOBAL` permitido.
3.  Reexecutar CTest e os dois cenários funcionais após a correção.
4.  Solicitar a build Windows `build-inc04` efetivamente correspondente,
    com seis testes registrados, caso se deseje confirmar a evidência
    Windows.
5.  Reavaliar o pacote corrigido antes de o responsável decidir
    formalmente pelo encerramento.

O Incremento 04 não deve ser considerado encerrado com base neste
parecer. Nenhuma autorização para o Incremento 05 é concedida ou
presumida.

------------------------------------------------------------------------

## 10. Artefatos de evidência

Os materiais de reprodução estão reunidos em
`evidencias_vmtranslator_incremento04_2026-11-29.zip` e incluem:

-   `INC04-FUNC-01.vm` e `.asm`;
-   `INC04-FUNC-02.vm` e `.asm`;
-   logs de capturas C0--C5 e do trace de recursão;
-   `independent_hack_cpu_emulator.py`;
-   `execution_evidence.json`;
-   `ctest_linux.log`;
-   `project11_jack_vm_regression.txt`;
-   `DEF-INC04-01_GLOBAL_function_repro.txt`;
-   `spec_fixture_driver.cpp`, `generic_vm_driver.cpp` e
    `parser_global_probe.cpp`;
-   `project11_vm_manifest.sha256`;
-   `reconstructed_source_manifest.sha256`.

O Testador preservou os arquivos originais e não realizou operações Git.


------------------------------------------------------------------------

## 11. Reavaliação da correção DEF-INC04-01 — snapshot recebido

Data: 29/11/2026

### 11.1. Identidade e integridade do material

Foi recebido `source(4)(1).zip`, em `/mnt/data/source(4)(1).zip`.

- SHA-256 calculado: `8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`.
- O hash difere do SHA-256 documentado para o snapshot anterior `source(4).zip`: `e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552`.
- O ZIP contém 195 entradas (156 arquivos e 39 diretórios), não contém `.git` e passou na verificação estrutural (`ZipFile.testzip()` sem erro).
- A divergência de hash impede afirmar que este arquivo é byte a byte o `source(4).zip` anterior. Não foi presumida equivalência histórica.

### 11.2. Relação com o pacote corretivo

O snapshot recebido já contém a correção DEF-INC04-01. Os arquivos abaixo foram comparados byte a byte com os mesmos arquivos do pacote corretivo `JackCompiler_VMTranslator_Incremento04_Correcao_DEF-INC04-01(1).zip`:

- `core/src/vmtranslator/vmtranslator.cpp`: idêntico;
- `tests/vmtranslator_tests.cpp`: idêntico.

Logo, o patch não foi reaplicado. A árvore recebida representa um snapshot que já incorpora exatamente os dois arquivos corrigidos do pacote. A documentação `docs/contexto/handoffs/desenvolvedor.md` também contém a seção 17.11 sobre a correção.

### 11.3. Build e testes independentes

O Testador configurou o snapshot recebido em Linux com GCC 14.2.0 e CMake, com:

```bash
cmake -S . -B build-review \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON

cmake --build build-review --target \
  jack_cli vmtranslator_tests vmtranslator_functional_driver \
  assemblypublisher_tests comparadorxml_regression_tests -j2

ctest --test-dir build-review --output-on-failure
```

Configuração: PASS. Build dos cinco alvos: PASS.

CTest: **5/5 PASS**:
- `comparadorxml_regression_tests`;
- `vmtranslator_tests`;
- `vmtranslator_functional_tests`;
- `vmtranslator_cli_integration`;
- `assemblypublisher_tests`.

O teste unitário contém verificações explícitas para:
- aceitação de `function GLOBAL 0`, label `GLOBAL$LOOP`, chamada externa, `goto` e `return`;
- emissão do endereço de retorno `GLOBAL$ret.1`;
- rejeição de `return` em contexto global sem função;
- reinicialização do contexto no início de cada arquivo, rejeitando `return` global em arquivo posterior;
- ausência de emissão parcial nesses erros.

`vmtranslator_functional_tests` foi executado pelo CTest e passou. Esse alvo executa os cenários funcionais INC04-FUNC-01 e INC04-FUNC-02 por meio do driver e do emulador Hack independente já descritos na seção 8. Não se trata do Hack CPU Emulator oficial.

### 11.4. Evidência Windows

O responsável informou que a build Windows com GCC 13.1 e CTest **6/6 PASS** foi executada, incluindo a suíte funcional. Nesta reavaliação não foi disponibilizado `LastTest.log` nem transcrição integral que permita ao Testador conferir independentemente os seis registros. O resultado é preservado como **relato do responsável**, não como execução própria do Testador.

### 11.5. Avaliação da correção

A correção resolve o defeito identificado na avaliação anterior: a existência de uma função corrente passou a ser representada por `hasCurrentFunction`, separadamente do texto `currentFunction`. O estado é reiniciado por arquivo e ativado ao encontrar uma declaração `function`. A função chamada `GLOBAL` deixa, assim, de ser confundida com a sentinela do contexto global.

A revisão do diff em relação ao pacote corretivo confirma que a alteração é estreita e coerente com o defeito. Os testes independentes exercitam tanto a aceitação da função `GLOBAL` quanto a rejeição de `return` realmente global. A suíte funcional normativa também foi reexecutada e passou.

### 11.6. Parecer revisado

**APROVADO COM RESSALVAS**, para o snapshot recebido identificado pelo SHA-256 `8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`, no escopo do Incremento 04 e dos cenários efetivamente testados.

O defeito DEF-INC04-01 está corrigido e passou em regressão independente. Os dois cenários funcionais normativos passaram novamente. O parecer é com ressalvas porque:
1. o hash do ZIP recebido não corresponde ao hash do `source(4).zip` documentado anteriormente; portanto, não é possível afirmar identidade integral com aquela base histórica;
2. a validação Windows 6/6 foi relatada pelo responsável, mas o log integral não foi anexado nesta reavaliação;
3. os cenários funcionais foram executados em emulador Hack independente, não no Hack CPU Emulator oficial.

O parecer anterior **REPROVADO** fica substituído por este parecer revisado para o snapshot acima. A aprovação não certifica versões diferentes, não altera a proveniência da validação Windows e não amplia o escopo para bootstrap, integração CLI com `translateUnit()` ou Incremento 05. A decisão formal de encerramento e autorização da próxima etapa permanece com o responsável.

Nenhum arquivo de produção do usuário foi alterado pelo Testador. Nenhuma operação Git foi realizada.
