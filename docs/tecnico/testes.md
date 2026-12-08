# Testes do JackCompiler

## 1. Objetivo

Este documento descreve a estratégia de testes do **JackCompiler**, incluindo os testes funcionais por arquivos `.jack`, os testes independentes dos componentes `SymbolTable`, `VMWriter` e `VMCodeGenerator`, a validação funcional da geração de código VM integrada à CLI, os testes de regressão do Comparador XML e as avaliações do Assembler Hack e da integração `--assemble`.

Os testes por arquivos verificam o comportamento conjunto do analisador léxico e do analisador sintático. Os testes independentes exercitam comportamentos específicos dos componentes do núcleo. A validação funcional integrada da geração VM utiliza os seis programas oficiais do Project 11 do Nand2Tetris. O Comparador XML, a VMTranslator e o Assembler possuem conjuntos opcionais de testes registrados no CTest por opções CMake próprias; os testes independentes de outros componentes não estão integrados a frameworks como GoogleTest ou Catch2.

## 2. Organização dos arquivos de teste

Os arquivos de entrada estão organizados em `tests/inputs`, separados em duas categorias:

```text
tests/
└── inputs/
    ├── validos/
    └── invalidos/
```

### 2.1 Arquivos válidos

Na coleta registrada em 20/11/2026, a pasta `tests/inputs/validos` continha oito arquivos que deveriam ser aceitos tanto pelo analisador léxico quanto pelo analisador sintático. Esse inventário não foi reconfirmado no checkout da fase VMCodeGenerator.

| Arquivo |
|---|
| `teste_chamadas_output.jack` |
| `teste_condicional_e_chamada_funcao.jack` |
| `teste_full.jack` |
| `teste_if_else.jack` |
| `teste_limites_e_casos_especiais_1.jack` |
| `teste_parametros_validos.jack` |
| `teste_variaveis.jack` |
| `teste_variaveis_classe_static_field.jack` |

Os nomes indicam os temas que motivaram os casos de teste. A classificação como válido significa que, na execução da suíte, espera-se que o arquivo passe pelas duas etapas de análise.

### 2.2 Arquivos inválidos

Na mesma coleta de 20/11/2026, a pasta `tests/inputs/invalidos` continha nove arquivos que deveriam ser rejeitados por pelo menos uma das etapas de análise. Esse inventário não foi reconfirmado no checkout da fase VMCodeGenerator.

| Arquivo |
|---|
| `teste_classe_incompleta.jack` |
| `teste_classe_sem_chave.jack` |
| `teste_classe_sem_fechamento.jack` |
| `teste_declaracao_fora_de_ordem.jack` |
| `teste_erro.jack` |
| `teste_expressao_invalida.jack` |
| `teste_if_sem_parentese.jack` |
| `teste_parametro_sem_tipo.jack` |
| `teste_var_sem_ponto_virgula.jack` |

Para essa categoria, é considerado resultado esperado que o arquivo apresente erro léxico ou, caso a análise léxica seja concluída com sucesso, erro sintático.

## 3. Critérios de aprovação

A suíte utiliza critérios diferentes para as duas categorias:

| Categoria do arquivo | Resultado esperado |
|---|---|
| `validos` | Análise léxica bem-sucedida e análise sintática bem-sucedida |
| `invalidos` | Erro léxico ou, se a análise léxica passar, erro sintático |

Um arquivo da categoria `validos` não é considerado aprovado se apenas a análise léxica for bem-sucedida: também é necessário que o parser aceite sua estrutura.

Para um arquivo da categoria `invalidos`, a ocorrência de erro léxico já corresponde ao resultado esperado. Se não houver erro léxico, a análise sintática deve rejeitar o arquivo.

Esses critérios verificam exclusivamente o comportamento léxico e sintático dos arquivos dessa suíte. Eles não representam os critérios dos testes de `SymbolTable`, `VMWriter` ou `VMCodeGenerator`, descritos adiante.

## 4. Execução da suíte pela interface CLI

A interface de linha de comando oferece a opção **8 — Executar testes**. Essa operação executa os arquivos das categorias `validos` e `invalidos` e compara os resultados obtidos com os critérios esperados.

Por padrão, a aplicação utiliza o diretório:

```text
tests/inputs
```

Esse caminho é definido a partir da raiz do projeto disponibilizada na compilação por meio da definição `JACK_PROJECT_ROOT`. Ao iniciar a operação, o usuário pode aceitar o diretório padrão pressionando Enter ou informar outro caminho.

O diretório informado deve conter as duas subpastas:

```text
validos/
invalidos/
```

Cada uma precisa conter pelo menos um arquivo `.jack`. A verificação é feita nos arquivos diretamente contidos nessas pastas; não há busca recursiva em subdiretórios.

### 4.1 Interpretação do resultado

Ao final da execução, a aplicação apresenta um resumo da suíte, incluindo a quantidade de arquivos processados e os resultados obtidos em relação ao esperado.

Um arquivo válido que falhe em qualquer uma das etapas é contabilizado como falha do teste. Um arquivo inválido que seja aceito pelas duas etapas também representa falha, pois seu resultado não corresponde ao esperado.

A operação também informa problemas de execução, como dificuldades para acessar ou ler arquivos e problemas na estrutura do diretório de testes.

## 5. Análise em lote de um diretório

Além da suíte organizada em categorias, a CLI oferece a opção **9 — Testar arquivos Jack em lote**.

Essa operação permite informar um diretório absoluto e analisar os arquivos `.jack` encontrados diretamente nele. Os arquivos são ordenados pelo nome antes do processamento. A busca não é recursiva: arquivos presentes em subdiretórios não são incluídos.

O resumo diferencia **arquivos encontrados** de **arquivos processados**. Todos os arquivos `.jack` localizados são contabilizados como encontrados. Um arquivo só é contabilizado como processado quando sua leitura é concluída com sucesso; arquivos que falham na abertura ou leitura entram na contagem de erros de leitura, mas não incrementam o total de arquivos processados.

Para cada arquivo encontrado, o componente de teste:

1. tenta abrir e ler o arquivo;
2. executa a análise léxica;
3. se a análise léxica for bem-sucedida, executa a análise sintática;
4. registra o resultado e as informações de erro disponíveis.

Se a leitura falhar, o arquivo é registrado com erro de leitura. Se a análise léxica falhar, o parser não é executado para aquele arquivo.

Essa operação é diferente da opção 8: ela não utiliza as categorias `validos` e `invalidos` nem compara o resultado com uma expectativa predefinida. Seu objetivo é apresentar o resultado das análises para todos os arquivos encontrados no diretório informado.

## 6. Componente `TestadorLote`

A execução em lote é implementada pelo componente `TestadorLote`, localizado na interface CLI.

O método público `executar` recebe o caminho do diretório a ser analisado e produz um `ResultadoLote`. O componente verifica se o caminho existe e corresponde a um diretório, localiza os arquivos regulares com extensão `.jack` diretamente nesse diretório e os processa em ordem alfabética.

### 6.1 Resultado por arquivo

Cada arquivo encontrado é representado por uma estrutura `ResultadoArquivo`, que reúne informações como:

- nome e caminho do arquivo;
- resultado da leitura;
- indicação de execução e validade da análise léxica;
- indicação de execução e validade da análise sintática;
- quantidade de tokens;
- mensagens e posições de erros léxicos ou sintáticos, quando existentes.

O resultado distingue as seguintes situações:

| Situação | Significado |
|---|---|
| `Sucesso` | Leitura, análise léxica e análise sintática concluídas com sucesso |
| `ErroLexico` | O arquivo foi lido, mas apresentou erro na análise léxica |
| `ErroSintatico` | A análise léxica passou, mas o parser encontrou erro |
| `ErroLeitura` | Não foi possível ler o arquivo |

### 6.2 Resultado consolidado

A estrutura `ResultadoLote` reúne os resultados individuais e os totais da execução. Entre as informações contabilizadas estão:

- arquivos encontrados e processados;
- arquivos aceitos;
- erros léxicos;
- erros sintáticos;
- erros de leitura;
- quantidade de tokens;
- quantidade de erros registrados.

O campo `totalArquivosEncontrados` registra a quantidade de arquivos `.jack` localizados no diretório. Já `totalArquivosProcessados` registra quantos deles tiveram a leitura concluída e, portanto, puderam seguir para a análise léxica. Um erro de leitura é contabilizado separadamente em `totalErroLeitura`.

A coleção `arquivos` mantém um resultado individual para cada arquivo encontrado, inclusive quando a leitura falha. Assim, a quantidade de entradas nessa coleção corresponde aos arquivos encontrados, enquanto o total de arquivos processados pode ser menor.

Os totais de sucesso, erros léxicos, erros sintáticos e erros de leitura representam categorias de resultado dos arquivos. As quantidades de tokens e de erros léxicos e sintáticos são contabilizadas separadamente. Na implementação atual, cada análise interrompida por erro registra o primeiro erro identificado naquela etapa.

Essa consolidação permite observar tanto o resultado de cada arquivo quanto o comportamento geral do conjunto analisado, sem confundir arquivos localizados com arquivos cuja leitura foi concluída.

## 7. Relação entre os testes funcionais e o núcleo do compilador

Os testes funcionais em lote exercitam o fluxo léxico e sintático do núcleo utilizado pelas interfaces do projeto:

```mermaid
flowchart TD
    A["Arquivo .jack"] --> B["Leitura do arquivo"]
    B --> C["Analisador léxico"]
    C -->|Erro| D["Resultado: ErroLexico"]
    C -->|Sucesso| E["Analisador sintático"]
    E -->|Erro| F["Resultado: ErroSintatico"]
    E -->|Sucesso| G["Resultado: Sucesso"]
    D --> H["Consolidação do lote"]
    F --> H
    G --> H
```

O `TestadorLote` não implementa regras léxicas ou sintáticas próprias. Ele coordena a leitura dos arquivos e a chamada aos componentes do `jack_core`, registrando os resultados retornados por essas etapas.

A opção 8 da CLI acrescenta a comparação com as expectativas das categorias `validos` e `invalidos`. A opção 9 utiliza o processamento em lote para apresentar os resultados de um diretório arbitrário.

## 8. Testes dos componentes e validação da geração VM

Além dos testes funcionais por arquivos, foram realizados testes independentes de `SymbolTable`, `VMWriter` e `VMCodeGenerator`, além de validação funcional da geração VM integrada à CLI.

### 8.1 `SymbolTable`

A `SymbolTable` foi compilada e testada independentemente, com GCC 13.1.0 e C++17, sem alterações no CMake de produção.

Foram aprovados oito cenários:

- separação de escopos;
- indexação independente;
- reserva do índice zero de argumentos para métodos;
- reinicialização dos escopos de sub-rotina e classe;
- precedência entre escopos;
- identificação de declarações duplicadas;
- consultas a identificadores inexistentes;
- consultas e resolução de identificadores.

**Resultado registrado: 8/8 cenários aprovados.**

Essa validação cobre os comportamentos exercitados pelos cenários descritos; não comprova, isoladamente, a existência de uma etapa completa de análise semântica nem a integração com todos os fluxos do parser.

### 8.2 `VMWriter`

O `VMWriter` foi compilado e testado independentemente, com GCC 13.1.0 e C++17, também sem alterações no CMake de produção.

Foram aprovados 14 cenários, abrangendo:

- instruções `push` e `pop`;
- os nove comandos aritméticos e lógicos (`add`, `sub`, `neg`, `eq`, `gt`, `lt`, `and`, `or` e `not`);
- rejeição de comandos desconhecidos;
- geração de labels, `goto` e `if-goto`;
- geração de `call`, `function` e `return`;
- rejeição de `pop constant`;
- limites dos segmentos `pointer`, `temp`, `static` e `constant`;
- índices negativos e nomes inválidos;
- quantidades negativas;
- finalização e comportamento idempotente;
- tentativa de escrita após finalização;
- falhas de escrita e de `flush`/finalização.

**Resultado registrado: 14/14 cenários aprovados.**

Os limites exercitados foram: `pointer` 0–1, `temp` 0–7, `static` 0–239 e `constant` 0–32767.

### 8.3 `VMCodeGenerator` — testes independentes do componente

O projeto contém dois programas de teste específicos do gerador:

- `tests/vmcodegenerator_tests.cpp`;
- `tests/vmcodegenerator_extended_tests.cpp`.

As notas de implementação registram a compilação e a execução desses programas separadamente, com GCC, C++17 e as opções `-Wall -Wextra -Wpedantic`, junto às implementações de AST, `SymbolTable`, `VMWriter` e `VMCodeGenerator`.

Os testes constroem ASTs diretamente e exercitam tradução básica, associação entre nós da AST, construtores, métodos, arrays, strings, chamadas e falha sem publicação de conteúdo parcial. As notas disponíveis não apresentam uma contagem consolidada de casos nem a transcrição dos resultados de execução; por isso, este documento não atribui a esses testes um total de aprovações.

Essa execução independente não comprova, por si só, a integração com parser, CLI ou CMake. As notas de implementação registram que o CMake completo e a CLI não foram configurados naquele ambiente isolado, pois o pacote disponibilizado não continha todos os fontes necessários. A integração com a CLI foi validada separadamente, conforme a seção seguinte.

### 8.4 `VMCodeGenerator` e integração funcional com a CLI

A geração VM e sua integração com a CLI foram submetidas a validação
utilizando os seis programas oficiais do Project 11 do Nand2Tetris:

- Seven;
- Average;
- ComplexArrays;
- ConvertToBin;
- Pong;
- Square.

Na regressão Windows W-12, o Testador registrou 11 arquivos-fonte
Jack distribuídos pelos seis projetos. Todos os diretórios foram compilados
com código de saída zero e produziram a quantidade esperada de arquivos
VM.

| Projeto | Arquivos Jack | Arquivos VM esperados/gerados | Resultado |
|---|---:|---:|---|
| Seven | 1 | 1/1 | PASS |
| ConvertToBin | 1 | 1/1 | PASS |
| Square | 3 | 3/3 | PASS* |
| Average | 1 | 1/1 | PASS |
| Pong | 4 | 4/4 | PASS |
| ComplexArrays | 1 | 1/1 | PASS |
| **Total** | **11** | **11/11** | **PASS** |

\* Em Square, `PASS` indica que os três arquivos Jack foram compilados e
os três arquivos VM esperados foram gerados. Na avaliação funcional, a
movimentação foi aprovada, mas o redimensionamento não funcionou; essa
limitação também foi observada com o compilador oficial, conforme
detalhado na ressalva abaixo.

Os arquivos foram executados no VM Emulator desktop. Os resultados
funcionais registrados foram:

| Programa | Resultado observado |
|---|---|
| Seven | Saída `7`; aprovado. |
| ConvertToBin | Os 16 bits da representação binária de 8001 foram verificados em `RAM[8001..8016]`; aprovado. |
| Average | Com entradas 10, 20 e 30, apresentou `Average is 20`; aprovado. |
| ComplexArrays | Os cinco resultados observados (5, 40, 0, 77 e 110) corresponderam aos esperados; aprovado. |
| Pong | O responsável informou que todos os testes funcionaram no VM Emulator desktop; aprovado conforme relato e evidências encaminhadas. |
| Square | O quadrado respondeu aos comandos direcionais; movimentação aprovada. Os comandos de redimensionamento não funcionaram. |

**Ressalva de Square:** o comportamento de redimensionamento também
foi reproduzido com o compilador oficial do Nand2Tetris no emulador
online, conforme comparação relatada anteriormente pelo Desenvolvedor.
Não há evidência para classificar essa limitação como defeito confirmado
do JackCompiler.

A avaliação concluiu que não foram identificadas regressões funcionais
na geração VM associadas às alterações do Comparador XML, dentro dos
projetos e cenários avaliados. Isso não constitui prova de correção de
todas as construções da linguagem Jack.

### 8.5 Limites da cobertura documentada

As validações descritas neste documento possuem escopos distintos:

- os arquivos de `tests/inputs/validos` e `tests/inputs/invalidos` verificam o fluxo léxico e sintático;
- os testes independentes de `SymbolTable` e `VMWriter` verificam comportamentos específicos desses componentes;
- os testes independentes de `VMCodeGenerator` exercitam a tradução de ASTs construídas diretamente, sem substituir a validação integrada;
- a compilação dos seis programas Project 11 verifica a integração da geração VM com a CLI; a execução no emulador verifica apenas os cenários funcionais descritos;
- os testes do Comparador XML verificam os casos automatizados de DTD e os cenários funcionais explicitamente relacionados na seção seguinte.

Não se deve interpretar os resultados como cobertura exaustiva de todos os comandos, expressões, chamadas, tipos ou situações da linguagem Jack. Também não comprovam uma etapa independente e completa de análise semântica.

Os testes independentes dos componentes foram compilados e executados fora do CMake de produção, exceto pelo alvo opcional de regressão do Comparador XML, descrito adiante. Os registros não demonstram integração desses executáveis independentes ao GoogleTest ou Catch2.

### 8.6 Comparador XML — regressão automatizada

O projeto inclui o teste `tests/comparadorxml_regression_tests.cpp`, disponibilizado por meio da opção CMake `BUILD_XML_COMPARATOR_REGRESSION_TESTS`, desativada por padrão.

Quando habilitada, a configuração cria o alvo `comparadorxml_regression_tests` e registra um teste no CTest. O conjunto automatizado contém quatro casos:

1. a sequência `<!DOCTYPE fake>` dentro de comentário deve ser aceita;
2. a sequência `<!DOCTYPE fake>` dentro de CDATA deve ser aceita como conteúdo;
3. um DTD efetivo no XML de referência deve ser rejeitado;
4. um DTD efetivo no XML gerado, inclusive com identificador externo, deve ser rejeitado.

Comandos registrados para configurar, compilar e executar os testes no Windows:

```powershell
cmake -S . -B build-cli -DBUILD_GUI=OFF -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build-cli --target jack_cli comparadorxml_regression_tests
ctest --test-dir build-cli --output-on-failure
```

Na execução registrada em 28/11/2026, os alvos `jack_pugixml`,
`jack_core`, `jack_cli` e `comparadorxml_regression_tests` foram
compilados com sucesso. O CTest apresentou **1/1 teste aprovado**. Esse
único teste registrado agrupa os quatro casos descritos; não significa
que toda a suíte de testes do projeto tenha sido executada pelo CTest.

### 8.7 Comparador XML — avaliação funcional no Windows

A avaliação funcional foi consolidada pelo Testador em 28/11/2026,
abrangendo as opções interativas 10 e 11, os defeitos DEF-XML-01 e
DEF-XML-02, a distribuição Windows e a regressão VM W-12.

A proveniência deve ser preservada: o relatório do Testador informa que
os cenários identificados W-00 a W-13 foram executados pelo responsável
no computador Windows e apresentados ao Testador por transcrições,
saídas e evidências. Não descrever esses testes como execução direta do
Testador. W-00 identifica especificamente a inicialização da CLI no
ambiente Windows independente. A validação geral da distribuição não
possui identificador individual próprio. W-13 identifica exclusivamente
o teste de falha de permissão de leitura do arquivo XML gerado.

#### Resultados do Comparador XML

| Cenário | Resultado |
|---|---|
| W-00 — Inicialização da CLI em Windows independente, sem ferramentas de desenvolvimento | PASS |
| Comparação léxica de ArrayTest | PASS — documentos equivalentes |
| Comparação sintática de ArrayTest | PASS — documentos equivalentes |
| Caminhos contendo espaços | PASS |
| Arquivo de referência inexistente | PASS — erro específico |
| Arquivo gerado inexistente | PASS — erro específico |
| Diretório informado no lugar do arquivo de referência | PASS — rejeitado como não sendo arquivo regular |
| XML malformado | PASS — diagnóstico com linha e coluna |
| Raiz XML incompatível | PASS |
| Retorno ao menu após comparação ou erro | PASS |
| Repetição das exportações léxica e sintática | PASS |
| Comentário, CDATA e DTD efetivo | PASS |
| Falha real de permissão de leitura do arquivo gerado (W-13) | PASS |

**DEF-XML-01 — nomes distintos dos XML exportados:** aprovado. As
exportações léxica e sintática produzem, respectivamente,
`Nome_lexico.xml` e `Nome_sintatico.xml`, evitando colisão e
sobrescrita entre os dois documentos.

**DEF-XML-02 — identificação de DTD:** aprovado. A sequência
`<!DOCTYPE fake>` dentro de comentário ou CDATA é aceita; uma declaração
DTD efetiva é rejeitada. O parser não deve resolver entidades ou
recursos externos.

A falha real de permissão W-13 foi demonstrada para o arquivo XML
gerado: a aplicação informou que não conseguiu abrir o arquivo,
permaneceu funcional e retornou ao menu. O relatório não demonstra o
mesmo teste de permissão negada para o arquivo de referência.

#### Distribuição Windows independente — validação sem ID próprio

A validação geral da distribuição Windows não possui identificador
individual de teste. O cenário W-00 registra especificamente a
inicialização da CLI no ambiente independente. O pacote contendo
`jack_cli.exe` e `libwinpthread-1.dll` foi executado em outro computador
com Windows 11, sem instalação de Qt, CMake ou MinGW. O executável
iniciou e executou os cenários avaliados.

O resultado valida o pacote no ambiente específico testado. Não deve
ser generalizado para todas as versões, arquiteturas ou configurações
possíveis do Windows. O relatório não apresenta hash coletado no
computador independente para comparação criptográfica com o binário
originalmente encaminhado.

#### Proveniência e limites

- O pacote recebido pelo Testador foi identificado por SHA-256
  `13eb2172364e208cca062400e4ac6216ae7958e93f4d9f6149fd59944ae790e3`.
  Esse hash identifica o ZIP recebido, não o commit Git nem o código-fonte.
- Não foi fornecido commit/hash Git correspondente ao executável
  avaliado.
- O cenário de diretório no lugar de arquivo foi demonstrado no campo
  do XML de referência; não foi apresentado o mesmo caso no campo do
  XML gerado.
- O teste de permissão negada foi demonstrado para o arquivo gerado,
  não para o arquivo de referência.
- A aprovação é limitada à versão/pacote e aos cenários efetivamente
  avaliados; não garante ausência de defeitos.


## 9. Recomendações para manutenção dos casos

Ao adicionar um arquivo de teste:

1. coloque-o em `validos` se a expectativa for que passe pelas análises léxica e sintática;
2. coloque-o em `invalidos` se a expectativa for que seja rejeitado por pelo menos uma dessas etapas;
3. utilize nomes que indiquem o aspecto da linguagem ou o tipo de erro exercitado;
4. mantenha os arquivos diretamente nas pastas correspondentes, pois a busca atual não percorre subdiretórios;
5. execute a opção 8 da CLI para verificar se os resultados correspondem à classificação esperada;
6. ao alterar `SymbolTable`, `VMWriter` ou `VMCodeGenerator`, execute também os testes específicos correspondentes e registre separadamente seus resultados.

A classificação deve refletir o comportamento esperado do analisador, e não apenas a intenção de quem criou o exemplo. Se uma alteração na gramática fizer um arquivo passar ou falhar de maneira diferente, é necessário revisar o caso e sua categoria.

---

## 10. VMTranslator — avaliação da tradução VM → Assembly Hack

A VMTranslator traduz arquivos da linguagem VM para Assembly Hack.
Essa funcionalidade é distinta da geração Jack → VM realizada pelo
`VMCodeGenerator`.

### 10.1. Integração e unidade de tradução

A CLI disponibiliza o fluxo não interativo `--translate`, que aceita
arquivo `.vm` individual ou diretório. Para diretórios, somente arquivos
regulares `.vm` diretamente no nível superior são coletados; a busca
não é recursiva e a extensão aceita é `.vm` minúscula. Os arquivos são
ordenados deterministicamente e processados como uma única unidade por
`VMTranslator::translateUnit()`.

A pré-análise global ocorre antes da emissão, permitindo verificar
definições e referências entre arquivos. O Bootstrap é desativado para
entrada por arquivo individual. Para entrada por diretório, é ativado
somente quando existe `Sys.vm` diretamente no nível superior.

O Assembly é publicado por `AssemblyPublisher`. A saída de arquivo
individual é `<nome-base>.asm` no diretório de entrada; a saída de
diretório é `<nome-do-diretório>.asm` dentro do próprio diretório. O
fluxo `--compile` (Jack → VM) foi preservado na regressão.

### 10.2. Testes automatizados e ambientes

A composição dos testes automatizados é controlada por opções CMake
independentes:

- `BUILD_VMTRANSLATOR_TESTS=ON`: habilita a suíte de testes da
  VMTranslator e os testes associados ao `AssemblyPublisher`:
  `vmtranslator_tests`, `vmtranslator_functional_tests`,
  `vmtranslator_cli_integration` e `assemblypublisher_tests`. Em
  Windows, essa opção também habilita o teste específico
  `assemblypublisher_windows_tests`.
- `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`: habilita especificamente
  `comparadorxml_regression_tests`, referente à regressão do Comparador
  XML. Esse teste não integra automaticamente a suíte VMTranslator.

A presença e o registro efetivo dos testes no CTest dependem das opções
habilitadas e da plataforma. Os resultados históricos abaixo são
preservados conforme registrados para a avaliação do Incremento 06; a
documentação não infere, retrospectivamente, uma configuração CMake
exata além das evidências disponíveis.

| Ambiente | Resultado CTest | Proveniência |
|---|---:|---|
| Linux | 5/5 PASS | Build e execução independentes do Testador |
| Windows | 6/6 PASS | Execução do responsável, fornecida por transcrição ao Testador |

O resultado histórico de CTest não substitui a execução em uma nova
árvore de trabalho. Em particular, o resultado Windows 6/6 da v2.1,
registrado na seção 11.4, pertence exclusivamente àquela versão. Na
avaliação v2.3, o build Windows realizado pelo responsável foi aprovado,
mas o CTest não registrou testes (`No tests were found`) porque
`BUILD_VMTRANSLATOR_TESTS` estava desabilitada. Esse resultado não é
classificado como PASS nem FAIL; a validação independente Windows da
v2.3 permanece pendente.

### 10.3. Avaliação funcional dos projetos oficiais

Na avaliação do Incremento 06:

| Conjunto | Projetos | Resultado |
|---|---|---:|
| Nand2Tetris Project 07 | SimpleAdd, StackTest, BasicTest, PointerTest, StaticTest | 5/5 PASS |
| Nand2Tetris Project 08 | BasicLoop, FibonacciSeries, SimpleFunction, NestedCall, FibonacciElement, StaticsTest | 6/6 PASS |

O Testador executou os projetos em um emulador Hack independente, não
no Hack CPU Emulator oficial. Os resultados foram comparados com os
arquivos `.cmp` oficiais. Não afirmar que a interface gráfica oficial
ou a interpretação integral dos scripts `.tst` foi executada.

### 10.4. Matriz da integração CLI

A matriz CLI-06-01 a CLI-06-17 foi aprovada pelo Testador para o
snapshot avaliado. Ela cobriu arquivo individual, `Sys.vm`, Bootstrap,
diretórios, unidade com múltiplos arquivos, pré-análise global,
conflitos, isolamento de `static`, prevenção de publicação parcial,
entradas inválidas, caminhos Unicode/espaços, determinismo, falhas de
publicação, regressão de `--compile` e `--help`, e CTest.

**Ressalva CLI-06-15:** o fault injection integrado à CLI foi
reproduzido pelo Testador em Linux, com preservação do destino anterior
e ausência de temporário residual. No Windows, os testes nativos do
`AssemblyPublisher` passaram, mas o mesmo cenário integrado não foi
reproduzido. Não declarar validação desse fault injection integrado em
ambas as plataformas.

### 10.5. Parecer, proveniência e limites

O parecer independente para o snapshot
`source(7)_incremento06_cli_integracao(2).zip`, SHA-256
`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`,
foi **APROVADO COM RESSALVAS**.

O CTest Windows 6/6 e a validação de caminhos Unicode/espaços foram
executados pelo responsável, não diretamente pelo Testador em Windows.
A mensagem do console Windows apresentou caracteres acentuados
corrompidos, sem impedir a resolução dos caminhos nem a publicação.

O responsável encerrou formalmente o Incremento 06 em 29/11/2026,
aceitando as ressalvas. Esse encerramento limita-se ao snapshot e ao
escopo avaliados; não comprova commit, tag, release ou push e não
certifica alterações posteriores.

---

*Documento técnico referente à estratégia de testes funcionais atualmente disponível no JackCompiler.*

## 11. Avaliação posterior — AssemblyPublisher e conformidade Assembly Hack (29/11/2026)

> Registro histórico da candidata VMTranslator/AssemblyPublisher v2.3, anterior
> aos incrementos do Assembler Hack. Seus resultados e pendências são
> específicos daquele snapshot. A avaliação posterior do Publisher no
> Incremento C do Assembler está registrada na seção 13.4 e não reescreve o
> parecer histórico da v2.3.

Esta seção documenta avaliações posteriores ao encerramento formal do
Incremento 06. Os resultados do Incremento 06 permanecem preservados em
sua seção original e não são substituídos por esta avaliação.

### 11.1. Diagnóstico e evolução do AssemblyPublisher

A consulta técnica do GitKeeper identificou possíveis lacunas na
implementação POSIX original. A avaliação confirmou que a segunda
renomeação poderia falhar sem restaurar automaticamente o destino
original, que `std::ofstream` não demonstrava reserva exclusiva do
temporário e que verificações prévias de existência seguidas de
renomeações permitiam condições de corrida. Também foram identificadas
mensagens de erro POSIX com referências indevidas à API Windows e
insuficiência dos testes simulados para demonstrar operações nativas.

A avaliação independente da primeira correção (v1) ainda identificou:

- `DEF-POSIX-01`: sobrescrita de destino criado concorrentemente entre
  movimentações;
- `DEF-POSIX-02`: sobrescrita de caminho de backup ocupado
  concorrentemente;
- `DEF-POSIX-03`: falha de remoção do temporário sem diagnóstico e com
  resíduo não informado.

A v1 foi considerada insuficiente. A estratégia v2 passou a restringir
a publicação POSIX com garantia forte ao Linux, utilizando
`renameat2(..., RENAME_NOREPLACE)` para movimentações, nomes alternativos
para backups ocupados e reserva do temporário com `open()` e
`O_CREAT | O_EXCL`. O descritor permanece aberto durante a escrita por
`write()`, com tratamento de `EINTR`, `fsync()` do arquivo e `close()`.
Sistemas POSIX não Linux falham explicitamente com `ENOTSUP`.

### 11.2. Evidências dinâmicas POSIX da v2/v2.1

Na reavaliação independente Linux da v2 e na fase v2.1, o Testador
utilizou harnesses externos e injeção determinística de falhas. Os
cenários documentados incluíram rollback após falha da segunda
movimentação, preservação de objetos concorrentes, colisão de nomes de
backup e temporário, concorrência entre processos, falhas de `write`,
`fsync` e `close`, tratamento de `EINTR` e erros de suporte a
`renameat2`. Os cenários executados passaram nos limites descritos nos
respectivos handoffs; a avaliação v2.1 manteve observação para falha
simultânea de publicação e rollback, com preservação dos objetos
recuperáveis e indicação dos caminhos.

Essas evidências são históricas e específicas das versões avaliadas.
Não devem ser apresentadas como se a matriz dinâmica completa tivesse
sido repetida na v2.3.

### 11.3. Correção da geração Assembly Hack — v2.2/v2.3

A avaliação da v2.2 identificou a forma não canônica `M=M+D` para
`add`, corrigida para `M=D+M`. A avaliação seguinte identificou também
`M=M&D` e `M=M|D` para `and` e `or`. Na v2.3, as formas passaram a ser:

| Operação VM | Forma Assembly Hack emitida |
|---|---|
| `add` | `M=D+M` |
| `and` | `M=D&M` |
| `or` | `M=D|M` |

Os testes unitários, funcionais e de integração foram atualizados para
exigir as formas canônicas e rejeitar as anteriores.

### 11.4. Avaliação independente da candidata v2.3

**Identificação:**

- Pacote: `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`.
- SHA-256: `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.
- Base declarada: `source(8).zip`, SHA-256
  `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.

**Linux independente — Testador:** Debian GNU/Linux 13, x86_64,
GCC/G++ 14.2.0, CMake 3.31.6 e Python 3.13.5. Configuração limpa,
build completo e CTest **5/5 PASS**. Os testes registrados foram:

1. `comparadorxml_regression_tests`;
2. `vmtranslator_tests`;
3. `vmtranslator_functional_tests`;
4. `vmtranslator_cli_integration`;
5. `assemblypublisher_tests`.

A tradução manual de uma entrada VM contendo `add`, `and` e `or`
produziu `M=D+M`, `M=D&M` e `M=D|M`, sem as formas anteriores.

**Project 07 — evidência fornecida pelo responsável:** a CLI Windows
v2.3 traduziu SimpleAdd, StackTest, BasicTest, PointerTest e StaticTest,
com código de saída 0 e arquivos `.asm` gerados (5/5). Os arquivos foram
executados na IDE online oficial do Nand2Tetris CPU Emulator, usando os
respectivos scripts `.tst`; as Diff Tables coincidiram com os arquivos
`.cmp` (5/5). O Testador analisou hashes, registros e capturas
fornecidos pelo responsável; não conduziu diretamente essa sessão na
IDE online.

**Windows — evidência e limite:** o responsável realizou build com
MinGW Qt GCC 13.1.0, mas a configuração CTest então usada não registrou
testes (`No tests were found`), pois a opção de ativação da suíte não
estava habilitada. Esse resultado não é PASS nem FAIL de CTest Windows.
O build/CTest Windows independente pelo Testador e a regressão dinâmica
Windows do `AssemblyPublisher` não foram executados na avaliação v2.3.
O CTest Windows 6/6 informado pelo responsável em avaliação anterior
(v2.1) pertence àquela versão e não deve ser transferido como resultado
da v2.3.

### 11.5. Limites, riscos residuais e parecer

Os arquivos de produção do `AssemblyPublisher`
(`cli/include/jack/cli/assemblypublisher.h` e
`cli/src/assemblypublisher.cpp`) foram confirmados byte a byte idênticos
entre v2.2 e v2.3. Ainda assim, os testes dinâmicos extensos executados
na v2.1 não foram repetidos na v2.3; o CTest Linux 5/5 não substitui
essa matriz operacional.

Permanecem os seguintes limites:

- após `close()` e antes da publicação, um agente com permissão no
diretório pode substituir o pathname temporário; a estratégia pressupõe
um diretório de publicação confiável e controlado pelo usuário/processo;
- não há `fsync()` explícito do diretório pai, portanto não se promete
durabilidade da entrada do diretório após queda de energia;
- POSIX não Linux retorna `ENOTSUP`; macOS/BSD não foram compilados e
  validados;
- build/CTest Windows independentes e regressão dinâmica Windows do
  `AssemblyPublisher` permanecem pendentes.

**Parecer independente v2.3: INCONCLUSIVO para o pacote completo.** As
correções `add`, `and` e `or` foram confirmadas nos cenários avaliados,
e o Project 07 passou nos cinco programas pela evidência fornecida pelo
responsável. A inconclusão decorre da homologação ainda pendente do
`AssemblyPublisher` e da validação independente Windows. Não declarar
homologação multiplataforma integral nem transferir resultados de
versões anteriores para a v2.3.

### 11.6. Próximas validações

- Configurar build Windows/MinGW limpo com
  `BUILD_VMTRANSLATOR_TESTS=ON` e
  `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
- Confirmar por `ctest -N` o registro dos testes esperados, incluindo
  `assemblypublisher_windows_tests`.
- Executar build completo e CTest Windows, registrando a proveniência.
- Executar regressão dinâmica nativa Windows do `AssemblyPublisher`.
- Decidir se a matriz dinâmica POSIX anterior pode ser vinculada à v2.3
  pela identidade dos arquivos de produção ou se deve ser repetida
  contra a árvore da candidata v2.3.

Nenhuma dessas pendências autoriza, por si só, nova alteração de código.
Se surgir defeito reproduzível, encaminhar evidência ao Desenvolvedor.


## 12. Homologação da distribuição Linux CLI 0.5

A homologação da distribuição Linux 0.5 foi informada para o commit
`23c14ddabaa35d5f1bcd5d05c92c583870867da0`, em Ubuntu Server 24.04.5
LTS, AMD64/x86-64, com GCC/G++ 13.3.0 e CMake 3.28.3. A configuração
utilizou `BUILD_GUI=OFF`,
`BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON` e
`BUILD_VMTRANSLATOR_TESTS=ON`.

O build foi aprovado e o CTest registrou **5/5 testes aprovados**:

| Teste registrado | Resultado informado |
|---|---|
| `comparadorxml_regression_tests` | PASS |
| `vmtranslator_tests` | PASS |
| `vmtranslator_functional_tests` | PASS |
| `vmtranslator_cli_integration` | PASS |
| `assemblypublisher_tests` | PASS |

A configuração CMake registra `vmtranslator_functional_tests` quando
Python 3 é encontrado. `assemblypublisher_windows_tests` é específico
de Windows e, portanto, não integra os cinco testes da homologação
Linux.

### 12.1. Inspeção do executável

O executável `build-linux-release/jack_cli` foi identificado como ELF
64-bit para x86-64. A inspeção com `readelf --version-info` encontrou
como maiores versões referenciadas `GLIBC_2.38`, `GLIBCXX_3.4.32` e
`CXXABI_1.3.9`. No ambiente de homologação, a GLIBC instalada era 2.39
e a biblioteca `libstdc++.so.6` disponibilizava até `GLIBCXX_3.4.33`.

A execução de `ldd` no mesmo executável resolveu `libstdc++.so.6`,
`libm.so.6`, `libgcc_s.so.1`, `libc.so.6`,
`/lib64/ld-linux-x86-64.so.2` e `linux-vdso.so.1`. Não foram
apresentadas dependências dinâmicas de Qt. A pugixml é compilada como
biblioteca estática privada, conforme a configuração CMake.

### 12.2. Proveniência e limites

As versões ABI e a saída de `ldd` foram fornecidas pelo responsável a
partir do ambiente Ubuntu de homologação. O registro confirma as
características observadas do binário e daquele ambiente; não representa
uma matriz de testes em outras distribuições ou arquiteturas.

O resultado CTest 5/5 está associado à configuração Linux informada.
Não deve ser confundido com os resultados históricos de testes Windows,
nem interpretado como prova de cobertura exaustiva do compilador ou de
todas as dependências de execução em sistemas diferentes.

### 12.3. Empacotamento e execução após extração

Em comunicação de encerramento de 06/12/2026, o responsável informou que
o pacote `jack-cli-compiler-linux-x64.tar.gz` foi produzido e extraído
fora da árvore original do projeto, no ambiente Ubuntu Server 24.04.5
LTS AMD64/x86-64. Foram relatadas as seguintes verificações:

- extração do arquivo compactado;
- permissão de execução de `jack_cli`;
- execução de `./jack_cli --help`;
- inicialização do menu interativo;
- comparação dos hashes SHA-256 dos arquivos antes da compactação e após
a extração, com valores coincidentes.

A estrutura comunicada do pacote contém `jack_cli`, `README.txt`,
`docs/manual-cli.md` e `licenses/` com `LICENSE`, `LICENSE.pt-BR` e
`pugixml-LICENSE.md`. A comunicação inicial não incluiu os valores
individuais dos hashes nem o hash do arquivo `.tar.gz`. O SHA-256 do
pacote foi fornecido posteriormente pelo responsável:

`59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`

O valor é registrado como informação comunicada pelo responsável; não
foi recalculado pelo Testador nesta avaliação. Os valores individuais dos
arquivos internos não foram fornecidos, e o GitKeeper deverá confirmar o
hash do asset efetivo antes da publicação.

A proveniência dessas verificações é o relato do responsável pelo
projeto. Elas não constituem execução independente pelo Testador nem
nova execução de CTest. Também não demonstram instalação automatizada:
o `Makefile` e o script `makeinstall`, incluindo instalação local/global,
`PREFIX` e remoção, permanecem como trabalho futuro aprovado.

### 12.4. Limites e encerramento da homologação

A etapa técnica de preparação, compilação, empacotamento e homologação
Linux da CLI 0.5 foi encerrada com parecer **FAVORÁVEL AO ENCERRAMENTO**
do Analista Técnico, conforme comunicado pelo responsável em 06/12/2026.
O encerramento está limitado ao Ubuntu Server 24.04.5 LTS AMD64/x86-64 e
às evidências descritas nesta seção. Não representa homologação em outras
distribuições, arquiteturas ou ambientes.

A ausência de `.deb`, `.rpm` ou pacotes para Arch Linux decorre de decisão
de escopo do responsável, não de falha de homologação. A publicação no
GitHub é uma etapa posterior e não altera o parecer técnico de
encerramento.


## 13. Assembler Hack — testes e homologação dos Incrementos A, B e C

Esta seção registra os resultados comunicados nos handoffs do Desenvolvedor,
do Testador e do Analista, além da decisão de homologação do responsável em
08/12/2026. Os resultados não foram reexecutados pelo Arquiteto de
Documentação. Cada parecer permanece limitado ao snapshot, ambiente e casos
exercitados.

### 13.1 Configuração dos testes

O CMake disponibiliza a opção `BUILD_ASSEMBLER_TESTS`, desativada por padrão.
Quando habilitada, registra no CTest:

- `assembler_tests`: testes do parser, codificação, tabela de símbolos e
  montagem Hack;
- `assembler_cli_integration`: testes de integração do comando `--assemble`.

Exemplo de configuração de uma build somente CLI com os conjuntos de teste
opcionais:

```powershell
cmake -S . -B build-cli `
  -DBUILD_GUI=OFF `
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON `
  -DBUILD_VMTRANSLATOR_TESTS=ON `
  -DBUILD_ASSEMBLER_TESTS=ON
cmake --build build-cli
ctest --test-dir build-cli --output-on-failure
```

O CTest efetivamente registrado depende das opções habilitadas, da plataforma
e de dependências opcionais, como Python para o teste funcional da
VMTranslator. Antes de interpretar o resultado, conferir a lista com
`ctest --test-dir build-cli -N`.

**Dependência de fixtures:** `tests/assembler_tests.cpp` referencia arquivos
em `nand2tetris/projects/...`. O diretório `nand2tetris/` consta no
`.gitignore`, portanto não se deve presumir que estará presente em um clone
limpo ou em todo snapshot. O ZIP corrigido do Incremento C não continha todos
os fixtures necessários; na avaliação independente Linux, o Testador os
complementou somente na cópia isolada de avaliação. Essa complementação não
altera a identidade nem o conteúdo do snapshot avaliado e não comprova que o
pacote, isoladamente, seja autossuficiente para executar `assembler_tests`.
A estratégia de disponibilização desses fixtures deve ser decidida antes de
exigir a execução reproduzível dessa suíte em clones limpos.

### 13.2 Incremento A — parser e codificação sem resolução de símbolos

Escopo avaliado: reconhecimento de instruções A, C e L, codificação das
instruções A numéricas e C, sem resolução de símbolos. Snapshot:

- `JackCompiler_IncrementoA_Assembler_sem_simbolos.zip`;
- SHA-256 `d0ea2d6ba2fea26d77b21f99de637187627e865efb517b52bfe869de9db162ad`.

A avaliação independente Debian GNU/Linux 13 x86_64, GCC 14.2.0 e CMake
3.31.6 registrou build aprovado e CTest **6/6 PASS**. As comparações de
`Add.asm`, `MaxL.asm`, `RectL.asm` e `PongL.asm` com as referências
referenciadas no relatório foram idênticas. O build Windows foi informado
pelo responsável. O parecer do Testador foi **INCONCLUSIVO PARA
HOMOLOGAÇÃO INTEGRAL**, por ausência de avaliação independente Windows e
de execução no CPU Emulator oficial. A inconclusão não é reprovação e não
foi convertida em homologação isolada de A.

O contrato do componente permite que instruções válidas anteriores já
estejam no `ostream` quando um erro posterior é encontrado. A integração
deve impedir que conteúdo parcial seja publicado como arquivo `.hack`.

### 13.3 Incremento B — tabela de símbolos e duas passagens

A primeira avaliação independente do snapshot original identificou
`DEF-B-001`: whitespace interno em identificadores era removido, fazendo
entradas inválidas como `@FOO BAR` e `(FOO BAR)` serem aceitas como `FOOBAR`.
Esse snapshot original foi reprovado. Após correção em
`core/src/assembler/assemblerparser.cpp` e `tests/assembler_tests.cpp`, o
snapshot reavaliado foi:

- `JackCompiler_IncrementoB_DEF-B-001_correcao_snapshot(1).zip`;
- SHA-256 `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`.

No Debian GNU/Linux 13 x86_64, GCC 14.2.0 e CMake 3.31.6, a avaliação
independente registrou configuração e build aprovados e CTest **6/6 PASS**.
`DEF-B-001` não foi reproduzido. Foram exercitados casos representativos de
gramática, labels forward/backward, duplicidades, colisões, símbolos
predefinidos, variáveis, limites de RAM e endereços, além de codificações A/C.
`Add.hack`, `Max.hack` e `Rect.hack` foram idênticos às referências
disponíveis; equivalências MaxL/Max, RectL/Rect e PongL/Pong foram preservadas
nos materiais disponíveis. `Pong.hack` oficial não estava disponível.

O parecer independente foi **APROVADO**, restrito ao snapshot e aos casos
executados. O responsável informou build Windows/MinGW e CTest 7/7, mas essa
execução não foi avaliação independente Windows do Testador. O responsável
homologou formalmente B em 08/12/2026. Permanecem como limites: CPU Emulator
oficial não executado; avaliação independente Windows de B não executada;
referência `Pong.hack` indisponível; cobertura exaustiva não demonstrada; e
não foi localizada evidência específica de teste dos aliases `DM` e `ADM`.

### 13.4 Incremento C — integração CLI e publicação

O Incremento C integrou o comando `jack_cli --assemble caminho/Programa.asm`.
O fluxo aceita um arquivo `.asm`, gera `.hack` com o mesmo nome-base no mesmo
diretório e preserva os comandos `--compile`, `--translate`, `--help` e o
menu interativo. A montagem é concluída antes da publicação. O Publisher
utiliza o sufixo de backup `.bak.assembler` para essa operação.

Snapshot original:

- `JackCompiler_IncrementoC_snapshot(1).zip`;
- SHA-256 `0257267b99692cb66dbac4d9a0f5b9587037566412ad8348b2a9094bcf2b6d05`.

Snapshot corrigido submetido à avaliação final:

- `JackCompiler_IncrementoC_correcoes_OBS-C-001_OBS-C-002_snapshot.zip`;
- SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`.

Na entrega original, Linux registrou build PASS, CTest 7/7 e harness caixa-preta
43/43; Windows registrou build PASS e CTest 8/8, com falha de caminho Unicode
em `--compile`. Após as correções, a avaliação independente registrou:

| Ambiente | Build | CTest | Proveniência |
|---|---|---:|---|
| Linux — snapshot corrigido | PASS | 8/8 PASS | Execução independente do Testador; fixtures Nand2Tetris complementados apenas na cópia isolada |
| Windows — snapshot corrigido | PASS | 9/9 PASS | Execução pelo responsável; transcrição integral de console fornecida ao Testador, sem logs brutos anexados |

As verificações adicionais de ajuda, Unicode, `--compile`, `--translate` e
`--assemble` passaram nos cenários relatados. `OBS-C-001` (argumentos
excedentes em `--help`) e `OBS-C-002-UNICODE` (caminhos/conteúdo Unicode em
`--compile` no Windows) foram corrigidos e aprovados na reavaliação.

`OBS-C-002-TOCTOU` permanece como observação estática sobre janela potencial
na reserva/abertura do temporário do Publisher Windows. Os testes de Publisher
passaram, mas não houve teste de estresse concorrente que demonstre ausência
absoluta dessa janela. `OBS-C-003` foi classificado como problema do script
auxiliar de avaliação, não defeito do produto.

O parecer final do Testador foi **APROVADO, COM OBSERVAÇÃO RESIDUAL
DOCUMENTADA**. O responsável homologou C em 08/12/2026 aceitando
expressamente `OBS-C-002-TOCTOU`. A aceitação não significa que o risco foi
corrigido ou eliminado.

### 13.5 Limitações consolidadas e proveniência

- CPU Emulator oficial e scripts `.tst`/`.cmp`: não executados nas avaliações
  independentes A/B/C aqui descritas.
- `Pong.hack` oficial: referência não disponível para comparação.
- `DM`/`ADM`: requisito conhecido, mas evidência específica de execução não
  localizada no handoff do Testador.
- GUI Qt: fora do escopo das avaliações do Assembler (`BUILD_GUI=OFF`).
- Falhas físicas reais de disco/flush/fsync/close: não executadas.
- Estresse concorrente TOCTOU: não executado em extensão suficiente para
  eliminar a observação residual.
- Cobertura exaustiva de toda a gramática e das tabelas `comp`, `dest` e
  `jump`: não demonstrada.
- A aprovação técnica do Testador e a homologação formal do responsável são
  registros diferentes. B e C foram homologados pelo responsável em
  08/12/2026; A não possui homologação isolada.

Os resultados detalhados, as decisões e a proveniência estão nos handoffs
`docs/contexto/handoffs/analista.md`, `desenvolvedor.md` e `testador.md`.
Esses documentos são de responsabilidade dos respectivos agentes e não
foram alterados nesta atualização documental.


## 14. Build Linux atualizada para distribuição pós-Assembler (08/12/2026)

O Desenvolvedor registrou uma build Release da CLI no Ubuntu Server
24.04.5 LTS x86-64, GCC/G++ 13.3.0 e CMake 3.28.3, com GUI desabilitada e
os conjuntos opcionais de regressão, VMTranslator e Assembler habilitados.
O diretório isolado utilizado foi `build-linux-release-atualizado`.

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

A primeira execução do CTest foi 7/8 porque `nand2tetris/` não estava
presente no checkout Linux. O responsável transferiu para a cópia local os
fixtures `MaxL.asm`, `RectL.asm` e `PongL.asm`, todos ignorados pelo Git, e
repetiu a suíte. Resultado final relatado pelo Desenvolvedor: **8/8 PASS**,
com os seguintes testes:

1. `comparadorxml_regression_tests`;
2. `vmtranslator_tests`;
3. `vmtranslator_functional_tests`;
4. `vmtranslator_cli_integration`;
5. `cli_arguments_unicode_integration`;
6. `assemblypublisher_tests`;
7. `assembler_cli_integration`;
8. `assembler_tests`.

Esse resultado pertence à build local de preparação da distribuição. Não é
uma nova avaliação independente do Testador, não substitui os pareceres
registrados nas seções anteriores e não amplia a homologação dos incrementos
A/B/C. Os fixtures locais não foram incorporados ao pacote TAR.GZ.

O pacote foi extraído em diretório limpo; o responsável verificou a exibição
de `./jack_cli --help` e do menu interativo. Não foi relatado um novo cenário
funcional de compilação Jack, tradução VM ou montagem Assembly com arquivo
de entrada diretamente no executável extraído. A validação automatizada da
build cobre as integrações CLI correspondentes, mas não substitui esse teste
manual de distribuição.
