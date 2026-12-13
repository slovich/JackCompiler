# JackCompiler
Responsável: Raniere Mendes (Mat. 20250071320)

Compilador para a linguagem **Jack**, desenvolvido em C++ com
arquitetura modular e interfaces gráfica e de linha de comando.

O projeto implementa análise léxica e sintática, construção de AST,
geração e comparação estrutural de XML, compilação Jack → VM, tradução
VM → Assembly Hack e montagem Assembly Hack → código de máquina Hack
(`.hack`). Sua arquitetura separa o núcleo de processamento das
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

### Montagem Assembly Hack para código de máquina

- Montagem de um arquivo `.asm` individual para `.hack` por meio do
  comando não interativo `jack_cli --assemble caminho/Programa.asm`.
- Reconhecimento de instruções A, C e labels, tabela de símbolos Hack,
  resolução em duas passagens e codificação de instruções de 16 bits.
- Publicação do resultado somente após a montagem bem-sucedida, com
  proteção do destino existente e diagnóstico de falhas.

O comando `--assemble` não é o tradutor VM → Assembly (`--translate`):
recebe Assembly Hack e produz código de máquina Hack. Não aceita
diretórios, lote ou recursividade. A implementação está integrada ao
`jack_core` e ao executável `jack_cli`, sem um Assembler independente.
A homologação de B e C foi confirmada pelo responsável em 08/12/2026;
a ressalva residual `OBS-C-002-TOCTOU` do Publisher Windows permanece
aceita e documentada. Consulte [Montador Hack pela CLI](docs/assembler-cli.md)
e [Testes e validação](docs/tecnico/testes.md).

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
-   Montagem não interativa de um arquivo `.asm` individual para `.hack`
    por meio de `--assemble`.
-   Geração de um arquivo `.vm` por classe compilada, com opção de
    especificar o diretório de destino.
-   Diagnósticos associados às etapas de processamento e código de saída
    diferente de zero em caso de falha.

Exemplos de uso:

``` text
jack_cli --compile caminho/Programa.jack
jack_cli --translate caminho/Programa.vm
jack_cli --translate caminho/do/projeto-vm
jack_cli --assemble caminho/Programa.asm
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
somente na entrada por diretório. Na montagem Assembly → `.hack`, a CLI
recebe um único `.asm` e gera `<nome-base>.hack` no mesmo diretório.

## Arquitetura

O projeto é organizado em três módulos principais:

| Módulo | Responsabilidade |
|---|---|
| `core` | Núcleo do compilador. Contém os analisadores, a AST, os componentes Jack → VM, VM → Assembly Hack e Assembly Hack → `.hack`, os geradores XML e o Comparador XML. |
| `cli` | Interface de linha de comando. Utiliza o núcleo sem depender do Qt e disponibiliza os fluxos não interativos `--compile`, `--translate` e `--assemble`. |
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
│   ├── include/jack/assembler/
│   ├── src/assembler/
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
-   [Montador Hack pela CLI](docs/assembler-cli.md)

### Documentação técnica

-   [Arquitetura do projeto](docs/tecnico/arquitetura.md)
-   [Linguagem Jack e escopo da
    implementação](docs/tecnico/linguagem-jack.md)
-   [Testes e validação](docs/tecnico/testes.md)

## Escopo atual e trabalhos futuros

O escopo atualmente implementado contempla três etapas distintas de
transformação:

- **Jack → VM:** análise léxica e sintática, construção da AST e geração
  de código para a máquina virtual Jack por meio do fluxo não interativo
  `--compile` da CLI;
- **VM → Assembly Hack:** tradução de arquivos VM para Assembly Hack por
  meio do fluxo não interativo `--translate`, utilizando os componentes
  `VMParser`, `AssemblyCodeWriter` e `VMTranslator`;
- **Assembly Hack → `.hack`:** montagem de um arquivo Assembly Hack
  individual por meio do fluxo não interativo `--assemble`, utilizando o
  Assembler Hack integrado ao `jack_core`.

A GUI permanece voltada às análises léxica e sintática, à visualização da
AST e à geração/exportação de XML. Os fluxos `--compile`, `--translate` e
`--assemble` não estão integrados à interface gráfica.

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
comprova, por si só, uma etapa de análise semântica completa. A tabela de
símbolos Hack do Assembler é independente da tabela usada na geração
Jack → VM. A aprovação de incrementos ou de conjuntos específicos de testes também não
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

A Release agregadora **CLI 0.55** foi publicada como *pre-release* no
GitHub em 07/12/2026, sob a tag `Versão_CLI_0.55`. Ela reúne os pacotes
Windows e Linux que já pertenciam à distribuição CLI 0.5; portanto, a
identificação 0.55 não representa uma recompilação pós-Assembler. A
[Release CLI 0.55](https://github.com/slovich/JackCompiler/releases/tag/Vers%C3%A3o_CLI_0.55)
permanece distinta da distribuição Linux atualizada preparada após a
homologação do Assembler.

Em 08/12/2026 também foi preparado um novo pacote Linux x86-64 que inclui
o Assembler (`--assemble`). A build foi realizada no Ubuntu Server
24.04.5 LTS, com CTest 8/8 após a disponibilização local dos fixtures
Nand2Tetris ausentes do checkout. O TAR.GZ gerado tem SHA-256
`f854e797837342987f4a0d87b6f2b10a7610ea3fa8704126aad5d93f8124420b`.
Esse pacote está em preparação/avaliação e **não foi publicado como nova
GitHub Release**; não deve ser confundido com o asset Linux da CLI 0.55.
Consulte [Instalação e requisitos da CLI no Linux](docs/instalacao/instalacao-linux.md)
para distinguir as duas distribuições e seus limites.

## Estado do Assembler Hack

O Assembler Hack é a etapa Assembly Hack → código de máquina Hack e está
integrado ao `jack_cli` pelo comando `--assemble`. A implementação foi
organizada em três incrementos: A (parser e codificação sem resolução de
símbolos), B (tabela de símbolos e montagem em duas passagens) e C
(integração à CLI e publicação protegida).

O responsável homologou formalmente os incrementos B e C em 08/12/2026.
O incremento A foi incorporado como base dos seguintes, mas seu parecer
independente permanece **INCONCLUSIVO para homologação integral**; não
há homologação isolada de A. O Testador aprovou tecnicamente o snapshot
corrigido de B e aprovou o snapshot corrigido de C com observação
residual. A homologação de C aceitou expressamente `OBS-C-002-TOCTOU`,
relativa à janela potencial na reserva/abertura do temporário no Publisher
Windows. Essa observação não foi corrigida nem declarada inexistente.

A validação independente do snapshot corrigido de C registrou build e
CTest 8/8 no Linux e build e CTest 9/9 no Windows; no Windows, a execução
foi realizada pelo responsável e sua transcrição foi fornecida ao
Testador. A GUI Qt e o CPU Emulator oficial não fizeram parte dessas
avaliações. Também não foi localizada evidência específica de teste dos
aliases `DM` e `ADM`, e o ZIP corrigido de C não continha todos os
fixtures `nand2tetris` necessários a `assembler_tests`; esses fixtures
foram complementados somente na cópia isolada de avaliação Linux.

O Analista recomendou declarar encerrada a frente técnica de desenvolvimento;
a formalização desse encerramento não deve ser presumida sem decisão explícita
do responsável. A Release CLI 0.55 já foi publicada, mas seus assets são os
pacotes anteriores à integração do Assembler. O novo pacote Linux pós-Assembler
foi preparado localmente, sem commit, push, tag ou Release nesta etapa. A
publicação de uma próxima Release depende da conclusão do ciclo de
versionamento e da confirmação dos binários Windows e Linux correspondentes.

## 🎥 Vídeo de Apresentação

VM Code Generator:
https://youtu.be/Tq5pCPpEkho?si=p1-v5QY-gfKDKOeq

Assembler Hack:
https://youtu.be/CqJGEtxmaLg?si=qqQhuOTA3To_juiP

Hack Code Generator:
https://youtu.be/CuLgAkDtd4s?si=_YRH8qj-b2G5wPlN

## Contexto acadêmico

Projeto originado na disciplina de Compiladores do curso de Engenharia
da Computação da Universidade Federal do Maranhão (UFMA).

O desenvolvimento contou com o apoio de ferramentas de Inteligência
Artificial, cujo processo de utilização está documentado em [Uso de
Inteligência
Artificial](docs/desenvolvimento/uso-de-inteligencia-artificial.md).
