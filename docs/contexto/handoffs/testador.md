# Handoff --- Testador

**Projeto:** JackCompiler\
**Responsabilidade:** planejamento, execução e registro de testes,
avaliação de regressões e transferência do estado de validação.\
**Última atualização:** 07/12/2026\
**Fase mais recente registrada:** avaliação da VMTranslator Parte 1
(testes automatizados, publicação PUB-01 a PUB-14 e Project 07),
regressão funcional de referência do Project 11 no VM Emulator online e
consolidação do parecer favorável à Parte 1.

------------------------------------------------------------------------

## 1. Papel e limites

Planejar e executar testes do JackCompiler, registrar resultados
reproduzíveis e avaliar regressões.

O Testador não deve: - implementar ou alterar código de produção por
iniciativa própria; - modificar arquivos `.vm` gerados para contornar
defeitos; - atribuir ao JackCompiler comportamentos também reproduzidos
com o compilador oficial; - declarar aprovação além dos cenários
efetivamente examinados; - confundir testes unitários, integração,
processamento em lote e validação funcional; - reabrir investigações
encerradas sem novas evidências.

Alterações de produção devem ser conduzidas pelo Desenvolvedor. Questões
documentais devem ser encaminhadas ao Arquiteto de Documentação, sem
transferir a ele a atualização rotineira deste handoff.

## 2. Primeiro passo ao iniciar nova fase

Antes de qualquer atividade dependente do estado atual do projeto:

1.  Consultar o contexto e os registros de validação anteriores.
2.  Confirmar branch, commit e estado do repositório de trabalho.
3.  Examinar `docs/tecnico/testes.md`.
4.  Examinar `tests/inputs/validos` e `tests/inputs/invalidos`.
5.  Examinar a implementação vigente das opções 8 e 9 da CLI, se forem
    relevantes.
6.  Confirmar os comandos, ferramentas, dependências e targets de build
    no commit sob teste.
7.  Registrar diferenças entre o estado atual e o último handoff.

Não presumir que números de arquivos, funcionalidades, comandos ou
resultados históricos permanecem atuais sem reconfirmação.

## 3. Estado inicial histórico --- testes da CLI

O handoff original registrava, como estado conhecido a reconfirmar: - 8
arquivos `.jack` em `tests/inputs/validos`; - 9 arquivos `.jack` em
`tests/inputs/invalidos`; - opção 8 executando testes classificados e
comparando observado com esperado; - opção 9 processando arquivos
`.jack` de um diretório sem classificação prévia; - CMake sem
configuração de CTest.

**Situação:** esses dados são históricos. Não foram reconfirmados no
commit da fase VMCodeGenerator descrita abaixo. Não afirmar que
continuam atuais.

Limites que permanecem: - não confundir o teste funcional da opção 8 com
o processamento em lote da opção 9; - não declarar uma suíte CTest
inexistente sem inspecionar o CMake vigente; - registrar falhas reais e
preservar as evidências.

## 4. Histórico de validação --- componentes anteriores

### 4.1 SymbolTable --- teste unitário isolado

**Escopo:** dois escopos (`class` e `subroutine`), categorias `static`,
`field`, `argument`, `local`, indexação independente, reserva de
`argument 0` em métodos, reinicialização, precedência, duplicidade e
consulta de identificadores inexistentes.

**Comando informado:**

``` powershell
& "C:\Qt\Tools\mingw1310_64\bin\g++.exe" -std=c++17 -Wall -Wextra -Wpedantic `
  -I ".\core\include" `
  ".\tests\symboltable_test.cpp" `
  # demais fontes dependentes conforme a versão do teste
```

O comando acima é apenas indicativo do compilador e das opções
utilizados; não é uma linha de reprodução completa confirmada. Para
reprodução, consultar o arquivo de teste e a composição de fontes
vigente.

**Resultado fornecido pelo usuário:** - 8 casos aprovados; - 0
reprovados; - resultado reportado: 8/8 PASS.

**Limite:** não cobre VMWriter, VMCodeGenerator, análise semântica
completa nem execução de programas Project 11.

### 4.2 VMWriter --- teste unitário isolado

Foi preparado `tests/vmwriter_tests.cpp` como teste isolado, compilado
diretamente com a implementação de VMWriter.

**Comando efetivamente informado pelo usuário:**

``` powershell
Set-Location "E:\Projetos\Compiladores\compilador"
& "C:\Qt\Tools\mingw1310_64\bin\g++.exe" `
    -std=c++17 -Wall -Wextra -Wpedantic `
    -I ".\core\include" `
    ".\tests\vmwriter_tests.cpp" `
    ".\core\src\vm\vmwriter.cpp" `
    -o ".\build-cli\vmwriter_tests.exe"
& ".\build-cli\vmwriter_tests.exe"
```

**Resultado fornecido pelo usuário:** 14 casos aprovados, 0 reprovados.

Cobertura exercitada: push/pop e formatação, nove comandos
aritméticos/lógicos aceitos, rejeição de comando desconhecido,
label/goto/if-goto, call/function/return, restrições de segmentos e
índices, validação de nomes, quantidades negativas,
finalização/idempotência, escrita após finalização e falhas de
fluxo/flush.

**Limite:** a implementação observada aceita nove comandos
aritméticos/lógicos. Não presumir um décimo comando.

### 4.3 Build integrado CMake --- teste de integração

Ambiente informado: - Windows 11; - CMake 3.30.5 em
`C:\Qt\Tools\CMake_64\bin\cmake.exe`; - GCC 13.1.0 em
`C:\Qt\Tools\mingw1310_64\bin\g++.exe`; - MinGW Makefiles; - C++17; -
diretório de trabalho `E:\Projetos\Compiladores\compilador`.

Comandos:

``` powershell
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" -S . -B build-cli -DBUILD_GUI=OFF -G "MinGW Makefiles"
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" --build build-cli --target jack_core
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" --build build-cli --target jack_cli
```

**Resultado fornecido pelo usuário:** `jack_core` e `jack_cli`
compilados com sucesso.

**Limite:** sucesso de build não comprova correção funcional do
compilador.

## 5. Fase VMCodeGenerator --- integração e validação dos seis programas oficiais

### 5.1 Escopo

Validar a geração de arquivos VM pela CLI integrada e executar os
programas oficiais do Nand2Tetris Project 11 no VM Emulator. A validação
abrange os cenários exercitados pelos programas, não toda a linguagem
Jack nem todas as combinações possíveis de construções.

### 5.2 Versão, commit e proveniência

-   Repositório informado: `slovich/JackCompiler`.
-   Branch principal conhecida: `main`.
-   Checkout informado: `E:\Projetos\Compiladores\compilador`.
-   **Commit/hash:** não fornecido nem confirmado durante esta fase.
-   **Tag/release:** não fornecida nem confirmada.
-   **Versão exata do código-fonte examinado:** não identificada por
    hash; os resultados referem-se à versão local que o usuário compilou
    e executou durante a validação.

Não atribuir os resultados a um commit específico sem confirmação
posterior.

### 5.3 Ambiente e ferramentas

**Build e CLI:** - Windows 11; - CMake 3.30.5; - MinGW GCC 13.1.0; -
MinGW Makefiles; - C++17; - CLI `build-cli\jack_cli.exe`.

**Emulação:** - VM Emulator 2.5 desktop, instalado localmente no Windows
11; - emulador VM online oficial do Nand2Tetris, utilizado
posteriormente pelo desenvolvedor; - o ambiente desktop foi relatado
como executando Java 8 Update 513, JVM Client de 32 bits.

A informação sobre Java é descrição do ambiente, não diagnóstico causal.

### 5.4 Integração CLI/VM --- teste de integração

A CLI recebeu integração para aceitar:

``` text
jack_cli.exe --compile <arquivo.jack|diretorio> [--output <diretorio>]
jack_cli.exe compile <arquivo.jack|diretorio> [-o <diretorio>]
jack_cli.exe --help
```

Também foi informado que, sem argumentos, o menu interativo anterior
permanece disponível.

**Comandos executados pelo usuário:**

``` powershell
Set-Location "E:\Projetos\Compiladores\compilador"
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" -S . -B build-cli -DBUILD_GUI=OFF -G "MinGW Makefiles"
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" --build build-cli --target jack_cli
& ".\build-cli\jack_cli.exe" --help
& ".\build-cli\jack_cli.exe"
```

**Resultados fornecidos:** - configuração CMake concluída; - `jack_core`
e `jack_cli` compilados; - `--help` exibiu a sintaxe; - sem argumentos,
o menu interativo abriu e encerrou normalmente; - foi observada
corrupção visual de caracteres acentuados no terminal/help (problema de
apresentação/encoding ainda não diagnosticado).

### 5.5 Compilação dos programas oficiais --- teste de integração

Diretório dos fontes: `nand2tetris\projects\11`

Programas e arquivos: - Seven: `Main.jack`; - ConvertToBin:
`Main.jack`; - Square: `Main.jack`, `Square.jack`, `SquareGame.jack`; -
Average: `Main.jack`; - Pong: `Ball.jack`, `Bat.jack`, `Main.jack`,
`PongGame.jack`; - ComplexArrays: `Main.jack`.

Comando PowerShell utilizado:

``` powershell
$programas = @("Seven","ConvertToBin","Square","Average","Pong","ComplexArrays")
$raiz = ".\nand2tetris\projects\11"
$saidaBase = ".\build-cli\vm-output"
New-Item -ItemType Directory -Force -Path $saidaBase | Out-Null
$resultados = foreach ($programa in $programas) {
  $entrada = Join-Path $raiz $programa
  $saida = Join-Path $saidaBase $programa
  & ".\build-cli\jack_cli.exe" --compile $entrada --output $saida
  $codigo = $LASTEXITCODE
  $arquivosVM = @(Get-ChildItem -Path $saida -Filter "*.vm" -File -ErrorAction SilentlyContinue)
  [PSCustomObject]@{
    Programa=$programa
    CodigoSaida=$codigo
    ArquivosVM=$arquivosVM.Count
    Resultado=if($codigo -eq 0){"SUCESSO"}else{"FALHA"}
    DiretorioSaida=$saida
  }
}
$resultados | Format-Table -AutoSize
```

**Resultado fornecido pelo usuário:** - 6/6 diretórios compilados com
código de saída 0; - 11/11 arquivos VM gerados; - Seven: 1 arquivo; -
ConvertToBin: 1; - Square: 3; - Average: 1; - Pong: 4; - ComplexArrays:
1.

### 5.6 Inspeção textual dos arquivos VM

O conteúdo dos 11 arquivos foi fornecido em `Texto colado(7).txt`, 2.472
linhas de transcript/inventário, contendo os arquivos gerados. A
contagem consolidada dos arquivos VM foi de 2.396 linhas.

Foram examinados tamanho, contagem de linhas e conteúdo. A inspeção
superficial não encontrou erro textual óbvio que, isoladamente,
explicasse os problemas interativos. Essa inspeção não substitui
execução nem comprova correção da pilha, dos segmentos ou da semântica.

### 5.7 Validação funcional --- VM Emulator desktop

Os quatro programas seguintes foram executados pelo usuário no VM
Emulator 2.5 desktop e tiveram os resultados observados:

**Seven** - Saída observada: `7`. - A chamada `Math.multiply` e a
impressão por `Output.printInt` foram executadas. - Resultado: PASS no
cenário testado.

**Average** - Entradas: quantidade `3`; números `10`, `20`, `30`. -
Saída observada: `The average is 20`. - Resultado: PASS no cenário
testado.

**ComplexArrays** - Saídas observadas: - Teste 1: esperado 5, obtido
5; - Teste 2: esperado 40, obtido 40; - Teste 3: esperado 0, obtido 0; -
Teste 4: esperado 77, obtido 77; - Teste 5: esperado 110, obtido 110. -
Resultado: PASS nos cinco casos apresentados pelo programa.

**ConvertToBin** - Inicialmente, a execução sem inicializar a entrada em
`RAM[8000]` não produziu a saída esperada. Isso foi tratado como
preparação incompleta do teste, não como falha do compilador. - Após
definir `RAM[8000] = 8001`, o programa escreveu os 16 bits nas posições
`RAM[8001]` a `RAM[8016]`. - Representação binária de 8001:
`0001111101000001`. - Os 16 valores foram conferidos; os endereços 8001
a 8015 apareceram na captura e o usuário confirmou que o último endereço
8016 continha 0. - Resultado: PASS após inicialização correta da
entrada.

**Square --- desktop** - O quadrado foi desenhado. - O emulador indicava
visualmente o pressionamento de teclas. - Setas não movimentaram o
quadrado; X/Z não alteraram o tamanho. - Resultado histórico: falha
funcional observada no desktop. Posteriormente, a movimentação foi
aprovada no emulador online oficial; portanto, não usar a observação
desktop isoladamente para atribuir defeito ao compilador.

**Pong --- desktop** - A tela e a raquete foram desenhadas. - A bola
apareceu, desapareceu e voltou a aparecer em outra posição, mas não
apresentou movimento contínuo observável. - A raquete não respondeu aos
comandos, embora o emulador indicasse as teclas pressionadas. -
Resultado histórico: falha funcional observada no desktop.
Posteriormente, Pong foi aprovado no emulador online oficial; não
atribuir a ocorrência ao compilador sem evidência adicional.

### 5.8 Validação funcional adicional --- emulador online oficial

**Origem da evidência:** resultados relatados pelo desenvolvedor na
atualização de encerramento da implementação. Não foram reproduzidos
diretamente pelo Testador nesta conversa.

Resultados relatados: - Pong: aprovado no emulador online oficial,
incluindo movimento da bola e interação com a raquete. - Square:
movimentação aprovada nas quatro direções. - Square: redimensionamento
não aprovado. - O código-fonte Jack original de Square foi compilado
pelo compilador oficial e executado no mesmo emulador online; o
redimensionamento também não funcionou. - Assim, a limitação de
redimensionamento foi reproduzida com a ferramenta oficial de referência
e não deve ser classificada como defeito confirmado do JackCompiler.

### 5.9 Parecer consolidado da fase

  -----------------------------------------------------------------------
  Programa/cenário        Resultado consolidado   Proveniência
  ----------------------- ----------------------- -----------------------
  Seven                   PASS                    Execução desktop
                                                  relatada pelo usuário,
                                                  com captura

  Average                 PASS                    Execução desktop
                                                  relatada pelo usuário,
                                                  com captura

  ComplexArrays           PASS                    Execução desktop
                                                  relatada pelo usuário,
                                                  com captura

  ConvertToBin            PASS                    Execução desktop
                                                  relatada pelo usuário,
                                                  com captura e
                                                  confirmação do último
                                                  bit

  Pong                    PASS                    Resultado no emulador
                                                  online relatado pelo
                                                  desenvolvedor

  Square --- movimentação PASS                    Resultado no emulador
                                                  online relatado pelo
                                                  desenvolvedor

  Square ---              Limitação reproduzida   Comparação relatada
  redimensionamento       com compilador oficial  pelo desenvolvedor
  -----------------------------------------------------------------------

A fase foi considerada concluída com aprovação funcional dentro do
escopo descrito, sem garantia de ausência de defeitos.

### 5.10 VM Emulator desktop --- observação ambiental

Foi relatado que: - o emulador reconhecia visualmente o pressionamento
das teclas; - a aplicação nem sempre detectava a entrada por leitura
direta do teclado; - no KeyboardTest oficial, foi necessário manter a
tecla pressionada por aproximadamente dez segundos para que o evento
fosse registrado; - Average, que utiliza entrada textual, funcionou
normalmente; - o ambiente informado usava Java 8 Update 513 e JVM Client
32 bits.

**Causa não comprovada.** Não atribuir o comportamento ao Java, ao
Windows ou ao JackCompiler sem investigação independente. Não reabrir
essa investigação sem novas evidências ou necessidade para uma fase
futura.

## 6. Distinção entre tipos de teste

Para relatórios futuros, classificar explicitamente:

### Testes unitários

Testam componentes isolados, como SymbolTable e VMWriter, por meio de
programas de teste próprios. Os resultados históricos registrados são
8/8 e 14/14, respectivamente.

### Testes de integração

Verificam a integração entre componentes e a aplicação, como build
CMake, ligação do core à CLI, compilação em lote e geração dos 11
arquivos VM.

### Validação funcional

Executa os arquivos VM no emulador e confere comportamento e resultados
observáveis. Os testes dos seis programas oficiais pertencem a esta
categoria.

Não chamar a compilação em lote de teste unitário. Não chamar a execução
de um programa oficial de teste unitário. Não afirmar que os testes
isolados estão integrados ao CTest sem confirmação do CMake vigente.

## 7. Limitações e lacunas da cobertura da fase VMCodeGenerator

-   Não foi fornecido commit/hash do código examinado.
-   Não foi fornecida tag ou release associada aos binários.
-   A execução online de Pong e Square foi relatada pelo desenvolvedor,
    não reproduzida diretamente pelo Testador.
-   O teste de redimensionamento de Square foi comparado com o
    compilador oficial, mas os artefatos completos dessa comparação não
    foram anexados a este handoff.
-   A inspeção textual dos arquivos VM não constitui prova formal de
    correção.
-   Não foi demonstrada cobertura exaustiva de toda a linguagem Jack.
-   Não foram apresentados nesta fase resultados completos de testes
    negativos semânticos, testes de falha de escrita/atomicidade Windows
    ou integração do VMCodeGenerator com uma suíte CTest.
-   Não foi confirmada a execução de todos os programas oficiais no
    desktop e online em condições idênticas.
-   O comportamento anormal de teclado no VM Emulator desktop não foi
    diagnosticado.

Essas lacunas delimitam a aprovação; não são automaticamente defeitos
conhecidos.

## 8. Investigações encerradas e política de reabertura

### 8.1 Hipótese de perda de `THIS`/`pointer 0`

Foi levantada durante a análise dos arquivos `SquareGame.vm` e
`PongGame.vm`, pois chamadas a métodos podem alterar `pointer 0`.

Os resultados posteriores no emulador online oficial --- Pong funcional
e movimentação de Square funcional --- não sustentaram a hipótese como
defeito confirmado do compilador.

**Estado:** não confirmada; investigação encerrada para esta fase.
Reabrir somente diante de nova reprodução isolada ou evidência técnica.

### 8.2 Redimensionamento de Square

O comportamento não funcionou com o compilador do projeto nem com o
compilador oficial, no mesmo emulador online, conforme relato do
desenvolvedor.

**Estado:** limitação reproduzida com a referência oficial; não atribuir
ao JackCompiler. Não solicitar alteração especulativa.

### 8.3 Teclado no VM Emulator desktop

O comportamento foi inconsistente, mas não houve diagnóstico causal.

**Estado:** observação ambiental documentada; sem atribuição de causa e
sem ação corretiva contra o compilador.

## 9. Próximas atividades do Testador

Ao iniciar uma nova fase:

1.  Obter o commit/hash e a branch exatos.
2.  Reconfirmar os targets e comandos de build.
3.  Reexaminar `docs/tecnico/testes.md`.
4.  Reconfirmar os diretórios de testes válidos e inválidos.
5.  Verificar a implementação atual das opções 8 e 9, se forem objeto da
    fase.
6.  Planejar testes conforme o objetivo da fase, sem repetir
    automaticamente toda a bateria anterior.
7.  Preservar os resultados históricos e registrar regressões somente
    quando reproduzidas.
8.  Ao concluir, atualizar este handoff e produzir relatório de testes
    com evidências e proveniência.

## 10. Entregas obrigatórias ao concluir cada fase

-   plano e escopo de testes;
-   branch, commit/hash e versão examinados;
-   ambiente e ferramentas;
-   comandos completos de reprodução;
-   casos e resultados individuais;
-   consolidação por tipo de teste;
-   evidências de falhas e regressões;
-   limitações e lacunas de cobertura;
-   testes não realizados e justificativas;
-   recomendações e pendências priorizadas;
-   origem das evidências, distinguindo testes reproduzidos pelo
    Testador, resultados executados pelo usuário e resultados relatados
    por terceiros;
-   handoff atualizado;
-   relatório de testes e referências às evidências correspondentes.

## 11. Regra de encerramento

O parecer deve refletir exatamente o escopo testado. Uma etapa pode ser
encerrada com limitações documentadas, desde que não sejam ocultadas nem
atribuídas indevidamente ao JackCompiler.

**Estado da última fase:** VMCodeGenerator --- implementação declarada
concluída pelo Desenvolvedor e validação funcional encerrada pelo
Testador, dentro do escopo dos seis programas oficiais e dos cenários
descritos, com ressalvas e lacunas explicitadas.

------------------------------------------------------------------------

## 12. Fase Comparador XML --- avaliação funcional e regressão (28/11/2026)

### 12.1 Escopo da fase

Avaliar a entrega do Comparador XML da CLI após:

-   correção do defeito DEF-XML-01 (nomes distintos para exportação
    léxica e sintática);
-   correção do defeito DEF-XML-02 (identificação de DTD efetivo, sem
    rejeitar ocorrências em comentário ou CDATA);
-   readequação da interface para solicitar somente os caminhos do XML
    de referência e do XML gerado;
-   validação do executável em Windows 11 sem Qt, CMake ou MinGW
    instalados;
-   regressão da geração VM com os seis programas oficiais do
    Nand2Tetris Project 11;
-   teste complementar de falha de permissão de leitura (W-13).

A interface avaliada:

-   opção 10: Comparar XML léxico;
-   opção 11: Comparar XML sintático;
-   ambas solicitam apenas o caminho do XML de referência e o caminho do
    XML gerado;
-   arquivos podem estar em diretórios distintos.

### 12.2 Pacote e proveniência

-   Arquivo recebido: `jack_cli(1).zip`.
-   SHA-256 do ZIP registrado durante a avaliação:
    `13eb2172364e208cca062400e4ac6216ae7958e93f4d9f6149fd59944ae790e3`.
-   Conteúdo informado/inspecionado na entrega: `jack_cli.exe` e
    `libwinpthread-1.dll`.
-   O pacote foi descompactado em `C:\Teste JackCompiler\Aplicacao`.
-   Ambiente de teste: Windows 11, Windows PowerShell 5.1, sem
    instalação de Qt, CMake ou MinGW.
-   O executável iniciou e executou os cenários relatados neste handoff.

**Commit/hash do código-fonte:** não fornecido nem confirmado para esta
entrega. O hash do ZIP identifica o pacote distribuído, não o commit Git
nem prova, por si só, a correspondência entre fontes e binário.

### 12.3 Ambiente e organização dos testes Windows

Raiz da avaliação: `C:\Teste JackCompiler`

Diretórios:

-   `Aplicacao`
-   `Referencias`
-   `Gerados`
-   `Fixtures`
-   `Resultados`

Referências oficiais utilizadas:

-   `C:\Teste JackCompiler\Referencias\ArrayTest`
-   `C:\Teste JackCompiler\Referencias\ExpressionLessSquare`
-   `C:\Teste JackCompiler\Referencias\Square`

Fontes oficiais do Project 11: `C:\nand2tetris\projects\11`

### 12.4 Comparador XML --- resultados W-00 a W-11

Os resultados abaixo foram executados pelo responsável no computador
Windows de teste e apresentados ao Testador por transcript/saída do
PowerShell. Não os descrever como execução direta do Testador.

  -------------------------------------------------------------------------
  Teste                   Cenário                   Resultado
  ----------------------- ------------------------- -----------------------
  W-00                    Inicialização do          PASS --- menu principal
                          executável no ambiente    abriu
                          Windows sem ferramentas
                          de desenvolvimento

  W-01                    Comparação léxica de      PASS --- documentos
                          ArrayTest (`MainT.xml` ×  equivalentes
                          `Main_lexico.xml`)

  W-02                    Comparação sintática de   PASS --- documentos
                          ArrayTest (`Main.xml` ×   equivalentes
                          `Main_sintatico.xml`)

  W-03                    Caminhos com espaços em   PASS
                          `C:\Teste JackCompiler`

  W-04                    Arquivo de referência     PASS --- erro
                          inexistente               específico

  W-05                    Arquivo gerado            PASS --- erro
                          inexistente               específico

  W-06                    Diretório informado no    PASS --- rejeitado como
                          lugar do arquivo de       não sendo arquivo
                          referência                regular

  W-07                    XML malformado            PASS --- diagnóstico de
                                                    tags incompatíveis,
                                                    linha 1, coluna 28

  W-08                    Raiz XML incompatível     PASS --- esperada
                                                    `<class>`, referência e
                                                    gerado com `<tokens>`

  W-09                    Retorno ao menu após      PASS --- relatado pelo
                          comparação/erro           responsável

  W-10                    Repetição das exportações PASS --- exportações
                          léxica e sintática        repetidas com sucesso

  W-11                    Comentário, CDATA e DTD   PASS --- três cenários
                          efetivo                   com resultados
                                                    esperados
  -------------------------------------------------------------------------

Detalhes adicionais:

-   W-01 e W-02 utilizaram caminhos em `Referencias\ArrayTest` e
    `Gerados\ArrayTest`.
-   W-04 e W-05 verificaram separadamente arquivo de referência e
    arquivo gerado inexistentes.
-   W-06 foi demonstrado com diretório no campo de referência. O mesmo
    cenário no campo do arquivo gerado não foi apresentado.
-   W-07 foi demonstrado com XML malformado no campo do arquivo gerado.
-   W-10 confirmou exportação com destino explicitamente indicado e
    repetição aceitando o destino sugerido. Os arquivos exportados ao
    aceitar o destino sugerido foram gravados no diretório de
    referências; registrar isso como detalhe do procedimento, não como
    falha funcional demonstrada.
-   W-09 foi relatado como funcional pelo responsável; a saída
    apresentada mostrou o retorno ao menu após as operações.

### 12.5 W-11 --- distinção entre comentário, CDATA e DTD

Foram criados cinco fixtures:

-   `comentario.xml`: contém `<!DOCTYPE fake>` dentro de comentário;
-   `controle_comentario.xml`: controle equivalente sem comentário;
-   `cdata.xml`: contém `<!DOCTYPE fake>` dentro de CDATA;
-   `controle_cdata.xml`: contém o mesmo conteúdo textual por entidades
    XML;
-   `dtd.xml`: contém declaração DTD efetiva.

Resultados Windows:

-   `comentario.xml` × `controle_comentario.xml`: equivalentes;
-   `cdata.xml` × `controle_cdata.xml`: equivalentes;
-   `dtd.xml` × `controle_comentario.xml`: DTD rejeitado, com
    diagnóstico "DTD e declarações de entidades não são suportados" e
    localização linha 1, coluna 1.

Resultado: 3/3 cenários principais PASS no executável Windows. Somam-se
aos quatro cenários independentes já executados anteriormente na
validação da correção DEF-XML-02.

### 12.6 W-12 --- regressão da geração VM no Windows

#### Fontes e compilação

Raiz: `C:\nand2tetris\projects\11`

Foram encontrados 11 fontes Jack distribuídos por seis diretórios:

  ---------------------------------------------------------------------------
  Projeto            Fontes Jack    Arquivos VM    Arquivos VM      Código de
                                      esperados        gerados          saída
  --------------- -------------- -------------- -------------- --------------
  Seven                        1              1              1              0

  ConvertToBin                 1              1              1              0

  Square                       3              3              3              0

  Average                      1              1              1              0

  Pong                         4              4              4              0

  ComplexArrays                1              1              1              0

  **Total**               **11**         **11**         **11** **0 em todos**
  ---------------------------------------------------------------------------

Executável: `C:\Teste JackCompiler\Aplicacao\jack_cli.exe`

Saídas: `C:\Teste JackCompiler\Gerados\W12\<Projeto>`

Comando utilizado para cada projeto:

``` powershell
& $Exe --compile $Entrada --output $Saida
```

Relatório gerado pelo script:
`C:\Teste JackCompiler\Resultados\W12_compilacao.txt`

Os seis projetos foram compilados com código de saída zero e quantidade
esperada de arquivos VM. O transcript da execução foi fornecido pelo
responsável.

#### Execução no VM Emulator desktop

Os programas foram carregados a partir dos diretórios `Gerados\W12`.

**Seven**

-   Saída observada: `7`.
-   Resultado: PASS.

**ConvertToBin**

-   `RAM[8000]` foi inicializada com `8001`.
-   O programa escreveu 16 bits em `RAM[8001]` a `RAM[8016]`.
-   Sequência observada: `1 0 0 0 0 0 1 0 1 1 1 1 1 0 0 0`.
-   A sequência corresponde à representação binária de 8001 em ordem de
    bit menos significativo para mais significativo.
-   Resultado: PASS.

**Average**

-   Entradas utilizadas: 10, 20 e 30.
-   Saída observada: `Average is 20`.
-   Resultado: PASS.

**ComplexArrays**

A captura apresentada pelo responsável mostrou os cinco resultados:

-   teste 1: 5;
-   teste 2: 40;
-   teste 3: 0;
-   teste 4: 77;
-   teste 5: 110.

Todos corresponderam aos resultados esperados.

-   Resultado: PASS (5/5 verificações internas).

**Square**

-   O programa foi executado.
-   O quadrado respondeu aos comandos direcionais.
-   Os comandos de redimensionamento não funcionaram.
-   Resultado: movimentação PASS; redimensionamento não aprovado.
-   Preservar a ressalva histórica: o redimensionamento também havia
    sido observado como não funcional com o compilador oficial no
    emulador online, conforme comparação relatada anteriormente pelo
    Desenvolvedor. Não classificar como defeito confirmado do
    JackCompiler.

**Pong**

-   O responsável informou que todos os testes funcionaram no VM
    Emulator desktop.
-   Resultado: PASS, conforme relato do responsável.

#### Parecer W-12

-   6/6 diretórios compilados;
-   11/11 arquivos VM gerados;
-   resultados funcionais aprovados nos cenários avaliados de Seven,
    ConvertToBin, Average, ComplexArrays e Pong;
-   em Square, movimentação aprovada e redimensionamento não aprovado;
-   a limitação de redimensionamento também foi reproduzida com o
    compilador oficial no emulador online, conforme relato anterior do
    Desenvolvedor;
-   a evidência atual de Pong é execução desktop relatada pelo
    responsável, distinta do resultado histórico relatado pelo
    Desenvolvedor no emulador online.

Não foram identificadas regressões funcionais na geração VM associadas à
readequação do Comparador XML, dentro do escopo avaliado.

### 12.7 W-13 --- falha de permissão de leitura

O responsável criou:

-   `C:\Teste JackCompiler\Fixtures\W13_Permissao\controle.xml`;
-   `C:\Teste JackCompiler\Fixtures\W13_Permissao\sem_permissao.xml`.

Foi aplicada uma negação explícita de leitura ao usuário corrente usando
`icacls`:

``` powershell
$Arquivo = "C:\Teste JackCompiler\Fixtures\W13_Permissao\sem_permissao.xml"
$Usuario = [System.Security.Principal.WindowsIdentity]::GetCurrent().Name
icacls $Arquivo /deny "${Usuario}:(R)"
```

Durante a restrição, a opção 10 foi executada com `controle.xml` como
referência e `sem_permissao.xml` como gerado.

Mensagem observada:

``` text
[ERRO] Não foi possível abrir o arquivo gerado:
C:\Teste JackCompiler\Fixtures\W13_Permissao\sem_permissao.xml.
Verifique o caminho e as permissões de leitura.
```

A aplicação permaneceu funcional, retornou ao menu e encerrou
normalmente. A permissão foi removida com:

``` powershell
icacls $Arquivo /remove:d $Usuario
```

A leitura posterior com `Get-Content` confirmou a restauração.

Resultado: PASS. A falha de acesso foi identificada sem ser confundida
com arquivo inexistente ou XML malformado.

### 12.8 Parecer consolidado da fase Comparador XML

  -----------------------------------------------------------------------
  Área                                Resultado
  ----------------------------------- -----------------------------------
  DEF-XML-01 --- nomes distintos de   PASS
  exportação

  DEF-XML-02 --- identificação de DTD PASS
  efetivo

  Interface por dois caminhos         PASS
  explícitos

  Tratamento de caminhos              PASS nos cenários executados
  inválidos/inexistentes

  XML malformado e localização do     PASS
  erro

  Raiz XML incompatível               PASS

  Retorno ao menu                     PASS

  Execução em Windows sem ferramentas Validada no ambiente testado
  de desenvolvimento

  Regressão Project 11 --- compilação PASS, 6/6 projetos e 11/11 arquivos
                                      VM

  Regressão Project 11 --- execução   Resultados funcionais aprovados nos
  VM                                  cenários avaliados de Seven,
                                      ConvertToBin, Average,
                                      ComplexArrays e Pong; em Square,
                                      movimentação aprovada e
                                      redimensionamento não aprovado

  Falha de permissão W-13             PASS
  -----------------------------------------------------------------------

**Parecer do Testador:** avaliação funcional encerrada com parecer
favorável, sem defeitos novos identificados nos cenários executados. A
aprovação é limitada à versão/pacote e ao escopo efetivamente testados;
não constitui garantia de ausência de defeitos.

### 12.9 Limitações, lacunas e proveniência

-   Não foi fornecido commit/hash Git correspondente ao executável
    `jack_cli.exe` distribuído em `jack_cli(1).zip`.
-   O SHA-256 registrado identifica o ZIP recebido, não o código-fonte
    nem uma tag Git.
-   Os testes W-00 a W-13 foram executados pelo responsável no
    computador Windows e reportados ao Testador por transcrições, saídas
    e captura. Não declarar que o Testador executou diretamente a
    aplicação Windows.
-   A compilação Linux independente e os testes anteriores de
    núcleo/regressão da entrega foram registrados em mensagens
    anteriores; conservar a proveniência própria desses testes.
-   W-06 foi demonstrado com diretório no campo de referência; não foi
    apresentado o mesmo caso no campo do arquivo gerado.
-   O comportamento de redimensionamento de Square permanece uma
    ressalva conhecida, reproduzida anteriormente com a referência
    oficial conforme relato do Desenvolvedor.
-   W-13 testou a permissão de leitura do arquivo gerado. Não foi
    demonstrada a mesma condição para o arquivo de referência.
-   Não foi apresentada cobertura exaustiva da linguagem Jack, de todos
    os tipos de erro de sistema de arquivos ou de todas as
    versões/configurações do Windows.
-   A avaliação não identifica um commit específico. Antes de associar o
    parecer a uma tag/release, obter do Desenvolvedor o hash e a
    confirmação de correspondência entre fontes e binário.

### 12.10 Encerramento e próximas responsabilidades

A fase de avaliação funcional do Comparador XML foi encerrada pelo
Testador em 28/11/2026, com parecer favorável e ressalvas documentadas.

O Testador solicitou ao Desenvolvedor manifestação técnica sobre:

1.  ciência dos resultados;
2.  confirmação de correspondência entre implementação entregue e versão
    testada;
3.  divergências conhecidas entre especificação e comportamento;
4.  pendências técnicas ainda existentes;
5.  manifestação sobre encerramento da implementação.

A consolidação documental do projeto e a integração dos resultados ao
histórico geral são responsabilidade do Gerenciador Documental. Este
handoff é atualizado pelo Testador para preservar seu próprio estado de
validação.

------------------------------------------------------------------------

## 13. VMTranslator Parte 1 --- avaliação consolidada (29/11/2026)

### 13.1 Escopo

Consolidar a avaliação da implementação da VMTranslator Parte 1,
considerando:

-   Parser incremental e representação dos comandos VM;
-   tradução dos comandos cobertos pela Parte 1;
-   validação do nome-base utilizado no segmento `static`;
-   integração com a CLI (`--translate`);
-   publicação segura do arquivo Assembly;
-   comportamento em Windows, inclusive caminhos com espaços e Unicode;
-   testes oficiais do Nand2Tetris Project 07;
-   preservação do fluxo Jack → VM;
-   regressão funcional dos programas oficiais do Project 11.

A especificação revisada e o Adendo Técnico PUB-01 a PUB-14 foram
formalmente aprovados pelo responsável e tratados como normativos
durante a avaliação.

### 13.2 Proveniência e checkout

-   Pacote de checkout utilizado pelo Testador: `source(2).zip`.
-   SHA-256 registrado:
    `070581910c09b2d45b4a6a10f3c2c10b53c24ba2e865e940db189ca8858b22b5`.
-   O checkout continha a composição dos incrementos originais e da
    correção Unicode Windows, aplicada na ordem confirmada pelo
    responsável.
-   Os 13 arquivos tocados pelos pacotes foram conferidos byte a byte em
    relação à composição esperada.
-   Não havia commit/hash Git confirmado para a fase. O responsável
    informou que o GitKeeper atuaria ao final da etapa; não exigir
    branch ou commit como pré-condição desta avaliação.
-   A conferência dos 13 arquivos não equivale a uma prova de identidade
    de todo o checkout com qualquer versão histórica.

### 13.3 Ambiente e build

**Linux --- execução do Testador:** - GCC 14.2; - CMake 3.31.6; -
checkout em `/mnt/data/pub_overlay_checkout`; - build em `build-review`.

Foram compilados `jack_cli`, `vmtranslator_tests`,
`assemblypublisher_tests` e `comparadorxml_regression_tests`.

Resultado CTest: **4/4 PASS**.

Também foram executados testes de fumaça: - tradução aritmética
`push`/`add`: PASS; - segmento `static` com nome válido: PASS; -
rejeição de nome-base inválido (`Meu-Projeto`): PASS; - preservação de
Assembly anterior após erro: PASS; - compilação Jack → VM de programa
mínimo: PASS.

**Windows --- execução relatada pelo responsável:** - Windows 11; -
MinGW/CMake no ambiente do projeto; - build dos alvos `jack_cli`,
`vmtranslator_tests`, `assemblypublisher_tests`,
`comparadorxml_regression_tests` e `assemblypublisher_windows_tests`.

Resultado CTest: **5/5 PASS**: - `comparadorxml_regression_tests`; -
`vmtranslator_tests`; - `vmtranslator_cli_integration`; -
`assemblypublisher_tests`; - `assemblypublisher_windows_tests`.

A execução Windows foi realizada pelo responsável, não diretamente pelo
Testador.

### 13.4 Testes oficiais Nand2Tetris Project 07

O pacote oficial Project 07 continha cinco projetos:

  Projeto       Tradução Assembly   Execução no Hack CPU Emulator
  ------------- ------------------- -------------------------------
  SimpleAdd     PASS                PASS
  StackTest     PASS                PASS
  BasicTest     PASS                PASS
  PointerTest   PASS                PASS
  StaticTest    PASS                PASS

O Testador traduziu os cinco projetos para Assembly. O responsável
executou os scripts correspondentes no Hack CPU Emulator online e
informou que os cinco passaram.

**Resultado:** 5/5 projetos aprovados. A execução no emulador foi
relatada pelo responsável; não foi reproduzida diretamente pelo
Testador.

### 13.5 Publicação segura --- matriz PUB-01 a PUB-14

O complemento de testes foi recebido em
`JackCompiler_Complemento_Testes_Publicacao_PUB04-05-09-10-11-12(1).zip`.

SHA-256 registrado:
`33795829029a852b27ec784613fcd23ff1f3b74b271d0995313a4188c2ebb58f`.

O Testador revisou o complemento, aplicou-o ao checkout de avaliação,
compilou e executou a suíte em Linux. O complemento altera também a
produção, concentrando a extração de operações nativas e a injeção de
falhas no AssemblyPublisher/CLI; não modifica o núcleo do VMTranslator.

  -----------------------------------------------------------------------
  ID                Cenário           Tipo de cobertura Resultado
  ----------------- ----------------- ----------------- -----------------
  PUB-01            Destino           Integração        PASS
                    inexistente

  PUB-02            Substituição de   Integração        PASS
                    destino existente

  PUB-03            Erro de parsing   Integração        PASS
                    preserva destino
                    anterior

  PUB-04            Erro de parsing   Teste             PASS
                    não cria destino  complementar

  PUB-05            Falha durante     Teste             PASS
                    escrita           complementar
                    temporária

  PUB-06            Estado 1175       Simulação         PASS

  PUB-07            Estado 1176       Simulação         PASS

  PUB-08            Estado 1177       Simulação         PASS

  PUB-09            Falha de          Simulação         PASS
                    restauração

  PUB-10            Outro processo    Integração Win32  PASS
                    cria destino      real
                    antes da
                    publicação

  PUB-11            Destino           Integração Win32  PASS
                    bloqueado/sem     real
                    permissão

  PUB-12            Falha na remoção  Simulação         PASS
                    do backup

  PUB-13            Falha na remoção  Simulação         PASS
                    do temporário

  PUB-14            Caminhos com      Integração        PASS
                    espaços e Unicode
  -----------------------------------------------------------------------

Resultados de build/teste do complemento: - Linux, execução do Testador:
CTest **4/4 PASS**. - Windows, execução relatada pelo responsável: CTest
**5/5 PASS**, incluindo `assemblypublisher_windows_tests`.

#### Ressalvas PUB

1.  PUB-11 exercita bloqueio real por handle incompatível com
    exclusão/substituição; não demonstra todos os cenários de
    ACL/permissões NTFS.
2.  PUB-13: a mensagem contém referência ao temporário, mas a asserção
    não verifica integralmente o caminho informado; o código informa o
    caminho.
3.  PUB-06 a PUB-09 e PUB-12 a PUB-13 simulam falhas por meio da
    infraestrutura de injeção; não reproduzem falhas físicas do sistema
    operacional.
4.  Seria útil reforçar as asserções de existência/ausência de backup em
    alguns estados 1175--1178; os testes atuais verificam os estados
    principais.

As ressalvas delimitam a força das evidências, mas não invalidaram a
cobertura exigida na avaliação.

### 13.6 Project 11 --- compilação e equivalência das saídas por diretório/arquivo

O Testador recebeu os fontes oficiais do Project 11 em `11.zip`,
contendo 11 arquivos `.jack` distribuídos em seis projetos.

No checkout de avaliação, o Testador executou a CLI `jack_cli --compile`
para os seis diretórios, com diretórios de saída separados dos fontes.

Resultados: - Seven: 1 arquivo VM; - ConvertToBin: 1; - Square: 3; -
Average: 1; - Pong: 4; - ComplexArrays: 1.

**Total: 6/6 diretórios compilados, 11/11 arquivos VM gerados.**

Cada fonte `.jack` também foi compilado individualmente em diretório
próprio. As 11 saídas individuais foram comparadas byte a byte com as
saídas correspondentes da compilação por diretório: **11/11 idênticas**.

Todos os 11 arquivos VM foram confirmados existentes e não vazios. Essa
etapa foi executada diretamente pelo Testador em Linux.

### 13.7 Project 11 --- arquivos de referência e execução no VM Emulator online

Posteriormente, o responsável forneceu `11(1).zip`, contendo os arquivos
`.jack` e os arquivos `.vm` com nomes-base correspondentes. O
responsável explicou que os conteúdos VM foram copiados do painel VM
Code do ambiente online Nand2Tetris e salvos manualmente com extensão
`.vm`, pois a interface não disponibilizava download direto.

Foi identificada uma extensão incorreta: - `PongGame.txt`, cujo conteúdo
era VM, deveria ser `PongGame.vm`. - O responsável enviou posteriormente
`PongGame.vm`.

O Testador inspecionou `PongGame.vm` estruturalmente: - 6 funções; - 24
labels; - nenhuma referência a label inexistente; - nenhum label
duplicado; - comando final `return`. - A inspeção não substitui execução
funcional.

O responsável executou os arquivos VM no VM Emulator online e apresentou
os seguintes resultados:

  -----------------------------------------------------------------------------------
  Projeto                 Cenário/resultados informados       Resultado
  ----------------------- ----------------------------------- -----------------------
  Seven                   Número `7` exibido; captura         PASS
                          fornecida

  ConvertToBin            `RAM[8000] = 8001`;                 PASS
                          RAM\[8001..8016\] =
                          `1 0 0 0 0 0 1 0 1 1 1 1 1 0 0 0`

  Square                  Movimentação funcional; mesma       PASS com ressalva
                          ressalva histórica de
                          redimensionamento

  Average                 Entradas 10, 20 e 30; média         PASS
                          apresentada 20; captura fornecida

  Pong                    Funcionamento relatado como correto PASS conforme relato

  ComplexArrays           Cinco resultados: 5, 40, 0, 77 e    PASS (5/5)
                          110, todos iguais aos esperados;
                          captura fornecida
  -----------------------------------------------------------------------------------

Para ConvertToBin, a sequência em RAM corresponde ao valor decimal 8001
representado em binário, com os bits armazenados do menos significativo
para o mais significativo.

#### Ressalva de proveniência dos arquivos VM do emulador online

Os arquivos do pacote `11(1).zip` foram descritos pelo responsável como
copiados do ambiente online Nand2Tetris. Portanto, os resultados do VM
Emulator confirmam o comportamento dos arquivos de referência e a
preparação dos cenários de execução.

**Não presumir que essa execução, por si só, seja execução dos 11
arquivos produzidos pelo checkout local do JackCompiler em avaliação.**
Para atribuir os resultados funcionais diretamente ao build local, seria
necessário confirmar que os arquivos carregados no VM Emulator vieram
daquela compilação local, ou repetir a execução com os 11 arquivos
gerados pelo checkout testado.

Essa distinção não apaga a evidência anterior: o Testador compilou
localmente os 11 fontes e confirmou geração, não vazio e equivalência
entre compilação individual e por diretório. Ela apenas delimita a
proveniência da execução online relatada.

#### Ressalva de Square

A limitação de redimensionamento também foi relatada anteriormente com o
compilador oficial no emulador online. Não classificá-la como defeito
confirmado do JackCompiler sem nova evidência.

### 13.8 Parecer final do Testador --- VMTranslator Parte 1

Em 29/11/2026, o Testador consolidou parecer **favorável à aprovação
técnica da VMTranslator Parte 1**, dentro do escopo e das evidências
descritos.

Fundamentos: - testes automatizados Linux 4/4 e Windows 5/5; - cobertura
dos cenários PUB-01 a PUB-14; - cinco projetos oficiais Project 07
traduzidos e executados com sucesso; - testes de fumaça da tradução e da
publicação; - preservação do fluxo Jack → VM, com 6/6 diretórios e 11/11
arquivos VM gerados pelo checkout de avaliação; - regressão funcional de
referência Project 11 executada pelo responsável no VM Emulator online,
com os resultados acima.

**Limites do parecer:** - não há commit/tag identificando a versão; - os
testes Windows e as execuções nos emuladores foram realizados pelo
responsável, conforme indicado, e não diretamente pelo Testador; - os
arquivos VM do pacote online foram descritos como saídas do ambiente
Nand2Tetris de referência; não presumir que sejam os mesmos arquivos
gerados pelo checkout local; - PUB-11 não cobre todas as ACLs; alguns
cenários PUB são simulados; - a aprovação não garante ausência de
defeitos fora dos cenários examinados.

O parecer recomenda o encerramento técnico da Parte 1. O responsável
autorizou a elaboração do relatório final consolidado; **não há, neste
registro, autorização inequívoca para iniciar o desenvolvimento da Parte
2**. A Parte 2 permanece bloqueada até autorização explícita separada e
definição do estado/documentos de entrada.

### 13.9 Arquivos e evidências relacionados

-   `Materiais_VMTranslator_Parte1_para_Testador(1).zip`: especificação
    revisada, incremento original e correção Unicode Windows.
-   Adendo Técnico PUB-01 a PUB-14: enviado separadamente pelo
    responsável e formalmente aprovado.
-   `source(2).zip`: checkout utilizado para a avaliação independente.
-   `JackCompiler_Complemento_Testes_Publicacao_PUB04-05-09-10-11-12(1).zip`:
    complemento da infraestrutura de testes de publicação.
-   `7.zip`: fontes oficiais do Project 07.
-   `11.zip`: fontes `.jack` oficiais do Project 11.
-   `11(1).zip`: pacote com fontes e arquivos VM copiados do ambiente
    online de referência.
-   `PongGame.vm`: arquivo VM individual corrigido quanto à extensão.

------------------------------------------------------------------------

## 14. Estado atual e próximos passos

### 14.1 Estado das avaliações

  -----------------------------------------------------------------------
  Frente                              Estado
  ----------------------------------- -----------------------------------
  SymbolTable                         Histórico: 8/8 PASS, resultado
                                      fornecido pelo usuário

  VMWriter                            Histórico: 14/14 PASS, resultado
                                      fornecido pelo usuário

  VMCodeGenerator / Project 11        Avaliação histórica encerrada, com
                                      ressalvas

  Comparador XML                      Avaliação funcional encerrada com
                                      parecer favorável

  VMTranslator Parte 1                Parecer técnico favorável à
                                      aprovação/encerramento, com
                                      ressalvas documentadas

  Regressão de referência Project 11  6/6 projetos executados pelo
  no VM Emulator online               responsável; ressalva de
                                      proveniência dos VM de referência

  VMTranslator Parte 2 --- Incremento **Avaliado: APROVADO COM RESSALVAS;
  03                                  demais incrementos não avaliados**
  -----------------------------------------------------------------------

### 14.2 Instruções para a próxima conversa

Antes de iniciar atividade dependente do estado do projeto:

1.  Consultar este handoff e o contexto/documentos atualizados do
    projeto.
2.  Solicitar ao Arquiteto de Documentação ou ao responsável o documento
    de estado atualizado, se faltar a especificação/decisão de entrada
    da próxima etapa.
3.  Não presumir que a Parte 2 está autorizada.
4.  Obter o pacote/checkout exato da próxima entrega e registrar sua
    proveniência.
5.  Diferenciar rigorosamente testes executados pelo Testador, pelo
    responsável e relatados por terceiros.
6.  Preservar os resultados históricos; reabrir somente com nova
    evidência.

------------------------------------------------------------------------

## 15. VMTranslator Parte 2 --- Incremento 03: declaração de funções e variáveis locais --- 29/11/2026

### 15.1. Solicitação e integridade

Solicitação recebida em `Texto colado(20261129-073447).txt`, com escopo
de avaliação independente de `function f nVars`, inicialização de
variáveis locais, pré-análise global e regressões.

Pacote:
`JackCompiler_VMTranslator_Parte2_Incremento03_Functions(1).zip`.

SHA-256 calculado e conferido:
`84b573bc04ffa33c509b64977c6907a74935a85c6b081b1e6f4c707c4dbae51f`.

O pacote contém exatamente os seis arquivos previstos na solicitação. Os
cinco arquivos que já existiam no checkout completo do Incremento 02
foram comparados byte a byte com a entrega; todos coincidiram. O README
é o arquivo novo. A base completa usada foi `solicitacao(3).zip`,
SHA-256
`2749245657434f02534d9e57417642ddf38157e55bfe985292125e7ddeb2fe0f`. O
pacote Incremento 03 foi aplicado somente em cópia temporária de
avaliação; fontes originais permaneceram intactos. Nenhuma operação Git
foi realizada.

### 15.2. Revisão técnica

A revisão confirmou:

-   Parser usa conversão decimal estrita por `std::from_chars`, exige
    consumo integral e rejeita valor acima de 32767.
-   Parser e Writer rejeitam `nVars=32768`; `0` e `32767` são aceitos.
-   `writeFunction()` emite o nome original da função, sem prefixo
    GLOBAL.
-   O contexto passa para a função declarada; `beginFile()` reinicia em
    GLOBAL.
-   A qualificação de labels continua compartilhada via
    `qualifyFlowLabel()`.
-   Laço de inicialização usa R13, inicializa um slot por iteração,
    incrementa SP uma vez por local e usa labels internos no namespace
    reservado.
-   Contador de labels auxiliares é reiniciado por `beginTranslation()`
    e é mantido entre arquivos da mesma unidade.
-   Pré-análise registra funções, labels e referências static; detecta
    duplicidades e colisões antes da emissão.
-   Parsing de todos os arquivos e pré-análise precedem a emissão.
-   `call`, `return` e bootstrap permanecem fora do escopo e são
    rejeitados antes da emissão.

Nenhum defeito foi confirmado na revisão estática.

### 15.3. Build e testes independentes do Testador

Ambiente: Linux, GCC 14.2.0, CMake, configuração GUI OFF e testes
VMTranslator/Comparador XML habilitados.

Alvos compilados: `jack_cli`, `vmtranslator_tests`,
`assemblypublisher_tests`, `comparadorxml_regression_tests`.

CTest: **4/4 PASS**: - `comparadorxml_regression_tests`; -
`vmtranslator_tests`; - `vmtranslator_cli_integration`; -
`assemblypublisher_tests`.

Foi criado harness independente fora da árvore de produção, compilado
contra `libjack_core.a`. Todos os cenários passaram: limites e entradas
inválidas, funções consecutivas, qualificação de labels homônimos em
funções diferentes, função em arquivo posterior, duplicidade, colisão
static/função, colisão função/label, convenções reservadas, rejeição de
call e ausência de saída parcial em erros tardios.

Foi realizada simulação Hack independente da sequência Assembly gerada
para 0, 1 e 3 locais. Os três casos passaram, verificando SP, slots
zerados, preservação de memória anterior e posterior, segmento temp e
R14/R15. R13 permanece preservado quando nVars=0 e termina zerado para
contagem positiva. O valor 32767 foi validado por parsing e emissão, não
por simulação de alocação integral de RAM.

### 15.4. Evidência fornecida pelo responsável

A solicitação informa configuração/build Windows bem-sucedidas e CTest
**5/5 PASS**, incluindo `assemblypublisher_windows_tests`, tempo total
informado de 4,88 s. Esses resultados são evidência fornecida pelo
responsável, não execução Windows independente do Testador.

### 15.5. Regressões e limites

CTest cobre regressões VMTranslator Parte 1/Incrementos 01 e 02,
Comparador XML, integração CLI existente e AssemblyPublisher. Não foi
repetida execução completa dos seis projetos oficiais Project 11 nesta
etapa.

Permanecem fora do escopo: `call`, `return`, bootstrap, integração
definitiva da CLI com `translateUnit()` e tradução de diretórios como
funcionalidade nova. A ausência dessas funções não é defeito do
Incremento 03.

### 15.6. Parecer e relatório

Parecer: **APROVADO COM RESSALVAS**.

Não foram encontrados defeitos confirmados. As ressalvas são limitações
de cobertura e ambiente: - build/CTest independentes executados em
Linux; Windows informado pelo responsável; - rotina de locais simulada
independentemente para 0, 1 e 3, sem programa completo no Hack CPU
Emulator; - 32767 validado por parsing/emissão, sem alocação integral
simulada; - Project 11 não repetido ponta a ponta nesta etapa; - arquivo
normativo separado da especificação operacional do Incremento 03 não foi
anexado; avaliação baseada na solicitação, README, handoff e contratos
previamente registrados.

Relatório completo:
`relatorio_avaliacao_independente_vmtranslator_incremento03_2026-11-29.md`.

A aprovação é restrita ao Incremento 03 e não aprova a Parte 2 completa
nem autoriza automaticamente o Incremento 04. A decisão de continuidade
pertence ao responsável.

Nenhum arquivo de produção foi alterado. Nenhuma operação Git foi
realizada.

------------------------------------------------------------------------

## 16. VMTranslator Parte 2 --- Incremento 04: `call` e `return` --- avaliação independente (29/11/2026)

### 16.1. Integridade e base avaliada

-   Pacote Incremento 04:
    `JackCompiler_VMTranslator_Parte2_Incremento04_Call_Return(1).zip`.
-   SHA-256:
    `b94b09afa1b952824981347a62e5ed21cf154c137a6247f215912c67303acd66`
    --- confirmado.
-   Arquivos no pacote: README, CMakeLists, AssemblyCodeWriter
    header/source, VMTranslator source, testes unitários, driver
    funcional, teste Python e handoff do Desenvolvedor.
-   O `source(4).zip` citado no handoff do Desenvolvedor (SHA-256
    `e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552`)
    não foi fornecido. O Testador reconstruiu a base a partir de
    `solicitacao(3).zip` (SHA-256
    `2749245657434f02534d9e57417642ddf38157e55bfe985292125e7ddeb2fe0f`),
    aplicou o pacote do Incremento 03 (SHA-256
    `84b573bc04ffa33c509b64977c6907a74935a85c6b081b1e6f4c707c4dbae51f`)
    e depois o Incremento 04.
-   SHA-256 do manifesto da árvore reconstruída (154 arquivos):
    `2213ca377452eb639786d802ab74fbe6aae8e1443e414628274fe7d8afefef3f`.
-   Limitação: a árvore reconstruída não pôde ser comparada
    integralmente com o `source(4).zip` ausente.

### 16.2. Build e testes independentes

Ambiente Linux, GCC 14.2.0, CMake 3.31.6, Python 3.13.5, C++17, GUI
desabilitada.

-   `jack_cli`, `vmtranslator_tests`, `vmtranslator_functional_driver`,
    `assemblypublisher_tests` e `comparadorxml_regression_tests`:
    compilados.
-   CTest: **5/5 PASS** (`comparadorxml_regression_tests`,
    `vmtranslator_tests`, `vmtranslator_functional_tests`,
    `vmtranslator_cli_integration`, `assemblypublisher_tests`).
-   `assemblypublisher_windows_tests`: não aplicável à build Linux.
-   A build Windows anexada `build-cli(2).zip`, SHA-256
    `4e77f05835985a6841c6072f1659e96b40e6d2d67317f2cc9e35d08c3af7312b`,
    registra apenas 5 testes no `LastTest.log` e não contém o functional
    driver. Portanto, não corrobora o CTest 6/6 `build-inc04` informado
    na solicitação. O 6/6 permanece evidência relatada pelo responsável.

### 16.3. Revisão técnica

A revisão confirmou: - parsing de `call` reutiliza validação estrita do
Parser (`std::from_chars`, base 10, consumo integral, 0--32767); -
`call` empilha endereço de retorno, LCL, ARG, THIS e THAT na ordem
contratual; calcula `ARG=SP-5-nArgs`; atualiza LCL; salta ao destino e
declara o retorno imediatamente depois; - `return` preserva `endFrame`
em R13 e `retAddr` em R14 antes de escrever em `*ARG`; atualiza SP;
restaura THAT, THIS, ARG e LCL; salta pelo endereço preservado; -
pré-análise parseia todos os arquivos antes da emissão, planeja os
endereços por ocorrência, mantém contador global à unidade, salta
`GLOBAL$ret.0`, aceita chamadas externas e detecta colisões com
labels/static; - `return` em contexto global é rejeitado antes da
emissão.

### 16.4. Testes funcionais executados pelo Testador

Os dois fixtures normativos foram transcritos e traduzidos por
`VMTranslator::translateUnit()`. O Assembly produzido foi executado em
emulador independente de CPU Hack implementado pelo Testador (Python
3.13.5), distinto do script de emulação entregue pelo Desenvolvedor.

**INC04-FUNC-01 --- PASS** - Capturas C0--C5 conferiram com a
especificação. - C0: ARG=256, LCL=261, SP=258. - C1: ARG=256, LCL=263,
SP=264. - C2: ARG=256, LCL=263, SP=265. - C3: ARG=264, LCL=270,
SP=270. - C4: ARG=256, LCL=263, SP=265, THIS=1234, THAT=2345. - C5:
ARG=256, LCL=261, SP=257, THIS=77, THAT=88. - temp0..temp6:
`23,1,1,1,1,1,1`; resultado 23.

Hashes: - VM:
`816c59b5239671d3daa7ca18a048926a29f955b349e83985635662af3b3e293e` -
Assembly:
`9e238d7bc5b2f23f0a2270d5c81269abb6030e8ee903358b39ffc40c8f7b438a`

**INC04-FUNC-02 --- PASS** - Cinco frames com LCL 262, 270, 278, 286 e
294. - Retornos recursivos em ordem LIFO: LCL 286, 278, 270 e 262;
retorno externo em Test.main. - temp0..temp3: `0,5,5,10`; resultado 10;
profundidade final zero.

Hashes: - VM:
`87ebdda62f7d9a517c159e9d367dd9515bce6ab776675166e9ce3261ff4ed37f` -
Assembly:
`6df78ff7d7471772827d80a49df517061ac8b0374fbaab63d7ed9b5142f3d396`

### 16.5. Regressões

-   Project 11: seis diretórios compilados, 11 arquivos VM gerados.
-   Os 11 arquivos VM foram byte a byte idênticos aos artefatos VM
    embutidos em `build-cli(2).zip`.
-   CTest cobriu VMTranslator anterior, Comparador XML,
    AssemblyPublisher e integração CLI.
-   `jack_cli --help` executado com código de saída 0.
-   A integração definitiva da CLI com `translateUnit()` e bootstrap
    permanecem fora do escopo.

### 16.6. Defeito confirmado

**DEF-INC04-01 --- função válida chamada `GLOBAL` é confundida com
contexto global.**

Reprodução:

``` vm
function GLOBAL 0
return
```

O Parser aceita `function GLOBAL 0`, mas `translateUnit()` rejeita o
`return` com a mensagem "Comando 'return' não é permitido fora de uma
função (contexto GLOBAL).", em `Input.vm:2:1`, sem emitir Assembly.

Causa: `currentFunction` usa a string `"GLOBAL"` tanto para representar
ausência de função quanto para armazenar o nome original de uma função
chamada `GLOBAL`. A especificação aceita nomes pela gramática de símbolo
Hack e não exclui esse nome.

Impacto: função válida não consegue executar `return`. Recomendação:
distinguir explicitamente ausência de função de nome da função, sem
comparação textual ambígua. O Testador não corrigiu os fontes.

### 16.7. Parecer

**REPROVADO.**

Embora os protocolos `call`/`return`, os dois cenários funcionais e a
suíte Linux tenham passado, DEF-INC04-01 viola requisito funcional
obrigatório. A build Windows anexada também não corresponde ao conjunto
de seis testes descrito na solicitação, e o snapshot `source(4).zip` não
foi disponibilizado para confirmação de identidade integral.

Relatório técnico:
`relatorio_avaliacao_independente_vmtranslator_incremento04_2026-11-29.md`.

Pacote de evidências reproduzíveis:
`evidencias_vmtranslator_incremento04_2026-11-29.zip`.

A recomendação é encaminhar DEF-INC04-01 ao Desenvolvedor, repetir a
suíte e os dois cenários após correção e submeter nova entrega ao
Testador. O Incremento 04 não deve ser encerrado com base neste parecer.
Nenhuma autorização para o Incremento 05 é concedida ou presumida.

Nenhum arquivo de produção foi alterado. Nenhuma operação Git foi
realizada.


### 16.8. Reavaliação da correção DEF-INC04-01 (29/11/2026)

O responsável enviou `source(4)(1).zip`. O Testador calculou SHA-256
`8cd5f884f2c60d88a91f06bdfe80db612eff70950bced18dccbe1450f1bcf422`.
Esse valor **não corresponde** ao hash anteriormente documentado para
`source(4).zip` (`e20a85208155b94ddcc1a6c3299cf5e61bcc970dea97240f25a11b31df478552`).
O ZIP recebido está íntegro, contém 156 arquivos e 39 diretórios, e não
contém `.git`. A identidade histórica integral da base não foi presumida.

A árvore recebida já continha a correção. Os arquivos
`core/src/vmtranslator/vmtranslator.cpp` e
`tests/vmtranslator_tests.cpp` foram comparados byte a byte com os
arquivos do pacote corretivo `DEF-INC04-01` e eram idênticos. O patch não
foi reaplicado.

O Testador configurou e compilou o snapshot em Linux/GCC 14.2.0. Os
alvos `jack_cli`, `vmtranslator_tests`,
`vmtranslator_functional_driver`, `assemblypublisher_tests` e
`comparadorxml_regression_tests` compilaram. CTest: **5/5 PASS**,
incluindo `vmtranslator_functional_tests`.

A suíte unitária confirma:
- aceitação de `function GLOBAL 0` com `label LOOP`, `call`,
  `goto` e `return`;
- qualificação `(GLOBAL$LOOP)` e endereço `(GLOBAL$ret.1)`;
- rejeição de `return` em contexto global;
- reinicialização do contexto por arquivo e rejeição de `return` global
  em arquivo posterior, sem emissão parcial.

Os cenários normativos INC04-FUNC-01 e INC04-FUNC-02 foram reexecutados
pelo alvo funcional e passaram no emulador Hack independente.

O responsável também informou Windows GCC 13.1 / CTest **6/6 PASS**.
Como `LastTest.log` ou transcrição integral não foi anexado nesta
reavaliação, esse resultado permanece classificado como relato do
responsável, não execução independente do Testador.

**Parecer revisado: APROVADO COM RESSALVAS**, restrito ao snapshot
identificado pelo hash acima e ao escopo efetivamente testado. O
DEF-INC04-01 está corrigido e coberto por teste independente. As
ressalvas são a divergência de hash em relação ao snapshot anterior,
a ausência de log Windows integral e o uso de emulador independente,
não do Hack CPU Emulator oficial.

Este parecer substitui o REPROVADO anterior para o snapshot corrigido
avaliado. Não certifica outras versões nem autoriza automaticamente o
Incremento 05. A decisão formal de encerramento permanece com o
responsável. Nenhum arquivo de produção foi alterado e nenhuma operação
Git foi realizada.

Relatório revisado:
`relatorio_avaliacao_independente_vmtranslator_incremento04_2026-11-29.md`.


---

## 16.9. Avaliação independente — VMTranslator Incremento 05 (Bootstrap) — 29/11/2026

### Identificação do snapshot

- Pacote recebido: `source(5)_incremento05_bootstrap_impl(1).zip`.
- SHA-256: `5d60816acc75928e13d4ec6d4ecaa326c008fe774a8f4487ef2b7992454f2e43`.
- Hash informado e calculado coincidem.
- ZIP íntegro; 145 entradas. Árvore extraída: 146 arquivos regulares.
- A árvore limpa foi extraída em `/mnt/data/avalia_inc05_pristine`; build em diretório externo `/mnt/data/inc05_build_independent`.
- Nenhuma alteração em fontes ou testes originais; nenhuma operação Git.
- Referência normativa: Especificação Operacional — Bootstrap v1.1, 29/11/2026, aprovada pelo responsável.

### Ambiente e build independente

- Linux; GCC 14.2.0; CMake 3.31.6; Python 3.13.5.
- `BUILD_GUI=OFF`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`, `BUILD_VMTRANSLATOR_TESTS=ON`.
- Configuração e build concluídas com sucesso.
- CTest **5/5 PASS**:
  - comparadorxml_regression_tests;
  - vmtranslator_tests;
  - vmtranslator_functional_tests;
  - vmtranslator_cli_integration;
  - assemblypublisher_tests.

### Conformidade Bootstrap

A declaração efetiva `VMTranslationOptions { bool bootstrap = false; }` e a assinatura de `VMTranslator::translateUnit(..., const VMTranslationOptions&)` foram confirmadas no header.

`translateUnit()` executa pré-análise global antes da emissão, consome `options.bootstrap`, chama `writer_.beginTranslation()` e emite `writeBootstrap()` uma única vez quando solicitado. A CLI não foi integrada, coerente com a fronteira do Incremento 06.

O `AssemblyCodeWriter::writeBootstrap()`:
- rejeita repetição usando `bootstrapEmitted_`;
- inicializa SP com 256;
- delega à implementação existente `writeCall("Sys.init", 0, "GLOBAL$ret.0", ...)`;
- portanto reutiliza o protocolo de call do Incremento 04.

A pré-análise reserva `GLOBAL$ret.0` para Bootstrap quando solicitado, mantém a reserva absoluta para definições e referências static do programa, e planeja chamadas ordinárias sem reivindicar `.0`.

### Matriz BOOT-11 a BOOT-14

- **BOOT-11 — PASS:** Bootstrap usa `.0`; chamada ordinária global usa `.1`.
- **BOOT-12 — PASS:** segunda chamada direta a `writeBootstrap()` é rejeitada; a saída permanece byte a byte inalterada após a rejeição. A API `translateUnit()` recebe uma opção booleana e chama o mecanismo uma vez por unidade.
- **BOOT-13 — PASS:** `writeBootstrap()` reutiliza `writeCall()`; probe funcional confirmou frame e retorno.
- **BOOT-14 — PASS:** sem Bootstrap não há prólogo SP=256, salto automático a `Sys.init` ou emissão de `GLOBAL$ret.0`.

Foi também executado probe com `label ret.0` no programa e Bootstrap solicitado. A pré-análise rejeitou a colisão com `GLOBAL$ret.0` antes de emitir Assembly.

### Execução funcional

A suíte incluída executou o Assembly no emulador Hack independente Python e observou na entrada de `Sys.init`:
- SP=261, LCL=261, ARG=256.

Probe funcional adicional, com Assembly produzido pelo snapshot:
- registradores iniciais: LCL=111, ARG=222, THIS=333, THAT=444;
- entrada de `Sys.init`: SP=261, LCL=261, ARG=256, THIS=333, THAT=444;
- RAM[256..260]: endereço de retorno e valores salvos `[53,111,222,333,444]`;
- após `return`, continuação em `After.main$DONE`: SP=257, LCL=111, ARG=222, THIS=333, THAT=444; RAM[256]=123.

O emulador é independente e executa Assembly Hack; não é o Hack CPU Emulator oficial. A especificação admite emulador oficial ou equivalente independente.

### Regressão e ressalvas

CTest 5/5 PASS inclui regressões do Comparador XML, VMTranslator, funcional, CLI e AssemblyPublisher. `assemblypublisher_windows_tests` não é executado em Linux.

O responsável informou Windows 11 / MinGW GCC 13.1 / CTest 6/6, mas não houve log integral Windows anexado ao pacote e o Testador não reproduziu build Windows. O resultado permanece como relato do responsável.

A integração definitiva com CLI, descoberta de `Sys.vm`, diretórios, múltiplos arquivos e publicação é do Incremento 06 e não foi exigida nem testada. Não foi identificado caso autônomo de “otimização de loop” nos fontes/testes deste pacote; a inicialização de locais por laço Assembly permanece coberta pela regressão.

### Parecer técnico

**APROVADO COM RESSALVAS**, restrito ao pacote SHA-256 acima. Nenhum defeito normativo do Incremento 05 foi reproduzido. Ressalvas: ausência de reprodução independente Windows e uso do emulador Hack independente, não oficial.

Este parecer não declara o Incremento 05 formalmente encerrado. A decisão de aprovação final e encerramento cabe ao responsável. O Incremento 06 permanece fora do escopo e não é autorizado por este parecer.

Relatório:
`relatorio_avaliacao_independente_vmtranslator_incremento05_bootstrap_2026-11-29.md`.

Pacote de evidências:
`evidencias_vmtranslator_incremento05_bootstrap_2026-11-29.zip`.


---

## 16.10. Avaliação independente — VMTranslator Parte 2, Incremento 06 (integração final da CLI) — 29/11/2026

### Identificação e norma

- Fonte: `source(7)_incremento06_cli_integracao(2).zip`.
- SHA-256: `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
- ZIP íntegro; 146 entradas.
- Especificação: `JackCompiler_Incremento06_Especificacao_Operacional_Revisao_v1.2(2).md`.
- SHA-256 da especificação: `28154fd0febef1085ce81ab4c763803b07517871db37e13a7be87acaa5781715`.
- Embora o texto da v1.2 ainda contivesse um estado documental anterior de proposta pendente, o responsável confirmou expressamente que a especificação foi aprovada. O Testador a tratou como normativa.
- Referência Nand2Tetris: `nand2tetris(1).zip`, SHA-256 `296dcde294d7e3d45fba62f82835f2a31e0efcf7e11bd7b507fab16acbb6d409`, 478 entradas, ZIP íntegro.

### Build e testes automatizados

**Linux — execução independente do Testador**
- GCC 14.2.0; CMake 3.31.6.
- Build do snapshot concluído.
- CTest **5/5 PASS**: `comparadorxml_regression_tests`, `vmtranslator_tests`, `vmtranslator_functional_tests`, `vmtranslator_cli_integration`, `assemblypublisher_tests`.
- `assemblypublisher_windows_tests` não registrado no Linux por ser específico de Windows.

**Windows — execução do responsável**
- Ambiente Windows PowerShell 5.1, build `build-inc06-mingw1310`.
- Transcrição integral fornecida: CTest **6/6 PASS**, incluindo `assemblypublisher_windows_tests`.
- Tempo total: 7,86 s.
- Proveniência: execução do responsável, não execução direta do Testador.

### Matriz CLI-06-01 a CLI-06-17

- CLI-06-01 arquivo individual: PASS.
- CLI-06-02 `Sys.vm` individual sem Bootstrap: PASS.
- CLI-06-03 diretório com `Sys.vm`, Bootstrap único: PASS.
- CLI-06-04 diretório sem `Sys.vm`, sem Bootstrap: PASS.
- CLI-06-05 `Sys.vm` apenas em subdiretório, sem Bootstrap: PASS.
- CLI-06-06 unidade multi-arquivo e ordenação determinística: PASS.
- CLI-06-07 pré-análise global e referências cross-file: PASS.
- CLI-06-08 definições conflitantes rejeitadas antes da publicação e destino preservado: PASS.
- CLI-06-09 isolamento de `static` por nome-base: PASS.
- CLI-06-10 erro em arquivo posterior impede publicação parcial e preserva destino byte a byte: PASS.
- CLI-06-11 diretório sem VM retorna código 2 e não altera destino: PASS.
- CLI-06-12 entradas inválidas rejeitadas: PASS.
- CLI-06-13 caminhos Unicode e espaços: PASS em Linux e Windows.
- CLI-06-14 determinismo da saída: PASS.
- CLI-06-15 falha de publicação integrada à CLI: PASS em Linux; ressalva de que a mesma falha integrada não foi reproduzida no Windows. CTest Windows 6/6 inclui os testes nativos do publicador.
- CLI-06-16 regressão `--compile` e `--help`: PASS.
- CLI-06-17 CTest: Linux 5/5; Windows 6/6: PASS.

**Detalhe CLI-06-13 Windows:** o responsável copiou `Main.vm` e `Sys.vm` para `C:\Teste JackCompiler\CLI06 Unicode ç - Teste\Entrada com espaços`, executou `jack_cli.exe --translate` sobre o diretório e obteve código 0 e `Entrada com espaços.asm` de 1.029 bytes no destino esperado. A saída textual do terminal exibiu acentuação corrompida, sem afetar a resolução do caminho nem a publicação. Registrado como observação de codificação do console, não como falha funcional.

### Project 08 — testes oficiais

Os seis cenários foram traduzidos pelo snapshot e executados em emulador Hack independente, com comparação aos arquivos `.cmp` oficiais. O Hack CPU Emulator oficial com GUI não estava disponível; a especificação admite emulador equivalente independente.

- BasicLoop — arquivo individual, sem Bootstrap: PASS.
- FibonacciSeries — arquivo individual, sem Bootstrap: PASS.
- SimpleFunction — arquivo individual, sem Bootstrap: PASS.
- NestedCall — diretório com `Sys.vm`, Bootstrap habilitado: PASS.
- FibonacciElement — diretório com `Main.vm` e `Sys.vm`, Bootstrap habilitado: PASS.
- StaticsTest — diretório com `Class1.vm`, `Class2.vm` e `Sys.vm`, Bootstrap habilitado: PASS.

Resultado: **6/6 PASS**. Não foi criada exceção para NestedCall.

### Project 07 — regressão

Execução em emulador Hack independente e comparação com resultados `.cmp` oficiais:
- SimpleAdd: PASS.
- StackTest: PASS.
- BasicTest: PASS.
- PointerTest: PASS.
- StaticTest: PASS.

Resultado: **5/5 PASS**.

### Inspeção de integração

O snapshot usa uma chamada de `VMTranslator::translateUnit()` para a unidade; coleta arquivos `.vm` diretamente no diretório, ordena deterministicamente e detecta `Sys.vm` apenas no nível superior; configura Bootstrap conforme arquivo/diretório; reutiliza `AssemblyPublisher`; mantém `--compile` e `--help`. Não foi reproduzida regressão nos cenários examinados.

### Parecer

**APROVADO COM RESSALVAS**, restrito ao snapshot SHA-256 acima e aos cenários examinados.

Ressalvas:
1. Windows CTest e CLI-06-13 foram executados pelo responsável e fornecidos por transcrição, não reproduzidos diretamente pelo Testador em Windows.
2. CLI-06-15 teve fault injection integrado à CLI reproduzido em Linux; no Windows, os testes nativos do publicador passaram, mas o mesmo fault injection integrado não foi repetido.
3. Project 07/08 foram executados em emulador Hack independente, não no Hack CPU Emulator oficial; resultados comparados com `.cmp` oficiais.
4. Mensagens acentuadas no console Windows exibiram mojibake, sem falha na leitura/publicação de caminho Unicode.
5. Nenhuma operação Git foi realizada ou verificada.

### Decisão formal do responsável — encerramento do Incremento 06

Em manifestação explícita nesta conversa, o responsável pelo projeto **aprovou o encerramento formal do Incremento 06**.

A partir dessa decisão:

- **Status do Incremento 06: ENCERRADO.**
- O parecer técnico **APROVADO COM RESSALVAS** permanece inalterado e documenta o alcance e as limitações da avaliação independente.
- As ressalvas registradas não impediram a decisão do responsável de encerrar o incremento.
- O encerramento é uma decisão do responsável pelo projeto, distinta do parecer técnico do Testador.
- Não se presume, por essa decisão, que tenham sido realizados commit, tag, release, push ou quaisquer operações Git. Nenhuma operação Git foi executada ou verificada pelo Testador.
- A avaliação permanece vinculada ao snapshot identificado pelo SHA-256 registrado neste handoff.

**Registro de decisão:** confirmação explícita do responsável, recebida em 29/11/2026.

Relatório: `relatorio_avaliacao_independente_vmtranslator_incremento06_2026-11-29.md`.


---

## 16.11. Validação independente posterior — correção POSIX do AssemblyPublisher — 29/11/2026

### Identificação e proveniência

- Pacote recebido: `compilador.zip`.
- SHA-256: `00e93c162299ee8ffb278870d56e0e824b16a4b7a194fffc15b8f207f5d8c8a2`.
- 54 entradas, ZIP íntegro; não é checkout completo (não inclui `core/` nem `third_party/`).
- Para compilar sem alterar o pacote, Testador aplicou os arquivos recebidos sobre a base completa Incremento 06 `source(7)_incremento06_cli_integracao(2).zip`, SHA-256 `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
- Quatro arquivos diferem da base: `assemblypublisher.h`, `assemblypublisher.cpp`, `compilador_vm_cli.cpp`, `assemblypublisher_tests.cpp`.
- A avaliação refere-se à composição dos dois ZIPs, não a commit Git. Nenhuma operação Git foi feita.

### Ambiente e regressão geral

- Linux x86_64, kernel 6.18.57, glibc 2.41.
- GCC 14.2.0; CMake 3.31.6.
- Configuração `BUILD_GUI=OFF`, `BUILD_VMTRANSLATOR_TESTS=ON`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
- Build completo PASS.
- CTest Linux **5/5 PASS**: comparadorxml_regression_tests, vmtranslator_tests, vmtranslator_functional_tests, vmtranslator_cli_integration, assemblypublisher_tests.

### Testes nativos POSIX executados pelo Testador

O Testador compilou harnesses temporários fora da árvore de produção e usou `LD_PRELOAD` para falhas determinísticas de `rename()` e `unlink()`. Não alterou código de produção.

- A01 primeira rename falha: PASS; destino original preservado, temporário limpo.
- A02 segunda rename falha e rollback funciona: PASS; conteúdo original restaurado, backup consumido, temporário limpo, errno original preservado.
- A03 publicação e rollback falham: PASS com ressalva; backup e temporário preservados, caminhos informados. O errno secundário de restauração é perdido no sentinel `UINT32_MAX`.
- A04 destino novo: PASS; destino publicado e temporário removido.
- A05 substituição normal: PASS; novo conteúdo publicado e backup/temporário removidos.
- B01 colisão de temporário existente: PASS; conteúdo preservado e próximo nome usado.
- B02 colisões sucessivas `.tmp.0`/`.tmp.1`: PASS; próximo nome `.tmp.2`.
- B03 dois processos reservando simultaneamente: PASS em 50 rodadas; nomes exclusivos distintos.
- B04 permissões: PASS; modo efetivo 0600 sob umask 0022/0077 e 000 sob ummask 0777.
- C01 destino já existente: PASS; `link()` retorna EEXIST (17), destino e fonte preservados.
- C02 destino inicialmente inexistente, dois processos concorrentes: PASS em 50 rodadas; exatamente um sucesso e uma recusa EEXIST.
- C02 substituição de destino existente com concorrente criando destino entre as duas renames: **FAIL — DEF-POSIX-01**. A segunda rename sobrescreve o arquivo concorrente.
- C02 concorrente cria caminho de backup entre `exists()` e primeira rename: **FAIL — DEF-POSIX-02**. A rename sobrescreve o arquivo concorrente no backup.
- C03 colisão EEXIST: a API nativa preserva temporário; wrapper de publicação faz cleanup do temporário em falha.
- D01 publicação normal: PASS; temporário removido.
- D02 resíduos: A01/A02 limpam temporário; A03 preserva backup e temporário.
- D03 falha de unlink após link: **FAIL — DEF-POSIX-03**. Destino é publicado, temporário órfão permanece, mas `unlink()` é ignorado e nenhum aviso/caminho é informado. Reproduzido também na CLI real, que retornou 0 e imprimiu sucesso enquanto deixou `SimpleAdd.asm.tmp.0` (85 bytes).

### Limitações conhecidas

- **Janela reserva/reabertura:** `open(O_EXCL)` reserva e fecha o descritor; o writer reabre pelo caminho com `ofstream(..., trunc)`. Risco estático confirmado em diretório compartilhado: outro processo com permissão no diretório pode substituir o caminho entre as operações. Não reproduzido na CLI por depender de sincronização precisa. Recomendação: manter o descritor aberto e gravar nele.
- **Falha de unlink:** reproduzida, sem diagnóstico. DEF-POSIX-03.
- **Estresse concorrente:** 50 rodadas com dois processos para reserva e publicação de destino novo; todas corretas. Não é estresse de alta carga. As corridas de substituição/backup foram reproduzidas deterministicamente.

### Regressão Project 07

Os cinco projetos foram traduzidos pelo `jack_cli` da árvore avaliada e executados em emulador Hack independente, comparando RAM com `.cmp` oficiais:
- SimpleAdd PASS;
- StackTest PASS;
- BasicTest PASS;
- PointerTest PASS;
- StaticTest PASS.

Resultado: **5/5 PASS**. Emulador independente, não CPU Emulator oficial.

### Regressão Windows — evidência externa

- `build-posix-review.zip`, SHA-256 `682f445873aa685fbeed3d4824bdc4caabe66ba461c0717fecb01e6f7fd0e674`.
- `LastTest.log` registra CTest Windows 6/6 PASS, incluindo `assemblypublisher_windows_tests`.
- Evidência fornecida pelo responsável/Desenvolvedor e inspecionada, não compilada/executada independentemente pelo Testador.
- Fonte mantém `CreateFileW(..., CREATE_NEW, ...)` e testes Windows existentes.

### Defeitos e riscos

- **DEF-POSIX-01 — Alta:** substituição de destino existente pode sobrescrever arquivo criado concorrentemente entre as renames. Reproduzido.
- **DEF-POSIX-02 — Alta:** nome de backup escolhido por `exists()` pode ser ocupado concorrentemente e sobrescrito pela rename. Reproduzido.
- **DEF-POSIX-03 — Média:** falha de `unlink()` deixa temporário órfão sem warning/caminho. Reproduzido.
- **Risco POSIX-01 — Médio:** descritor temporário fechado e reabertura por caminho permite janela de substituição. Inspeção estática.

### Parecer

**REPROVADO — retornar ao Desenvolvedor.** Apesar dos testes de rollback, reserva inicial e publicação em destino novo passarem, DEF-POSIX-01 e DEF-POSIX-02 comprometem a garantia de não sobrescrita concorrente e integridade. DEF-POSIX-03 deixa resíduo sem diagnóstico. Risco POSIX-01 também requer avaliação.

Não avançar esta correção para homologação. Corrigir os três defeitos e avaliar o risco da janela de temporário antes de nova avaliação independente.

Relatório: `relatorio_validacao_independente_correcao_posix_assemblypublisher_2026-11-29.md`.

**Nota de continuidade:** o encerramento formal anterior do Incremento 06 permanece inalterado por decisão do responsável. Esta é uma avaliação posterior de uma correção de publicação POSIX, não uma reabertura administrativa do Incremento 06.


---

## Reavaliação independente — AssemblyPublisher Linux v2 — 29/11/2026

### Artefato e rastreabilidade

- Pacote: `JackCompiler_AssemblyPublisher_Linux_fix_v2.zip`.
- SHA-256: `01e83f092307aad8809247108e908b1cab80cb0470e7f00a176784ab34130403`.
- ZIP íntegro, 189 entradas; 150 arquivos regulares extraídos.
- Build completo Linux executado a partir da árvore recebida.
- Relatório do Desenvolvedor: SHA-256 `f13c6c076bf3b85ae2549457c70815899c525ce19c4ac3046e16af290700749d`.
- A base `source(8).zip` citada não foi anexada; não foi possível confirmar diretamente o diff declarado de quatro arquivos em relação a ela.
- Nenhuma operação Git. Nenhum fonte de produção alterado pelo Testador.

### Ambiente e suíte geral

- Linux x86_64, kernel 6.18.57, glibc 2.41, overlayfs.
- GCC 14.2.0; CMake 3.31.6.
- Build completo PASS.
- CTest **5/5 PASS**: comparadorxml_regression_tests, vmtranslator_tests, vmtranslator_functional_tests, vmtranslator_cli_integration, assemblypublisher_tests.

### Testes POSIX independentes

Harnesses temporários e `LD_PRELOAD` externo foram usados para injeção determinística de `renameat2`, `write`, `fsync` e `close`. Processos independentes foram sincronizados por pipes.

- A01 falha inicial `EACCES`: PASS.
- A02 segunda movimentação `ENOSPC`, rollback bem-sucedido: PASS; original restaurado byte a byte.
- A03 publicação/rollback sem sucesso devido a destino concorrente: PASS; destino concorrente, backup original e temporário preservados.
- A04 publicação em destino novo: PASS.
- A05 substituição normal: PASS.
- B01 nome de backup ocupado: PASS; nome alternativo.
- B02 backup base e `.1` ocupados: PASS; ambos preservados e tentativa alternativa usada.
- B03 reserva de temporário com `.tmp.0` preexistente: PASS; `.tmp.1` escolhido, conteúdo preexistente preservado.
- B04 modos observados com umask 0022/0077/0777: 0600/0600/000, PASS.
- C01 destino criado concorrentemente entre backup e publicação: PASS; EEXIST e três arquivos recuperáveis preservados.
- C02 publicação concorrente em destino inicialmente inexistente: PASS em 50/50 rodadas; exatamente um sucesso e uma recusa EEXIST.
- D01 publicação normal sem resíduos: PASS.
- D05 write error injetado: CLI code 5, temporário removido, PASS.
- D06 fsync error injetado: CLI code 5, temporário removido, PASS.
- D07 close error injetado: CLI code 5, temporário removido, PASS.
- D08 EINTR no primeiro write: repetição e publicação bem-sucedida, PASS.
- E diagnósticos POSIX: PASS; erros identificados como `renameat2(RENAME_NOREPLACE)`, sem mensagem Windows.
- G `ENOSYS`, `EOPNOTSUPP` e `EINVAL` injetados: falha segura, sem fallback, destino original preservado, PASS.
- H criação exclusiva/permissões: PASS para colisão e modos 0600/0600/000 sob umask 0022/0077/0777.
- J Project 07: SimpleAdd, StackTest, BasicTest, PointerTest e StaticTest, 5/5 PASS em emulador Hack independente e comparação com `.cmp` oficiais.

### Risco residual de temporário

O descritor criado por `open(O_CREAT|O_EXCL|O_WRONLY,0600)` permanece aberto e a CLI escreve por `write()`, trata EINTR, executa fsync e close; não reabre com `ofstream(...,trunc)`. Essa parte corrige o risco anterior.

Foi reproduzida a limitação reconhecida pelo Desenvolvedor: após close e antes da publicação, um agente com controle do diretório pode substituir o nome temporário e fazer a CLI publicar o objeto que passou a ocupar o nome. É risco residual dentro do modelo declarado, no qual o diretório de saída deve ser controlado pelo usuário/processo da CLI. Não foi classificado como defeito impeditivo sob esse contrato.

Também não há `fsync()` explícito do diretório pai depois do rename; não se deve prometer persistência da entrada de diretório diante de queda de energia.

### Windows e demais plataformas

- Windows/MinGW: **NÃO EXECUTADO** por indisponibilidade de toolchain/ambiente Windows.
- POSIX não Linux: branch `ENOTSUP` inspecionada, mas macOS/BSD não compilados.
- Kernel/filesystem realmente sem suporte: não executado; erros ENOSYS/EOPNOTSUPP/EINVAL foram injetados.

### Comparação com reprovação anterior

- DEF-POSIX-01: corrigido e testado PASS.
- DEF-POSIX-02: corrigido e testado PASS.
- DEF-POSIX-03: corrigido pela publicação com renameat2, sem link/unlink.
- Risco POSIX-01: corrigida a reabertura do temporário durante gravação; risco residual após close/pré-rename permanece dentro do limite de confiança do diretório declarado.

### Parecer

**INCONCLUSIVO — validação Linux favorável; gate Windows pendente.**

A v2 corrigiu os três defeitos anteriores no Linux e passou nos testes independentes executados. A aprovação multiplataforma fica pendente da compilação e execução Windows/MinGW, explicitamente exigidas na solicitação. A rastreabilidade do diff relativo à base source(8).zip também permanece parcialmente não verificada porque essa base não foi anexada.

Relatório: `relatorio_reavaliacao_independente_assemblypublisher_linux_v2_2026-11-29.md`.

O encerramento formal do Incremento 06 permanece inalterado. Esta é uma avaliação posterior da correção do AssemblyPublisher, não uma reabertura administrativa daquele incremento.

---

## Nova fase — Reavaliação independente AssemblyPublisher v2.1 (29/11/2026)

### Identidade

- Pacote: `JackCompiler_AssemblyPublisher_Linux_fix_v2.1_Windows_compile_fix.zip`.
- SHA-256: `f322bbce961d240c591d7569508d67bf7068e51727c2cc3663c57d8cb105a5f9`.
- Duas cópias recebidas, hashes idênticos; ZIP íntegro, 189 entradas / 150 arquivos regulares.
- Comparação direta v2.1 × v2: somente `cli/src/compilador_vm_cli.cpp` difere.
- `source(8).zip` não foi anexado nesta fase; diff independente contra a base declarada continua pendente. Não substituir por `source(7)`.

### Build e testes independentes Linux

- Linux x86_64, kernel 6.18.57; GCC 14.2.0; CMake 3.31.6.
- Configuração limpa com `BUILD_GUI=OFF`, `BUILD_VMTRANSLATOR_TESTS=ON`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
- Build completo PASS; `ctest -N` registrou 5 testes; CTest 5/5 PASS.
- `jack_cli --help` PASS.

### Testes dinâmicos AssemblyPublisher v2.1

Harnesses e shims externos à árvore de produção, compilados contra o código v2.1:

- DEF-POSIX-01: destino criado concorrentemente após backup — PASS; concorrente, backup original e temporário novo preservados; diagnóstico lista caminhos.
- DEF-POSIX-02: colisão de backup base e `.1` — PASS; concorrentes preservados e nome alternativo usado.
- Falha inicial EACCES — PASS; original preservado.
- Segunda movimentação ENOSPC — PASS; rollback preservou original.
- Falha de publicação e rollback — PASS COM OBSERVAÇÃO; três objetos recuperáveis preservados e caminhos informados.
- ENOSYS/EOPNOTSUPP/EINVAL injetados — PASS; falha segura sem fallback.
- Concorrência de dois processos em destino inicialmente ausente — 50/50 PASS.
- Colisão `*.asm.tmp.0` — PASS; conteúdo preexistente preservado.
- Modos sob diferentes `umask`, diretório sem permissão de escrita e falhas de permissão de movimentação/remoção — NÃO EXECUTADOS nesta fase; não transferir automaticamente para v2.1 a evidência de umask obtida na avaliação v2.
- write EIO, fsync EIO e close EIO — PASS; CLI code 5, diagnóstico específico e temporário removido.
- EINTR no primeiro write — PASS; retry e publicação bem-sucedida.
- DEF-POSIX-03: caminho Linux não depende de link/unlink para publicar; sem resíduos nos caminhos normais testados — PASS.
- Risco POSIX-01: gravação por descritor originalmente reservado confirmada; janela pós-close/pré-rename reproduzida e registrada como risco residual dentro do modelo de diretório confiável.

### Regressão funcional

- Project 07: SimpleAdd, StackTest, BasicTest, PointerTest e StaticTest traduzidos pela CLI v2.1 — 5/5 PASS.
- Emulação Hack e comparação `.cmp` não foram repetidas nesta fase. Resultado de emulador Python 5/5 da v2 permanece histórico e não é atribuído como execução v2.1.

### Windows e proveniência

- Handoff do Desenvolvedor inspecionado: GCC 13.1.0/MinGW, build PASS, `ctest -N` com seis testes, CTest 6/6 PASS incluindo `assemblypublisher_windows_tests`, `jack_cli.exe --help` PASS.
- Proveniência: resultados executados pelo responsável, não pelo Testador.
- Testador não dispunha de Windows/MinGW/Wine; build/CTest independentes Windows e tradução/publicação operacional Windows não executados.
- Inspeção do teste Windows indica cobertura útil, mas limitada: destino concorrente inicialmente ausente e destino bloqueado; não cobre toda a matriz de rollback/fault injection.

### Riscos e parecer

- Diretório de saída deve ser confiável; janela pós-close/pré-rename permite substituição do pathname por agente com permissão no diretório.
- Sem fsync explícito do diretório pai; não prometer durabilidade da entrada de diretório após queda de energia.
- Kernel/filesystem real sem renameat2, macOS e BSD não testados; somente inspeção e injeção de erros.
- Base source(8) ausente; Windows independente pendente; Project07 sem emulação nesta fase.

**Parecer: INCONCLUSIVO — validação Linux independente favorável; rastreabilidade integral e Windows independente pendentes.** Não foram encontrados defeitos reincidentes bloqueantes nos cenários POSIX executados. A v1 REPROVADA e a v2 INCONCLUSIVA permanecem preservadas; esta é uma seção nova e independente.

Relatório: `relatorio_reavaliacao_independente_assemblypublisher_v2_1_2026-11-29.md`.


---

## Nova fase — Avaliação independente AssemblyPublisher / VM Translator v2.2 (29/11/2026)

### Identidade e rastreabilidade

- Pacote: `JackCompiler_AssemblyPublisher_v2.2_HackAssembly_fix_candidate(2).zip`.
- SHA-256: `d46616fc0b1c1d7c5b16a6caf2fc3c57f500583c092d05de59dd2f7cbe8336a9` — corresponde ao hash esperado.
- ZIP íntegro; 151 arquivos regulares.
- Base `source(8)(3).zip`: SHA-256 `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9` — corresponde ao hash esperado; ZIP íntegro.
- Project 07 `7(1).zip`: SHA-256 `1f7801c2c187e2721eef992935bf1ef76a977efd2575f5d9379c895249c8663c`; ZIP íntegro.
- Comparação v2.2 × v2.1: nenhum arquivo removido; cinco arquivos de código/teste modificados e um relatório técnico novo.
- Arquivos modificados: `core/src/vmtranslator/assemblycodewriter.cpp`, `tests/vmtranslator_cli_integration.cmake`, `tests/vmtranslator_functional_driver.cpp`, `tests/vmtranslator_functional_tests.py`, `tests/vmtranslator_tests.cpp`.
- A única alteração de produção no `assemblycodewriter.cpp` é `Add`: `M=M+D` → `M=D+M`. AssemblyPublisher não foi alterado.
- Comparação com `source(8)` encontrou nove arquivos comuns com conteúdo diferente, correspondentes às alterações da frente AssemblyPublisher/CLI preexistentes na v2.1 e às cinco alterações VM Translator da v2.2; o relatório v2.2 é o único arquivo adicional do pacote.

### Build e testes independentes Linux

- Ambiente: Linux x86_64; GCC/G++ 14.2.0; CMake 3.31.6.
- Configuração CMake limpa com `BUILD_GUI=OFF`, `BUILD_VMTRANSLATOR_TESTS=ON`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` — PASS.
- Build completo — PASS.
- `ctest -N`: cinco testes registrados.
- CTest — **5/5 PASS**: `comparadorxml_regression_tests`, `vmtranslator_tests`, `vmtranslator_functional_tests`, `vmtranslator_cli_integration`, `assemblypublisher_tests`.
- `jack_cli --help` — PASS.

### Project 07 — tradução independente

Pacote recebido contém SimpleAdd, StackTest, BasicTest, PointerTest e StaticTest com `.vm`, `.tst`, `.cmp` e variantes `*VME.tst`.

- CLI traduziu os cinco `.vm`; cinco códigos de saída 0 e cinco arquivos `.asm` gerados.
- Os arquivos foram extraídos para diretório isolado; os ZIPs originais não foram modificados.
- Inspeção estática de `dest/comp/jump`:
  - SimpleAdd: 12 C-instructions; nenhuma forma fora da tabela canônica verificada.
  - StackTest: 271 C-instructions; observadas `M=M&D` e `M=M|D` nas linhas 484 e 496.
  - BasicTest: 127 C-instructions; nenhuma forma fora da tabela canônica verificada.
  - PointerTest: 68 C-instructions; nenhuma forma fora da tabela canônica verificada.
  - StaticTest: 41 C-instructions; nenhuma forma fora da tabela canônica verificada.
- A tabela canônica Hack lista `D&M` e `D|M`, não `M&D` e `M|D`. A alteração v2.2 não modifica os casos `And` e `Or`; a ressalva aparenta ser preexistente. Embora o relatório do Desenvolvedor registre preservação por orientação anterior, a compatibilidade oficial dessas duas formas não foi demonstrada.
- Não foi executado assembler oficial, CPU Emulator oficial, `.tst` nem comparação `.cmp`.

### Validações pendentes e parecer

- Build/CTest Windows/MinGW independente — NOT EXECUTED.
- Assembler oficial Nand2Tetris — NOT EXECUTED.
- CPU Emulator oficial — NOT EXECUTED.
- Execução dos cinco `.tst` oficiais e comparação dos `.cmp` — NOT EXECUTED.
- Inspeção estática de StackTest — PASS WITH OBSERVATION; duas computações não canônicas identificadas.

**Parecer: INCONCLUSIVO — correção `add` aprovada na validação Linux independente; tradução CLI dos cinco Project 07 aprovada; homologação oficial dos Assembly e execução dos testes `.tst`/`.cmp` pendentes.** A ressalva `M=M&D`/`M=M|D` em StackTest precisa ser esclarecida ou corrigida e submetida ao assembler oficial antes de declarar o Project 07 validado.

Relatório: `relatorio_avaliacao_independente_assemblypublisher_v2_2_2026-11-29.md`.

Nenhum código de produção foi modificado durante esta avaliação. Nenhuma operação Git foi realizada.

---

## Nova fase — Avaliação independente AssemblyPublisher / VMTranslator v2.3 (29/11/2026)

### Identidade e rastreabilidade

- Pacote: `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`.
- SHA-256: `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d` — hash conferido; ZIP íntegro, 152 entradas.
- Base declarada `source(8).zip` (arquivo recebido nesta sessão como `source(8)(4).zip`): SHA-256 `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9` — hash conferido; ZIP íntegro.
- v2.2: SHA-256 `d46616fc0b1c1d7c5b16a6caf2fc3c57f500583c092d05de59dd2f7cbe8336a9`.
- Relatório técnico do Desenvolvedor v2.3: SHA-256 `b9f4acd8327acdcfe798de953541ccfc2fedbe58b4512a0a9aafa2d02d8504a5`.
- Handoff Desenvolvedor v2.3: SHA-256 `8ffe905dac60fe46d4e5a0a0662b1ef16ee978e27d526540c30291a5d5b244b1`.
- Comparação direta v2.2 × v2.3: nenhum arquivo removido; um relatório novo; quatro arquivos modificados: `core/src/vmtranslator/assemblycodewriter.cpp`, `tests/vmtranslator_cli_integration.cmake`, `tests/vmtranslator_functional_tests.py`, `tests/vmtranslator_tests.cpp`.
- Histórico das correções: a v2.2 corrigiu `add`, passando a emitir `M=D+M`; a v2.3 preservou essa correção e acrescentou `and` (`M=D&M`) e `or` (`M=D|M`).
- Formas canônicas confirmadas nos cenários avaliados:

  | Operação VM | Assembly Hack canônico |
  |---|---|
  | `add` | `M=D+M` |
  | `and` | `M=D&M` |
  | `or` | `M=D|M` |

- Os testes unitários `vmtranslator_tests`, funcionais `vmtranslator_functional_tests` e de integração CLI `vmtranslator_cli_integration` passaram a exigir as formas canônicas e rejeitar as formas anteriores (`M=M+D`, `M=M&D`, `M=M|D`). A confirmação desses mnemônicos não equivale à homologação integral da VMTranslator.
- AssemblyPublisher não foi alterado: `cli/include/jack/cli/assemblypublisher.h` e `cli/src/assemblypublisher.cpp` são bit a bit idênticos entre v2.2 e v2.3.
- A comparação acumulada com source(8) mostra as alterações anteriores acumuladas e artefatos de build removidos da base; a comparação direta v2.2 × v2.3 é a referência para isolar o escopo específico desta versão.

### Build e testes independentes Linux

- Ambiente: Debian GNU/Linux 13 (trixie), x86_64; kernel 6.18.57; GCC/G++ 14.2.0; CMake 3.31.6; Python 3.13.5.
- Configuração CMake limpa (`BUILD_GUI=OFF`, `BUILD_VMTRANSLATOR_TESTS=ON`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`): PASS.
- Build completo: PASS.
- CTest: **5/5 PASS** — `comparadorxml_regression_tests`, `vmtranslator_tests`, `vmtranslator_functional_tests`, `vmtranslator_cli_integration`, `assemblypublisher_tests`.
- `jack_cli --help`: PASS.
- Tradução manual independente de VM contendo `add`, `and`, `or`: PASS; saída contém `M=D+M`, `M=D&M`, `M=D|M` e não contém `M=M+D`, `M=M&D`, `M=M|D`.

### Build/CTest Windows — evidência do responsável e avaliação independente

- O responsável informou build Windows com MinGW GCC 13.1.0: **PASS**.
- Na execução de CTest dessa configuração, o CTest retornou `No tests were found`; a opção `BUILD_VMTRANSLATOR_TESTS` não estava habilitada. Portanto, esse resultado não é PASS nem FAIL de CTest Windows.
- Build/CTest Windows independentes pelo Testador: **NOT EXECUTED**. Não se transfere para a v2.3 o resultado CTest Windows 6/6 registrado historicamente para a v2.1.

### Project07 — tradução no Windows

O usuário executou a CLI precompilada v2.3 em `C:\Teste JackCompiler\build-cli-v2.3-gcc13\jack_cli.exe`, com as DLLs `libwinpthread-1.dll`, `libstdc++-6.dll` e `libgcc_s_seh-1.dll` presentes junto ao executável. `jack_cli --help` terminou com código 0. O script de preparação criou cópias isoladas, comparou SHA-256 origem/cópia, traduziu cada arquivo e verificou a geração do `.asm`.

Diretório de saída: `C:\Teste JackCompiler\validacao-v2.3\Project07-ASM-20261129-200341`.

| Projeto | Exit code | SHA-256 `.vm` original | SHA-256 `.asm` gerado | Resultado |
|---|---:|---|---|---|
| SimpleAdd | 0 | `A320931FF936DDD1BED3D1F2A18DD36774D287F590E81CD81BFEB7F96B976051` | `47A72332CC80366D9541628E3EA3B6DCAAB87738DDFE1213467E6649EA6251AC` | PASS |
| StackTest | 0 | `D38A3EBF31ACFC40D6E51FE7D0D848237E48EC264DD77307734A922BF52443F3` | `9972315B67C59E182F2D3E0BA3AA720B4A228400049393A9EFE128FB6913B17E` | PASS |
| BasicTest | 0 | `3EF8C683B00FFFBD0C062155EE67C05BFE928894773F1536E2AB6A512E5FE11A` | `5C931FA9B0EA73137B8C0ED91A2DFF7C8E2E4B06A62BFF66934CFE680199EE73` | PASS |
| PointerTest | 0 | `197ACE2179ED68D2359B29A4E44DFF204C3176B13A87025C136EEEA17236F777` | `BEB9885539FD5DD523CAD72CEABA767A55C8A3F12D14BF1404B458F5E2C7AE48` | PASS |
| StaticTest | 0 | `8CB9EA48C2BE3175387CC24119A1561F8119EEFEAC91DB09690B0F38983BCCA1` | `4B535690F3498F3710DFC12273FC8B433132F4B0DDFDE3F4ADBFFEBFC1B8D180` | PASS |

**Tradução Windows: 5/5 PASS.** Esta é evidência fornecida pelo usuário e analisada pelo Testador; não equivale a build limpo ou CTest Windows executado independentemente pelo Testador.

### Project07 — execução na IDE online oficial Nand2Tetris

Foi respeitada a metodologia definida pelo responsável: ROM `.asm` gerada pelo JackCompiler v2.3 no diretório isolado; script `.tst` original do Project07; montagem/execução exclusivamente na IDE online oficial `https://nand2tetris.github.io/web-ide/cpu/`. Nenhuma ferramenta local Assembler/CPUEmulator foi utilizada. A primeira execução com o script `Default` (loop `repeat { ticktock; }`) não foi contabilizada; foram executados os scripts oficiais específicos.

| Projeto | Script | Passos | Saídas | Diff Table observada | Resultado vs `.cmp` |
|---|---|---:|---:|---|---|
| SimpleAdd | `SimpleAdd.tst` | 63 | 2 | RAM[0]=257; RAM[256]=15 | PASS |
| StackTest | `StackTest.tst` | 1005 | 4 | RAM[0]=266; RAM[256]=-1; RAM[257]=0; RAM[258]=0; RAM[259]=0; RAM[260]=-1; RAM[261]=0; RAM[262]=-1; RAM[263]=0; RAM[264]=0; RAM[265]=-91 | PASS |
| BasicTest | `BasicTest.tst` | 603 | 2 | RAM[256]=472; RAM[300]=10; RAM[401]=21; RAM[402]=22; RAM[3006]=36; RAM[3012]=42; RAM[3015]=45; RAM[11]=510 | PASS |
| PointerTest | `PointerTest.tst` | 453 | 2 | RAM[256]=6084; RAM[3]=3030; RAM[4]=3040; RAM[3032]=32; RAM[3046]=46 | PASS |
| StaticTest | `StaticTest.tst` | 203 | 2 | RAM[256]=1110 | PASS |

Os valores observados coincidem com os cinco arquivos `.cmp` do pacote Project07. As capturas fornecidas pelo responsável mostram a ROM, o `.tst` correspondente e a aba Diff Table. **Resultado revisado: 5/5 PASS** para os cinco casos específicos avaliados. A tradução CLI no Windows e a execução na IDE online foram realizadas pelo responsável; as evidências foram fornecidas por ele e analisadas pelo Testador, que verificou a correspondência com os resultados esperados. Não se tratou de sessão automatizada nem de execução controlada pessoalmente pelo Testador. Nenhuma ferramenta local independente Assembler/CPUEmulator foi utilizada nessa validação. O resultado não deve ser generalizado para todos os comandos VM ou todos os programas possíveis.

### AssemblyPublisher — regressão e pendências preservadas

- O código de produção do AssemblyPublisher é idêntico entre v2.2 e v2.3.
- `assemblypublisher_tests` passou como parte do CTest Linux 5/5.
- Os testes dinâmicos extensos de concorrência, EACCES/ENOSPC, rollback, reserva de backup, `renameat2`, `write`, `fsync`, `close` e EINTR executados na v2.1 **não foram repetidos na v2.3**. Não atribuir os resultados históricos à v2.3.
- Regressão dinâmica Windows/MinGW do AssemblyPublisher: **NOT EXECUTED**.
- Build/CTest Windows/MinGW independente pelo Testador: **NOT EXECUTED**.
- Repetição na v2.3 da matriz dinâmica extensa executada na v2.1 — concorrência, EACCES/ENOSPC, rollback, reserva de backup, `renameat2`, `write`, `fsync`, `close` e EINTR —: **não realizada**. A identidade dos arquivos de produção entre v2.2 e v2.3 não comprova repetição dos testes.
- Limitações residuais conhecidas (não são novos defeitos identificados na v2.3):
  1. Agente com permissão de escrita no diretório pode substituir o pathname temporário após o fechamento do descritor e antes da publicação.
  2. Não há `fsync()` explícito do diretório pai após a renomeação; não há garantia documentada de durabilidade da entrada do diretório após queda de energia.
  3. POSIX não Linux não foi validado; a estratégia retorna `ENOTSUP` fora do Linux.

### Parecer v2.3

**INCONCLUSIVO — correções `add`/`and`/`or` confirmadas; Linux independente favorável; Project07 Windows 5/5 PASS na CLI e na IDE online oficial; homologação integral do AssemblyPublisher e build/CTest Windows independentes ainda pendentes.** A aprovação funcional do Project07 não elimina as pendências específicas do AssemblyPublisher nem autoriza homologação multiplataforma integral.

Relatório independente: `relatorio_avaliacao_independente_assemblypublisher_v2_3_2026-11-29.md` (arquivo disponível no ambiente de revisão; SHA-256 conferido: `a34523e4f862519e86a4b4d68ab0249267f29ae69a8f3eacfc02f8911936203a`). A referência não implica incorporação do relatório ao ZIP documental do Arquiteto.

Nenhum código de produção foi modificado pelo Testador. Nenhuma operação Git foi realizada.


---

## 17. Assembler Hack — Incremento A: avaliação independente e avaliação complementar (07/12/2026)

### 17.1 Escopo e critérios de avaliação

O Incremento A foi avaliado como extensão do JackCompiler existente, sem criação de projeto ou repositório separado. Seu escopo é o parser e a codificação de instruções Hack A/C/L **sem resolução de símbolos**.

A especificação de desenvolvimento recebida distingue:
- Incremento A: parsing e codificação das instruções A, C e reconhecimento de labels sem resolução;
- Incremento B: tabela de símbolos, símbolos predefinidos, resolução de labels e variáveis em duas passagens.

Para A, foram considerados:
- A-instructions no intervalo 0–32767;
- codificação C no formato `111accccccdddjjj`;
- tabelas de `comp`, `dest` e `jump`, incluindo aliases `DM` e `ADM` quando especificados;
- labels reconhecidos sem emissão de instrução;
- preservação da semântica de instruções e compatibilidade com o Assembler oficial;
- limites de responsabilidade: a opção CLI `--assemble` e a resolução de símbolos não pertencem ao Incremento A.

### 17.2 Artefatos recebidos e integridade

Artefatos principais:
- `testes(1).zip` — SHA-256 `9db51dca14a0bd02cd14172b792fcbf55649caf6f83a9acb0bc90fe91307f219`.
- `JackCompiler_IncrementoA_Assembler_sem_simbolos(1).zip` — SHA-256 `d0ea2d6ba2fea26d77b21f99de637187627e865efb517b52bfe869de9db162ad`.
- `ESPECIFICAÇÃO DE DESENVOLVIMENTO — ASSEMBLER HACK(1).txt` — SHA-256 `579c243e965e1bab1f87226f50ab78a0548ffc32c4d80b5dae791ae049ef8a0e`.
- `src(1).zip` — SHA-256 `20378af73fc8b3925c848b6311657f853781cbcf276307cd75497ca283bad986`.

Os ZIPs foram verificados como íntegros. O pacote A continha os arquivos de parser, codificação, assembler, testes, CMake e README do incremento.

### 17.3 Avaliação inicial com snapshot incompleto

Na primeira avaliação, seis arquivos de produção/CMake do Incremento A foram comparados byte a byte com `src(1).zip` e coincidiram. O arquivo `tests/assembler_tests.cpp` era novo.

O snapshot `src(1).zip` não continha dependências e arquivos de teste necessários à configuração completa do projeto, incluindo `pugixml.cpp` e testes/regressões preexistentes. Por isso:
- build completo CMake: **BLOCKED** por insuficiência do snapshot de base, não por defeito confirmado do Assembler;
- build mínimo isolado do Assembler com GCC 14.2: **PASS**;
- `assembler_tests`: **PASS**;
- observação: uma falha de montagem após instruções válidas deixava bytes já escritos no `ostream`. Isso não foi classificado como defeito de publicação de arquivo no Incremento A, pois a camada de arquivo/CLI não fazia parte do escopo avaliado.

O parecer inicial permaneceu **INCONCLUSIVO** para homologação integral, por ausência de base completa, comparação oficial dos programas maiores e execução Windows/CPU Emulator.

### 17.4 Avaliação complementar com `projeto_completo.zip`

O responsável forneceu `projeto_completo.zip` como nova base para completar a avaliação.

- SHA-256: `cbf4e532dd25816e32b8a46566ecd857e7c323baa0a77a06d88072d54d67f18b`.
- 687 entradas; ZIP íntegro.
- A base continha os arquivos/dependências ausentes no snapshot anterior, incluindo `pugixml.cpp`, testes do Comparador XML, VMTranslator e AssemblyPublisher.
- A avaliação complementar foi realizada em cópia temporária isolada. Os pacotes originais e a base recebida foram preservados.

Ambiente independente:
- Debian GNU/Linux 13, x86_64;
- GCC 14.2.0;
- CMake 3.31.6.

Resultados:
- configuração CMake completa: **PASS**;
- build completo: **PASS**, incluindo `jack_core`, `jack_cli`, `assembler_tests` e alvos de regressão existentes;
- CTest: **6/6 PASS**:
  - `comparadorxml_regression_tests`;
  - `vmtranslator_tests`;
  - `vmtranslator_functional_tests`;
  - `vmtranslator_cli_integration`;
  - `assemblypublisher_tests`;
  - `assembler_tests`.

### 17.5 Comparação com o Assembler oficial

O Testador montou os programas com a implementação avaliada e comparou os arquivos `.hack` resultantes com os produzidos pelo Assembler oficial Nand2Tetris.

| Programa | Instruções | Comparação |
|---|---:|---|
| Add.asm | 6 | **PASS** — arquivos idênticos |
| MaxL.asm | 16 | **PASS** — arquivos idênticos |
| RectL.asm | 25 | **PASS** — arquivos idênticos |
| PongL.asm | 27.483 | **PASS** — arquivos idênticos |

Resultado: **4/4 programas idênticos** ao Assembler oficial.

### 17.6 Observação sobre saída parcial em fluxo

Foi repetido o cenário com entrada válida seguida de instrução inválida (`@1`, `D=A`, `D=INVALID`).

Resultado observado:
- `success=false`;
- erro localizado na linha 3;
- as duas instruções válidas anteriores já haviam sido escritas no `ostream`.

Classificação: **PASS WITH OBSERVATION / limitação de contrato da camada de fluxo**. O Assembler A trabalha com `ostream` e, ao encontrar erro tardio, não desfaz bytes previamente emitidos. Não foi demonstrada publicação parcial de arquivo pelo Incremento A, pois a camada de CLI/arquivo não integra seu escopo. A camada de integração futura deverá garantir que um `.hack` de destino não seja publicado parcialmente quando a montagem falhar, conforme o requisito de publicação segura registrado na especificação.

### 17.7 Limitações e itens não executados

- Windows/MinGW independente pelo Testador: **NOT EXECUTED**.
- CPU Emulator oficial: **NOT EXECUTED**.
- A opção CLI `--assemble`: fora do escopo do Incremento A; não avaliada nem considerada implementada.
- A resolução de símbolos, labels e variáveis: pertence ao Incremento B; não avaliada nesta etapa.
- A observação de escrita parcial no `ostream` não equivale a defeito confirmado de publicação de arquivo.
- Não houve alteração de código de produção pelo Testador.
- Nenhuma operação Git foi realizada.

### 17.8 Parecer do Testador sobre o Incremento A

**INCONCLUSIVO para homologação integral**, com evidências técnicas favoráveis no escopo efetivamente executado.

Fundamentos favoráveis:
- build completo e regressão CTest 6/6 PASS na base completa;
- testes específicos do Assembler aprovados;
- quatro programas comparados byte a byte com o Assembler oficial, incluindo PongL com 27.483 instruções;
- nenhuma divergência de codificação identificada nos casos examinados.

Ressalvas:
- Windows/MinGW e CPU Emulator oficial não foram executados independentemente;
- a montagem em `ostream` pode deixar saída anterior ao erro, exigindo proteção transacional na futura camada de publicação.

O parecer INCONCLUSIVO não significa reprovação do Incremento A nem impede, por si só, o início do Incremento B. O responsável pelo projeto decidiu que o desenvolvimento de B pode prosseguir, sem converter essa decisão em homologação integral de A.

### 17.9 Estado de entrada para o Incremento B — orientação ao próximo Testador

O responsável autorizou o início do desenvolvimento do Incremento B no **JackCompiler existente**. Não criar diretório de projeto ou repositório Git separado para o Assembler.

Escopo esperado de B, sujeito à formalização e confirmação da especificação antes da avaliação:
- tabela de símbolos;
- símbolos predefinidos Hack (`SP`, `LCL`, `ARG`, `THIS`, `THAT`, `R0`–`R15`, `SCREEN`, `KBD`);
- registro e resolução de labels, inclusive referências antecipadas;
- alocação sequencial de variáveis a partir do endereço 16;
- duas passagens: coleta de labels e resolução/emissão;
- preservação da codificação e dos comportamentos validados em A.

Pontos que **não devem ser presumidos**:
- `--assemble` foi discutida como proposta operacional, mas não há confirmação documental de aprovação definitiva da interface CLI. Deve ser formalizada antes de ser tratada como requisito aprovado.
- Não presumir APIs, classes, arquivos, estratégia de integração ou comportamento que não estejam na especificação aprovada e no código vigente.
- Não presumir que os testes de A dispensam regressão após a implementação de B.

Antes de iniciar a avaliação de B, o Testador deverá:
1. obter a especificação de B formalizada/aprovada e o handoff atualizado do Desenvolvedor;
2. confirmar o snapshot completo de base e sua proveniência/hash;
3. inspecionar a implementação atual do Incremento A, os targets CMake e a suíte de testes no snapshot recebido;
4. estabelecer uma linha de base de regressão de A e do restante do JackCompiler;
5. avaliar separadamente testes unitários de símbolos, integração de duas passagens, referências forward, variáveis, limites/erros e regressões;
6. comparar programas `.hack` com o Assembler oficial e executar os testes funcionais no emulador especificado;
7. verificar que erros de montagem não publiquem arquivos `.hack` parciais;
8. preservar `--compile` e `--translate`, sem presumir que a nova CLI ou sua integração já estejam implementadas.

**Estado atual do Testador:** Incremento A avaliado com parecer INCONCLUSIVO para homologação integral; avaliação complementar Linux e comparação com Assembler oficial favoráveis. Incremento B autorizado para início pelo responsável, mas **ainda não avaliado**. Nenhuma operação Git foi realizada.
---

## 18. Reavaliação independente do Incremento B após correção de DEF-B-001 — 08/12/2026

### 18.1 Solicitação e limites do Testador

Em 08/12/2026 foi recebida solicitação formal para reavaliar a correção do achado **DEF-B-001** e executar regressão independente do Incremento B. A avaliação foi conduzida exclusivamente como Testador: inspeção e execução de testes em cópia isolada, registro de evidências e emissão de parecer. Não foram corrigidos arquivos do pacote, alterado código de produção, executadas operações Git ou implementada a opção CLI `--assemble`. O Incremento C não foi iniciado.

A avaliação abrangeu: correção do tratamento de whitespace em operandos A e labels; casos representativos da gramática P-01; resolução de labels; símbolos predefinidos; alocação de variáveis; codificação A/C; build e regressão Linux; comparações com materiais Nand2Tetris disponíveis; e comparação dos resultados com a primeira avaliação.

### 18.2 Artefatos recebidos e integridade

| Artefato | SHA-256 | Verificação |
|---|---|---|
| Snapshot corrigido `JackCompiler_IncrementoB_DEF-B-001_correcao_snapshot(1).zip` | `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d` | ZIP íntegro; 689 entradas |
| Patch `JackCompiler_IncrementoB_DEF-B-001_correcao(2).patch` | `17a438530281eccc40345203d9b59d17d329128890e4260edc1af25964b64200` | Hash confere |
| Relatório do Desenvolvedor `RELATORIO_DESENVOLVEDOR_CORRECAO_DEF-B-001(1).md` | `c084e7df04407023e9992d1f2b03ab9c6901990a20ae4e806c291f7868e13d3b` | Hash confere |

A avaliação foi realizada em extração isolada em `/mnt/data/jack_b_fix_eval`. Os arquivos do snapshot não foram alterados. O harness independente foi compilado e executado fora do snapshot, contra `libjack_core.a`; os arquivos auxiliares e saídas de teste também permaneceram fora do pacote avaliado.

### 18.3 Ambiente e build

- Debian GNU/Linux 13 x86_64.
- GCC 14.2.0.
- CMake 3.31.6.
- Configuração com `BUILD_GUI=OFF`, `BUILD_ASSEMBLER_TESTS=ON`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` e `BUILD_VMTRANSLATOR_TESTS=ON`.
- Configuração CMake: **PASS** (exit 0).
- Build completo: **PASS** (exit 0), incluindo `jack_core`, `jack_cli` e executáveis de teste.
- CTest: **6/6 PASS**:
  1. `comparadorxml_regression_tests`;
  2. `vmtranslator_tests`;
  3. `vmtranslator_functional_tests`;
  4. `vmtranslator_cli_integration`;
  5. `assemblypublisher_tests`;
  6. `assembler_tests`.

### 18.4 DEF-B-001 — confirmação independente da correção

**Resultado: PASS — DEF-B-001 não foi reproduzido no snapshot corrigido.**

Foram rejeitadas, com `success=false` e sem emissão de saída Hack, as entradas `@FOO BAR`, `@FOO<TAB>BAR`, `(FOO BAR)` e `(FOO<TAB>BAR)`, inclusive variantes com comentário final. Portanto, não houve concatenação silenciosa para `FOOBAR`.

Foram aceitos os casos de whitespace externo `@ FOO` e `( FOO )`, bem como whitespace estrutural em `MD = M + 1; JGT`. LF e CRLF apresentaram comportamento consistente. Em teste multilinha, o diagnóstico apontou a linha física 3. A classificação observada foi `InvalidAInstruction` para operandos A e `InvalidLabel` para labels.

### 18.5 Gramática P-01, labels e símbolos

**Resultados: PASS nos casos exercitados; não representa prova exaustiva da gramática.**

- Inícios com letras ASCII, `_`, `.`, `$` e `:` aceitos; dígitos em posições posteriores aceitos.
- Símbolo iniciado por dígito, hífen e caractere não ASCII rejeitados.
- Espaço/tab internos rejeitados; whitespace externo permitido nos exemplos especificados.
- Sensibilidade a maiúsculas/minúsculas confirmada (`Foo` e `foo` distintos).
- Referências a labels anteriores e posteriores resolvidas; endereço ROM consistente.
- Label duplicado e colisão com símbolo predefinido (`R0`) rejeitados.

### 18.6 Símbolos predefinidos e variáveis

**Resultado: PASS nos casos exercitados.**

Foram verificados os 23 símbolos predefinidos: `SP`, `LCL`, `ARG`, `THIS`, `THAT`, `R0`–`R15`, `SCREEN` e `KBD`, com os endereços Hack esperados (`SP`=0, `LCL`=1, `ARG`=2, `THIS`=3, `THAT`=4, `R0`–`R15`=0–15, `SCREEN`=16384 e `KBD`=24576).

A primeira variável foi alocada em RAM 16; a ordem de alocação seguiu a primeira ocorrência e referências repetidas reutilizaram o endereço. Foram alocadas 16.368 variáveis distintas nos endereços 16–16383; a seguinte foi rejeitada por esgotamento. `@32767` foi aceito, enquanto `@32768` e `@-1` foram rejeitados.

### 18.7 Codificação A/C

**Resultado: PASS nos casos exercitados.**

`@32767` produziu `0111111111111111`. Foram aceitas A-instructions simbólicas e C-instructions `D=M`, `MD=M+1;JGT` e `0;JMP`. `D=;JGT` foi rejeitada. Whitespace estrutural na C-instruction foi aceito. A bateria não cobre exaustivamente todas as combinações de destino, computação e salto.

### 18.8 Comparação com materiais oficiais Nand2Tetris

O conteúdo dos dez arquivos utilizados foi comparado byte a byte com os arquivos preservados na primeira rodada; todos eram idênticos aos materiais anteriormente utilizados.

| Comparação | Instruções | Resultado |
|---|---:|---|
| `Add.asm` vs. `Add.hack` | 6 | **PASS** — binários idênticos |
| `Max.asm` vs. `Max.hack` | 16 | **PASS** — binários idênticos |
| `Rect.asm` vs. `Rect.hack` | 25 | **PASS** — binários idênticos |
| `MaxL.asm` vs. saída de `Max.asm` | 16 | **PASS** — saídas idênticas |
| `RectL.asm` vs. saída de `Rect.asm` | 25 | **PASS** — saídas idênticas |
| `Pong.asm` vs. saída de `PongL.asm` | 27.483 | **PASS** — saídas idênticas |

O pacote não continha `Pong.hack`; não se declara, portanto, comparação de Pong com referência `.hack` oficial.

### 18.9 Comparação com a primeira avaliação

Na primeira avaliação do Incremento B, DEF-B-001 foi reproduzido: `@FOO BAR` e `(FOO BAR)` eram aceitos após remoção dos espaços internos. No snapshot corrigido, esses casos e as variantes com tab/comentário foram rejeitados sem emissão Hack. Os espaços externos e estruturais requeridos continuaram aceitos. CTest permaneceu em 6/6 PASS e os resultados binários comparados foram preservados.

A primeira avaliação do snapshot original teve parecer **REPROVADO**, restrito àquele snapshot e em razão de DEF-B-001. A reavaliação não apaga nem altera esse registro histórico; demonstra que o achado não foi reproduzido no novo snapshot corrigido.

### 18.10 Limitações e itens não executados

- Windows/MinGW independente pelo Testador: **NOT EXECUTED** nesta reavaliação.
- CPU Emulator oficial: **NOT EXECUTED** nesta reavaliação.
- Cobertura exaustiva de todas as combinações de gramática P-01 e campos C: **NOT EXECUTED**.
- CLI `--assemble`: fora do escopo desta avaliação; não implementada nem avaliada.
- Incremento C: não iniciado.
- Resultados Windows reportados pelo Desenvolvedor não foram tratados como validação independente do Testador.

### 18.11 Parecer técnico atualizado do Testador

<badge>APROVADO</badge> **Incremento B — snapshot corrigido de SHA-256 `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`, exclusivamente no escopo e nas condições documentadas.**

Fundamentos: DEF-B-001 não reproduzido; testes representativos de P-01, labels, símbolos predefinidos, variáveis, limites e codificação satisfatórios; configuração/build Linux aprovados; CTest 6/6 PASS; comparações binárias disponíveis preservadas; nenhum achado impeditivo identificado nos testes executados.

A aprovação é um **parecer técnico independente**, não equivale à homologação administrativa/formal do incremento. A homologação continua dependendo de decisão explícita do responsável pelo projeto. As limitações e os itens NOT EXECUTED permanecem registrados.

### 18.12 Entregáveis da reavaliação

- Relatório independente: `relatorio_independente_reavaliacao_incremento_B_2026-12-08.md` — SHA-256 `91587366d925be493bfa76e704d1c465512271418a68328c1fef363d31b87d1c`.
- Pacote de evidências: `evidencias_reavaliacao_incremento_B_2026-12-08.zip` — SHA-256 `63b3fa33165694ee407636c0ec3b82a85d7ac9437d6040ccec1728080320211a`.

### 18.13 Estado atual do Testador e condições para a próxima etapa

- Incremento A: parecer anterior **INCONCLUSIVO para homologação integral**, com resultados Linux favoráveis e limitações já documentadas nas seções anteriores deste handoff.
- Incremento B: primeira avaliação do snapshot original **REPROVADO** por DEF-B-001; reavaliação do snapshot corrigido **APROVADO tecnicamente**, conforme esta seção.
- Homologação formal de B: **PENDENTE de decisão do responsável**.
- `--assemble`: não presumir como requisito aprovado/implementado fora de especificação formal e autorização próprias.
- Incremento C: não iniciar sem autorização e documentação formal.
- O Testador permanece sem autorização para corrigir o produto, alterar testes de produção, realizar operações Git ou promover versões.

Em nova rodada, exigir identificação e hash do novo snapshot, trabalhar em cópia isolada, preservar os pacotes recebidos, executar somente o escopo autorizado e separar evidência independente de declarações do Desenvolvedor.


---

## 19. Avaliação independente consolidada do Incremento C — 08/12/2026

### 19.1 Escopo e papel do Testador

Em 08/12/2026 foi concluída a avaliação independente do Incremento C, incluindo a reavaliação de correções posteriores entregues pelo Desenvolvedor. O trabalho permaneceu restrito ao papel de Testador: identificação e integridade dos pacotes, inspeção estática pertinente, build, execução de testes automatizados e funcionais, comparação de regressões e emissão de parecer.

Não foram alterados arquivos de produção, realizadas correções no produto, executadas operações Git, criadas tags/releases ou declarada homologação formal. Os testes e artefatos auxiliares foram mantidos em cópias isoladas. A decisão de homologação permanece com o responsável pelo projeto.

### 19.2 Identificação dos artefatos avaliados

**Entrega original do Incremento C**

| Artefato | SHA-256 |
|---|---|
| `JackCompiler_IncrementoC_snapshot(1).zip` | `0257267b99692cb66dbac4d9a0f5b9587037566412ad8348b2a9094bcf2b6d05` |
| `JackCompiler_IncrementoC(2).patch` | `a86d4b9b9f43099f3ec020a160b1dfd969a559d7935ab14ccf0d0672b533b5cb` |
| `RELATORIO_DESENVOLVEDOR_INCREMENTO_C(1).md` | `bb1acb903b1e73483849cb01f73f8122c6187238fd9f28e5f6d30e149ec3bc38` |

**Entrega de correções OBS-C-001 e compatibilidade Unicode**

| Artefato | SHA-256 |
|---|---|
| `JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002_snapshot(1).zip` | `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad` |
| `JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002(2).patch` | `391cafe7f6fe18d4d4f79c8f3a1fa26522e0f51b4e6a17a00f9455a0a310fbed` |
| `RELATORIO_DESENVOLVEDOR_CORRECOES_INCREMENTO_C(1).md` | `a16d2c69fb0771797c56badf41f6830d02d9ae9029a359028d9744ae2a9490c2` |

Os hashes acima foram recalculados sobre os arquivos recebidos nesta conversa. A avaliação final das correções está vinculada ao snapshot corrigido de SHA-256 `f7fbfbeb...`, não apenas ao patch ou ao relatório do Desenvolvedor.

### 19.3 Avaliação independente Linux — entrega original

Ambiente: Debian GNU/Linux 13 x86-64, GCC 14.2.0, CMake 3.31.6.

- Configuração CMake: **PASS**.
- Build completo: **PASS**.
- CTest: **7/7 PASS**.
- Harness independente de caixa-preta: **43/43 PASS**.
- Comparações com referências disponíveis: `Add.asm`, `MaxL.asm` e `RectL.asm` produziram resultados idênticos às respectivas referências `.hack` após normalização de newline.
- `PongL.asm`: 27.483 instruções Hack de 16 bits; não havia `Pong.hack` de referência no pacote.
- Regressões de `--compile`, `--translate` e menu: PASS nos cenários executados.
- Falhas de montagem/leitura/publicação testadas preservaram o destino anterior nos cenários documentados.

Parecer inicial: **APROVADO COM RESSALVAS**, pois Windows ainda não havia sido validado independentemente e havia observações sobre validação de argumentos de ajuda e estratégia de temporário Windows.

### 19.4 Avaliação independente Windows — entrega original

Ambiente informado e demonstrado na saída de execução fornecida pelo usuário:

- Windows 11 Pro x64, build 26100.
- PowerShell 7.7.0.
- MinGW-w64 GCC/G++ 13.1.0.
- CMake 3.30.5.

Na cópia isolada da entrega original:

- Configuração e build: **PASS**.
- CTest: **8/8 PASS**, incluindo `assemblypublisher_windows_tests`.
- Testes PUB-10/PUB-11 específicos do Publisher Windows: **PASS**, conforme execução relatada na rodada.
- `--assemble` com caminho Unicode e espaços, codificação de saída, preservação da entrada, substituição de destino, falha de montagem e limpeza: PASS nos cenários executados.
- `--translate`: PASS.
- `--compile` em caminho ASCII: PASS.
- `--compile` em caminho Unicode: FAIL, com `std::filesystem::filesystem_error` / `Cannot convert character sequence: Illegal byte sequence`, código 3.

A falha Unicode também foi reproduzida no snapshot B corrigido, compilado no mesmo ambiente, e portanto foi classificada como comportamento preexistente, não como regressão introduzida pelo Incremento C original. A entrega corrigida posterior foi submetida a nova avaliação específica.

### 19.5 Reavaliação Linux — snapshot com correções

O snapshot corrigido contém o novo teste `cli_arguments_unicode_integration`. Na primeira execução CTest, três referências/fixtures externas de `nand2tetris` não estavam presentes no ZIP, causando falha do teste `assembler_tests` por ausência dos arquivos de fixture. Para não modificar o pacote recebido, os fixtures correspondentes do snapshot original C foram copiados somente para a cópia isolada de avaliação. Com esse complemento de ambiente, a suíte foi executada novamente:

- Configuração e build: **PASS**.
- CTest: **8/8 PASS**.
- `cli_arguments_unicode_integration`: **PASS**.
- `--help`: PASS.
- `--help extra`: código 2 e diagnóstico de uso esperado: PASS.
- `--compile` com diretórios/arquivo de entrada e saída contendo caracteres acentuados: PASS.
- Conteúdo Jack com literal `ação çãõ`: caracteres preservados na saída VM: PASS.
- Regressão `--translate`: PASS.
- Regressão `--assemble`: PASS.

**Ressalva de empacotamento:** a ausência de fixtures `nand2tetris` no snapshot corrigido foi contornada apenas na cópia de teste. Não se declara que o ZIP corrigido, isoladamente, contenha todos os fixtures necessários para executar `assembler_tests` sem dependências externas.

### 19.6 Reavaliação Windows — snapshot com correções

A execução foi realizada pelo usuário no ambiente Windows/MinGW identificado na seção 19.4, utilizando o script de avaliação independente. A saída integral do terminal foi fornecida nesta conversa; os arquivos de log permaneceram no computador do usuário e não foram anexados como arquivos brutos nesta sessão.

Resultados observados na saída:

- Configuração CMake: **PASS**, exit code 0.
- Build completo: **PASS**, exit code 0.
- CTest: **9/9 PASS**, incluindo:
  1. `comparadorxml_regression_tests`;
  2. `vmtranslator_tests`;
  3. `vmtranslator_functional_tests`;
  4. `vmtranslator_cli_integration`;
  5. `cli_arguments_unicode_integration`;
  6. `assemblypublisher_tests`;
  7. `assemblypublisher_windows_tests`;
  8. `assembler_cli_integration`;
  9. `assembler_tests`.
- Verificações manuais registradas:
  - `--help`: PASS, exit 0;
  - `--help extra`: PASS, exit 2;
  - `--compile` com caminho Unicode na entrada e saída: PASS, exit 0;
  - preservação dos caracteres `ação çãõ` na geração VM: PASS;
  - regressão `--translate`: PASS;
  - regressão `--assemble`: PASS.
- Resultado final do script: `RESULT=PASS`.

Os logs locais informados pelo script ficaram em `JackCompiler_IncrementoC_Correcoes_Windows\logs`, com resumo em `logs\avaliacao_windows.log`. Como esses logs não foram enviados como anexos, a evidência Windows disponível para este handoff é a transcrição de console fornecida pelo usuário, e não uma inspeção direta dos arquivos de log.

### 19.7 Correções avaliadas e nomenclatura dos achados

**Correção da validação de `--help` — PASS.** A ajuda isolada continua válida e `--help extra` passou a retornar código de uso 2, conforme esperado.

**Compatibilidade Unicode de `--compile` no Windows — PASS.** O cenário que falhava no snapshot original passou na versão corrigida, tanto no teste automatizado quanto na verificação manual com diretórios, nome de arquivo e conteúdo acentuados.

**Colisão de identificador documental:** o relatório independente original utilizou `OBS-C-002` para a observação estática sobre a janela TOCTOU do temporário no Publisher Windows. O relatório posterior do Desenvolvedor reutilizou `OBS-C-002` para a correção de caminhos Unicode no `--compile`. Para evitar tratar itens diferentes como se fossem o mesmo achado, este handoff os distingue por descrição:
- `OBS-C-001 — argumentos excedentes em --help`: corrigido e validado, **PASS**.
- `OBS-C-002-UNICODE — caminhos Unicode em --compile no Windows`: corrigido e validado, **PASS**.
- `OBS-C-002-TOCTOU — reserva e abertura do temporário no Publisher Windows`: observação estática da avaliação original. O patch de correção Unicode não alterou o Publisher. Os testes Windows do Publisher passaram, mas não foi executado um teste de estresse que demonstre a impossibilidade de troca do temporário por processo concorrente em todas as janelas de execução. Assim, não se declara que a observação estática foi eliminada; permanece como risco residual para avaliação técnica do responsável/Desenvolvedor.

### 19.8 Limitações e itens não executados

- GUI Qt: não avaliada; builds foram configurados com `BUILD_GUI=OFF`.
- CPU Emulator oficial e execução dos arquivos `.tst`/`.cmp`: **NOT EXECUTED**.
- Comparação com `Pong.hack` oficial: **NOT EXECUTED**, pois a referência não estava disponível no pacote.
- Falhas físicas reais de disco/flush/fsync/close: **NOT EXECUTED**.
- Estresse concorrente específico para comprovar ausência absoluta da janela TOCTOU do temporário Windows: **NOT EXECUTED**.
- Logs brutos da execução Windows corrigida: não anexados nesta sessão; a transcrição de terminal foi fornecida pelo usuário.
- Fixtures Nand2Tetris ausentes no ZIP corrigido: complementados somente na cópia isolada de avaliação Linux, conforme seção 19.5.

### 19.9 Parecer técnico consolidado do Testador

**PARECER TÉCNICO: APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA.**

A entrega corrigida do Incremento C foi submetida a build e regressão independentes em Linux e Windows. Os resultados foram:

| Plataforma / versão | Build | CTest | Verificações adicionais |
|---|---|---:|---|
| Linux — snapshot original | PASS | 7/7 PASS | 43/43 caixa-preta PASS |
| Windows — snapshot original | PASS | 8/8 PASS | cenários CLI e Publisher Windows PASS; `--compile` Unicode identificou a falha corrigida posteriormente |
| Linux — snapshot corrigido | PASS | 8/8 PASS | ajuda, Unicode, `--compile`, `--translate` e `--assemble` PASS |
| Windows — snapshot corrigido | PASS | 9/9 PASS | ajuda, caminhos/conteúdo Unicode, `--compile`, `--translate` e `--assemble` PASS |

O parecer favorável está vinculado ao snapshot corrigido SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad` e ao escopo efetivamente executado. As correções de ajuda e Unicode foram aprovadas. Permanece registrada a observação estática TOCTOU do Publisher Windows, sem reprodução funcional nos testes executados e sem correção identificada no patch de Unicode.

Este parecer é **técnico e independente**. Não constitui homologação formal, autorização de release, aprovação de commit/tag ou encerramento administrativo do Incremento C. Essas decisões cabem exclusivamente ao responsável pelo projeto.

### 19.10 Entregáveis do Testador

- Handoff atualizado: `handoff_testador_jackcompiler_atualizado_2026-12-08_incremento_C.md`.
- Relatório consolidado: `relatorio_independente_incremento_C_consolidado_2026-12-08.md`.
- Relatório independente da avaliação Linux original, preservado: `relatorio_independente_incremento_C_2026-12-08.md`.
- Evidências Linux da avaliação original, preservadas: `evidencias_independentes_incremento_C_2026-12-08.zip`.
- Logs Windows: permanecem no ambiente do usuário, no diretório descrito na seção 19.6; não foram incorporados ao pacote local do Testador.

### 19.11 Estado atual do Testador

- Incremento A: parecer **INCONCLUSIVO para homologação integral**, com limitações históricas registradas.
- Incremento B: snapshot original **REPROVADO** por DEF-B-001; snapshot corrigido **APROVADO tecnicamente**, conforme seção 18.
- Incremento C: snapshot corrigido **APROVADO tecnicamente, com observação residual TOCTOU documentada**, conforme esta seção.
- Homologação formal de B e C: **PENDENTE de decisão explícita do responsável**.
- O Testador não realizou operações Git, não alterou código de produção e não promoveu versões.

Em nova rodada, exigir identificação/hash do pacote exato, preservar os artefatos recebidos, trabalhar em cópia isolada, registrar os comandos e saídas efetivamente executados e distinguir evidência do Desenvolvedor, transcrição fornecida pelo usuário e execução diretamente observada pelo Testador.
