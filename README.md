# JackCompiler

Compilador para a linguagem **Jack**, desenvolvido em C++ com
arquitetura modular e interfaces gráfica e de linha de comando.

O projeto implementa análise léxica e sintática, construção de AST,
geração e comparação estrutural de XML, compilação Jack → VM e tradução
VM → Assembly Hack. Sua arquitetura separa o núcleo de processamento das
interfaces de execução e compartilha os componentes do núcleo utilizados
por cada fluxo, mantendo as capacidades específicas de cada interface.

## Sobre o projeto

O JackCompiler surgiu no contexto de um projeto acadêmico da disciplina
de Compiladores, do curso de Engenharia da Computação da Universidade
Federal do Maranhão (UFMA).

Ao longo do desenvolvimento, o projeto evoluiu para uma aplicação
estruturada em módulos independentes, com foco na organização do código,
reutilização de componentes e possibilidade de execução em diferentes
ambientes.

Atualmente, o projeto disponibiliza duas interfaces:

-   **GUI:** interface gráfica desenvolvida com Qt Widgets.
-   **CLI:** interface de linha de comando independente do Qt.

As duas interfaces utilizam o núcleo `jack_core` para as análises léxica
e sintática, a construção da AST e a geração das representações XML. O
núcleo também contém os componentes de geração de código VM, mas essa
funcionalidade é acionada pelo fluxo de compilação não interativo da CLI.
A GUI não oferece geração VM no estado documentado. A existência de
`SymbolTable` e dos componentes VM não comprova uma etapa de análise
semântica completa.

## Funcionalidades

### Análise léxica

-   Identificação e classificação dos tokens da linguagem Jack.
-   Reconhecimento de palavras-chave, símbolos, identificadores e
    constantes.
-   Detecção e apresentação de erros léxicos.
-   Geração e exportação da representação XML dos tokens.

### Análise sintática

-   Análise sintática por descida recursiva.
-   Construção de uma árvore sintática abstrata (AST).
-   Identificação de erros sintáticos com indicação de localização no
    código-fonte.
-   Geração e exportação da representação XML sintática.

### Geração de código VM

-   Geração de código para a máquina virtual Jack a partir dos programas
    aceitos pelo fluxo de compilação não interativo da CLI.
-   Utilização dos componentes `SymbolTable`, `VMCodeGenerator` e
    `VMWriter` no contexto da geração.
-   Tradução dos operadores Jack `*` e `/` em chamadas a `Math.multiply`
    e `Math.divide`, respectivamente.

A validação da geração VM foi realizada com os programas do Project 11.
Os resultados, os ambientes utilizados, a origem das evidências e as
ressalvas funcionais estão resumidos na seção [Escopo atual e trabalhos
futuros](#escopo-atual-e-trabalhos-futuros) e detalhados em
[Testes e validação](docs/tecnico/testes.md).

### Tradução da linguagem VM para Assembly Hack

- Tradução de um arquivo `.vm` individual ou de uma unidade formada pelos
  arquivos `.vm` diretamente contidos em um diretório.
- Implementação dos comandos da VM previstos na Parte 1 e Parte 2 do
  escopo desenvolvido, incluindo fluxo de controle, funções, chamadas,
  retornos e Bootstrap.
- Pré-análise global da unidade antes da emissão, com verificação de
  definições e referências entre arquivos.
- Seleção automática de Bootstrap quando a entrada é um diretório que
  contém `Sys.vm` diretamente em seu nível superior.
- Publicação do arquivo `.asm` por meio do `AssemblyPublisher`.

A tradução VM → Assembly Hack é uma operação distinta da compilação
Jack → VM. Ambas são disponibilizadas pela CLI não interativa. A
avaliação independente da VMTranslator Parte 2 foi concluída para o
snapshot identificado no handoff do Testador; o Incremento 06 foi
formalmente encerrado pelo responsável em 29/11/2026, com as ressalvas
de cobertura e proveniência preservadas na documentação de testes.

### Interface gráfica

-   Carregamento e visualização de arquivos Jack.
-   Realce léxico no editor de código.
-   Execução das análises léxica e sintática.
-   Visualização dos resultados e da estrutura hierárquica da árvore
    sintática.
-   Exportação dos documentos XML.

### Comparação de XML

-   Comparação estrutural entre XML léxico e XML sintático gerados pelo
    JackCompiler e seus documentos de referência.
-   Verificação da estrutura, ordem dos elementos, atributos e conteúdo
    textual, sem depender de igualdade textual ou de formatação idêntica.
-   Identificação de divergências e apresentação de seus caminhos
    estruturais. DTD efetivo é rejeitado.

A comparação está disponível no menu interativo da CLI, nas opções 10
(XML léxico) e 11 (XML sintático). Cada operação solicita os caminhos do
arquivo de referência e do arquivo gerado.

### Interface de linha de comando

-   Execução das análises léxica, sintática e completa.
-   Exportação dos XML léxico e sintático, com nomes sugeridos distintos
    (`_lexico.xml` e `_sintatico.xml`).
-   Comparação dos XML léxico e sintático com documentos de referência.
-   Execução automatizada de testes com arquivos válidos e inválidos.
-   Processamento em lote de arquivos Jack, com apresentação
    individualizada dos resultados e consolidação das estatísticas.
-   Compilação não interativa de um arquivo `.jack` ou de todos os
    arquivos `.jack` diretamente contidos em um diretório.
-   Tradução não interativa de um arquivo `.vm` ou dos arquivos `.vm`
    diretamente contidos em um diretório, gerando Assembly Hack (`.asm`).
-   Geração de um arquivo `.vm` por classe compilada, com opção de
    especificar o diretório de destino.
-   Diagnósticos associados às etapas de processamento e código de saída
    diferente de zero em caso de falha.

Exemplos de uso:

``` text
jack_cli --compile caminho/Programa.jack
jack_cli --translate caminho/Programa.vm
jack_cli --translate caminho/do/projeto-vm
jack_cli --compile caminho/dos/fontes --output caminho/da/saida
jack_cli compile caminho/Programa.jack -o caminho/da/saida
jack_cli --help
```

Na compilação Jack → VM, a busca em diretórios é não recursiva. Sem
`--output`/`-o`, os arquivos VM são gravados no diretório do arquivo de
entrada ou no próprio diretório de entrada.

Na tradução VM → Assembly, um arquivo individual gera
`<nome-base>.asm` no mesmo diretório; uma entrada por diretório gera
`<nome-do-diretório>.asm` dentro do próprio diretório. A coleta é não
recursiva e a presença de `Sys.vm` no nível superior ativa Bootstrap
somente na entrada por diretório.

## Arquitetura

O projeto é organizado em três módulos principais:

| Módulo | Responsabilidade |
|---|---|
| `core` | Núcleo do compilador. Contém os analisadores, a AST, os componentes Jack → VM e VM → Assembly Hack, os geradores XML e o Comparador XML. |
| `cli` | Interface de linha de comando. Utiliza o núcleo sem depender do Qt e disponibiliza os fluxos não interativos `--compile` e `--translate`. |
| `src` | Aplicação gráfica desenvolvida com Qt Widgets. Utiliza o núcleo compartilhado para análise léxica, análise sintática e visualização/exportação XML. |

Essa organização permite manter as regras de processamento da linguagem
independentes dos mecanismos de interação com o usuário.

## Tecnologias utilizadas

-   **C++17:** linguagem de implementação.
-   **CMake:** configuração e gerenciamento do processo de compilação.
-   **Qt Widgets:** desenvolvimento da interface gráfica.
-   **MinGW-w64:** toolchain utilizada no ambiente de desenvolvimento
    Windows.

## Estrutura do repositório

``` text
JackCompiler/
├── assets/       # Recursos utilizados pela aplicação
├── cli/          # Interface de linha de comando
├── core/         # Núcleo independente do compilador
│   ├── include/jack/vmtranslator/
│   └── src/vmtranslator/
├── docs/         # Documentação do projeto
├── src/          # Interface gráfica Qt
├── tests/        # Casos de teste
├── assets.qrc    # Registro de recursos da aplicação Qt
├── CMakeLists.txt
└── README.md
```

## Documentação

A documentação do projeto está organizada em documentos específicos,
permitindo consultar instruções de utilização, informações técnicas e
procedimentos de desenvolvimento sem sobrecarregar este arquivo.

### Desenvolvimento

-   [Uso de Inteligência
    Artificial](docs/desenvolvimento/uso-de-inteligencia-artificial.md)

### Instalação e compilação

-   [Instruções de compilação](docs/instalacao/compilacao.md)
-   [Instalação e requisitos da CLI no Linux](docs/instalacao/instalacao-linux.md)

### Manuais de utilização

-   [Manual da interface gráfica (GUI)](docs/usuario/manual-gui.md)
-   [Manual da interface de linha de comando
    (CLI)](docs/usuario/manual-cli.md)

### Documentação técnica

-   [Arquitetura do projeto](docs/tecnico/arquitetura.md)
-   [Linguagem Jack e escopo da
    implementação](docs/tecnico/linguagem-jack.md)
-   [Testes e validação](docs/tecnico/testes.md)

## Escopo atual e trabalhos futuros

O escopo atualmente implementado contempla duas etapas distintas de
transformação:

- **Jack → VM:** análise léxica e sintática, construção da AST e geração
  de código para a máquina virtual Jack por meio do fluxo não interativo
  `--compile` da CLI;
- **VM → Assembly Hack:** tradução de arquivos VM para Assembly Hack por
  meio do fluxo não interativo `--translate`, utilizando os componentes
  `VMParser`, `AssemblyCodeWriter` e `VMTranslator`.

A GUI permanece voltada às análises léxica e sintática, à visualização da
AST e à geração/exportação de XML. Os fluxos `--compile` e `--translate`
não estão integrados à interface gráfica.

Na regressão Windows W-12 da geração Jack → VM, os seis projetos oficiais
do Project 11 foram compilados com sucesso: 11 arquivos-fonte Jack foram
processados e 11 arquivos VM foram gerados. Nos cenários funcionais
registrados, Seven, ConvertToBin, Average e ComplexArrays foram aprovados.
Pong também foi aprovado conforme relato e evidências encaminhadas pelo
responsável. Em Square, a movimentação foi aprovada, mas o redimensionamento
não funcionou. Essa limitação também foi reproduzida com o compilador
oficial do Nand2Tetris no emulador online, conforme comparação relatada
anteriormente pelo Desenvolvedor; portanto, não há evidência para
classificá-la como defeito confirmado do JackCompiler. Esses resultados
se limitam aos cenários avaliados e não representam aprovação integral
de todas as funcionalidades dos seis programas.

A VMTranslator Parte 1 e a Parte 2 foram avaliadas em etapas incrementais.
O Incremento 06, responsável pela integração final da CLI, foi
formalmente encerrado pelo responsável em 29/11/2026. Os pareceres
independentes e suas ressalvas de cobertura, ambiente e proveniência
estão registrados em [Testes e validação](docs/tecnico/testes.md) e nos
relatórios de avaliação preservados em `docs/contexto/handoffs/relatorios/`.

A existência de `SymbolTable` e dos componentes de geração VM não
comprova, por si só, uma etapa de análise semântica completa. A aprovação
de incrementos ou de conjuntos específicos de testes também não
representa certificação exaustiva de todas as construções ou entradas
possíveis. O projeto mantém uma estrutura modular que permite a ampliação
gradual de suas funcionalidades e a incorporação de novas etapas do
processo de compilação.

## Estado da VMTranslator

A VMTranslator está integrada ao fluxo não interativo da CLI por meio de
`--translate`. A implementação documentada abrange comandos aritméticos
e lógicos, acesso à memória, fluxo de controle, funções, chamadas,
retornos, Bootstrap e integração final por arquivo individual ou unidade
de diretório.

A avaliação independente da Parte 2 foi realizada por incrementos. O
Incremento 06 recebeu parecer **APROVADO COM RESSALVAS** e foi
formalmente encerrado pelo responsável em 29/11/2026. O parecer está
vinculado ao snapshot SHA-256
`9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
Os testes Project 07 e Project 08 foram executados em emulador Hack
independente e comparados com os arquivos `.cmp` oficiais. CTest: Linux
5/5 em execução independente do Testador e Windows 6/6 conforme execução
relatada pelo responsável. As ressalvas de CLI-06-15, proveniência
Windows e uso de emulador independente permanecem registradas. O
encerramento do incremento não equivale a publicação Git.

## Distribuição Linux da CLI

A primeira distribuição Linux da CLI 0.5 tem como referência de
homologação o commit `23c14ddabaa35d5f1bcd5d05c92c583870867da0`, em
Ubuntu Server 24.04.5 LTS (AMD64/x86-64). Nesse ambiente, a configuração
sem GUI e com os testes de regressão habilitados foi compilada com GCC
13.3.0 e CMake 3.28.3; o CTest registrou cinco testes aprovados.

O executável homologado requer símbolos até `GLIBC_2.38`,
`GLIBCXX_3.4.32` e `CXXABI_1.3.9`. As dependências dinâmicas resolvidas
no ambiente de homologação foram `libstdc++.so.6`, `libm.so.6`,
`libgcc_s.so.1`, `libc.so.6` e o carregador ELF
`/lib64/ld-linux-x86-64.so.2`. A pugixml está incorporada estaticamente
e a CLI não depende do Qt.

Esses dados caracterizam o executável e o ambiente efetivamente
homologado; não constituem certificação de compatibilidade com outras
distribuições Linux. O pacote `jack-cli-compiler-linux-x64.tar.gz` foi
produzido, extraído e testado fora da árvore original do projeto. Ele
contém o executável, o README do pacote, o manual da CLI e os avisos de
licença do projeto e da pugixml. A instalação automatizada permanece
como trabalho futuro aprovado e não faz parte desta distribuição. Consulte
[Instalação e requisitos da CLI no Linux](docs/instalacao/instalacao-linux.md).

A Release **CLI 0.55** reúne os pacotes de distribuição das duas
plataformas: o pacote Windows já publicado na CLI 0.5 e o pacote Linux
cuja origem técnica e homologação permanecem identificadas como CLI 0.5.
Assim, CLI 0.55 identifica a publicação agregadora; não representa uma
nova compilação ou uma nova homologação do binário Linux. A publicação da
Release e a conferência final de seus assets devem ser confirmadas no
GitHub.

## Contexto acadêmico

Projeto originado na disciplina de Compiladores do curso de Engenharia
da Computação da Universidade Federal do Maranhão (UFMA).

O desenvolvimento contou com o apoio de ferramentas de Inteligência
Artificial, cujo processo de utilização está documentado em [Uso de
Inteligência
Artificial](docs/desenvolvimento/uso-de-inteligencia-artificial.md).
