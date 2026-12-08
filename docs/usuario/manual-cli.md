# Manual do Usuário --- Interface de Linha de Comando (CLI)

## 1. Apresentação

A interface de linha de comando (CLI) do JackCompiler permite utilizar
as funcionalidades do compilador diretamente pelo terminal.

A CLI oferece dois modos de utilização:

-   **Modo interativo:** apresenta um menu para seleção e visualização
    de arquivos Jack, análise léxica, análise sintática, exportação e
    comparação de XML e execução de testes individuais ou em lote.
-   **Modo não interativo:** recebe argumentos na inicialização para
    compilar Jack → VM (`--compile`) ou traduzir VM → Assembly Hack
    (`--translate`), aceitando arquivo individual ou diretório conforme
    a operação.

As opções do menu interativo são selecionadas durante a execução. A
compilação Jack → VM e a tradução VM → Assembly Hack são acionadas pelo
modo não interativo, descrito nas seções 3.12 e 3.13.

## 2. Inicialização

Após compilar o projeto, execute o binário `jack_cli` no terminal. No
Windows, o executável é `jack_cli.exe`; no Linux, o nome é `jack_cli`.

Exemplo no PowerShell:

``` powershell
.\build-cli\jack_cli.exe
```

Exemplo no Linux, a partir da raiz do checkout:

```bash
./build-linux-release/jack_cli
```

Quando executado sem argumentos, o programa apresenta o menu interativo.
Quando iniciado com argumentos de compilação ou de ajuda, utiliza o modo
não interativo, sem apresentar o menu principal.

No modo interativo, a aplicação apresenta o menu principal:

``` text
========================================
  Jack Compiler - Menu Principal
========================================
1 - Selecionar arquivo Jack
2 - Exibir arquivo selecionado
3 - Análise léxica
4 - Análise sintática
5 - Análise completa
6 - Exportar XML léxico
7 - Exportar XML sintático
8 - Executar testes
9 - Testar arquivos Jack em lote
10 - Comparar XML léxico
11 - Comparar XML sintático
0 - Sair
----------------------------------------
Escolha uma opção:
```

Informe o número correspondente à operação desejada e pressione ENTER.

Entradas inválidas são rejeitadas, e o menu é apresentado novamente após
a mensagem de erro.

## 3. Funcionalidades do menu principal

### 3.1. Selecionar arquivo Jack

A opção 1 permite carregar um arquivo para análise.

O programa solicita o caminho do arquivo:

``` text
Informe o caminho do arquivo:
```

Informe o caminho desejado. É possível utilizar caminhos absolutos ou
relativos ao diretório de execução.

Exemplo:

``` text
E:\Projetos\Jack\Main.jack
```

Após a leitura bem-sucedida, o programa confirma o carregamento e
apresenta o caminho do arquivo selecionado.

**Observação:** a aplicação tenta abrir o caminho informado, sem
restringir a seleção à extensão `.jack`. Recomenda-se utilizar arquivos
de código-fonte Jack.

### 3.2. Exibir arquivo selecionado

A opção 2 apresenta no terminal o conteúdo do arquivo carregado.

É necessário selecionar um arquivo previamente. Caso nenhum arquivo
tenha sido carregado, a aplicação apresenta um aviso.

### 3.3. Análise léxica

A opção 3 executa o analisador léxico sobre o conteúdo do arquivo
selecionado.

Quando a análise é concluída com sucesso, são apresentados:

-   Resultado da análise;
-   Quantidade de tokens identificados;
-   Linha e coluna de cada token;
-   Lexema correspondente a cada token.

Em caso de falha, a aplicação apresenta a mensagem de erro retornada
pelo analisador léxico.

### 3.4. Análise sintática

A opção 4 executa o analisador sintático sobre os tokens produzidos pela
análise léxica.

Para utilizar essa funcionalidade, é necessário:

1.  Selecionar um arquivo;
2.  Executar uma análise léxica com sucesso;
3.  Selecionar a opção de análise sintática.

Caso a análise léxica ainda não tenha sido executada com sucesso, a
aplicação solicita que essa etapa seja realizada primeiro.

Em caso de falha sintática, são apresentadas a mensagem do erro e sua
localização, com linha e coluna.

### 3.5. Análise completa

A opção 5 executa automaticamente as duas etapas de análise:

1.  Análise léxica;
2.  Análise sintática.

A análise sintática somente é executada quando a análise léxica é
concluída com sucesso.

Essa opção é indicada quando se deseja verificar a validade léxica e
sintática de um arquivo em uma única operação.

### 3.6. Exportar XML léxico

A opção 6 exporta a representação XML dos tokens identificados pelo
analisador léxico.

É necessário que exista uma análise léxica válida.

O programa apresenta um destino sugerido, construído a partir do
diretório e do nome-base do arquivo original, com o sufixo
`_lexico.xml`. Essa nomenclatura distingue o XML léxico do XML sintático
e evita que uma exportação sobrescreva a outra.

Exemplo:

``` text
Arquivo original: E:\Projetos\Jack\Main.jack
Destino sugerido: E:\Projetos\Jack\Main_lexico.xml
```

O usuário pode:

-   Pressionar ENTER para utilizar o destino sugerido;
-   Informar outro caminho para salvar o arquivo.

Se a extensão `.xml` não estiver presente, ela será acrescentada
automaticamente.

### 3.7. Exportar XML sintático

A opção 7 exporta a representação XML da estrutura sintática reconhecida
pelo parser, construída a partir da AST.

É necessário que exista uma análise sintática válida.

O procedimento de escolha do destino é equivalente ao da exportação XML
léxica, mas utiliza o sufixo `_sintatico.xml`.

Exemplo:

``` text
Arquivo original: E:\Projetos\Jack\Main.jack
Destino sugerido: E:\Projetos\Jack\Main_sintatico.xml
```

### 3.8. Executar testes

A opção 8 executa os testes automatizados de arquivos Jack organizados
em duas categorias:

-   `validos`: arquivos que devem ser aceitos;
-   `invalidos`: arquivos que devem apresentar falha léxica ou
    sintática.

Por padrão, a aplicação utiliza o diretório `tests/inputs/` localizado
sob a raiz do projeto definida em `JACK_PROJECT_ROOT`:

``` text
JACK_PROJECT_ROOT/
└── tests/
    └── inputs/
        ├── validos/
        └── invalidos/
```

`JACK_PROJECT_ROOT` é definido na configuração de compilação do projeto.
Por isso, o caminho padrão está associado à árvore de projeto indicada
na compilação e não é recalculado a partir do diretório corrente do
terminal nem da localização do executável. O caminho completo do
diretório padrão é apresentado na tela.

O usuário pode pressionar ENTER para utilizar esse diretório ou informar
outro caminho. Caminhos relativos informados são interpretados em
relação à raiz do projeto (`JACK_PROJECT_ROOT`); caminhos absolutos são
utilizados diretamente.

O diretório informado precisa conter os dois subdiretórios, e ambos
devem possuir arquivos com extensão `.jack`.

**Uso fora da árvore original:** como o pacote binário não inclui
`tests/inputs`, para executar a opção 8 em outra máquina ou fora da árvore
de origem, informe o caminho absoluto de um diretório externo que contenha
`validos/` e `invalidos/`, cada um com seus arquivos `.jack`. Não dependa
do caminho padrão incorporado durante a compilação.

Para cada arquivo, o programa executa a análise léxica e, quando
possível, a análise sintática. O resultado é comparado com o resultado
esperado para a categoria em que o arquivo está organizado.

Ao final, são apresentados:

-   Total de testes;
-   Testes aprovados;
-   Testes reprovados;
-   Erros de execução.

Um teste é considerado aprovado quando o resultado observado corresponde
ao esperado para sua categoria.

### 3.9. Testar arquivos Jack em lote

A opção 9 permite analisar todos os arquivos `.jack` encontrados
diretamente em um diretório informado pelo usuário.

O programa solicita:

``` text
Informe o caminho absoluto do diretório:
```

Informe um caminho absoluto válido.

O processamento não percorre subdiretórios. Somente arquivos regulares
com extensão `.jack` presentes diretamente no diretório informado são
considerados.

Os arquivos são ordenados pelo nome antes da execução.

Para cada arquivo, o programa apresenta:

-   Resultado da leitura;
-   Resultado da análise léxica;
-   Quantidade de tokens, quando disponível;
-   Resultado da análise sintática, quando executada;
-   Mensagem e localização do primeiro erro identificado, quando houver.

Se ocorrer um erro léxico, a análise sintática daquele arquivo não será
executada. O mesmo vale para erros de leitura.

Ao final, é apresentado um resumo contendo:

-   Quantidade de arquivos encontrados;
-   Quantidade de arquivos processados;
-   Quantidade de análises concluídas com sucesso;
-   Quantidade de erros léxicos;
-   Quantidade de erros sintáticos;
-   Quantidade de erros de leitura;
-   Total de tokens identificados;
-   Total de ocorrências de erros léxicos e sintáticos.

**Importante:** o processamento em lote apresenta somente o primeiro
erro léxico ou sintático identificado em cada arquivo. Outros erros
eventualmente existentes podem não ser apresentados.

### 3.10. Comparar XML léxico

A opção 10 compara estruturalmente um XML léxico de referência com o XML
léxico gerado pelo JackCompiler.

A operação solicita, nesta ordem:

1. o caminho do XML de referência;
2. o caminho do XML gerado.

Os arquivos podem estar em diretórios diferentes e não precisam ter o
mesmo nome. Informe o caminho completo de cada arquivo. Caminhos com
espaços são aceitos.

O comparador verifica se os documentos são XML válidos e se possuem a
raiz esperada para a representação léxica (`<tokens>`). A comparação
considera a estrutura dos elementos, a ordem dos nós, os atributos e o
conteúdo textual. A ordem em que os atributos aparecem no arquivo não é
significativa. Diferenças de formatação e whitespace estrutural entre
elementos não tornam, por si só, os documentos diferentes; o conteúdo
textual dos nós terminais é preservado.

Comentários, declaração XML e instruções de processamento são
desconsiderados. Uma declaração DTD efetiva não é suportada e é
rejeitada. A sequência textual `<!DOCTYPE` dentro de comentário ou CDATA
não é tratada como uma declaração DTD.

O resultado informa se os documentos são equivalentes ou apresenta as
divergências estruturais encontradas. Quando há erro de parsing, a
mensagem inclui a localização disponível, como linha e coluna. A
aplicação também informa problemas de caminho, abertura ou leitura dos
arquivos e retorna ao menu principal após a operação.

### 3.11. Comparar XML sintático

A opção 11 realiza a mesma operação para documentos XML sintáticos. O
procedimento também solicita o caminho do XML de referência e, em
seguida, o caminho do XML gerado.

A raiz esperada para essa modalidade é `<class>`. Os arquivos podem
estar em diretórios distintos e possuir nomes diferentes. As regras de
comparação estrutural, tratamento de whitespace, comentários,
instruções de processamento e rejeição de DTD são as mesmas descritas
na opção 10.

Utilize a modalidade correspondente ao tipo de documento: XML léxico
com a opção 10 e XML sintático com a opção 11. A raiz incompatível com a
modalidade selecionada é informada como documento incompatível.

### 3.12. Compilar arquivos Jack em código VM

Além das operações disponíveis no menu interativo, a CLI oferece um modo
não interativo para gerar arquivos de código VM.

A sintaxe aceita é:

``` text
jack_cli --compile|compile <arquivo.jack|diretorio> [--output|-o <diretorio>]
jack_cli --help|-h
```

As formas `--compile` e `compile` são alternativas. Da mesma forma,
`--output` e `-o` são opções equivalentes e podem ser utilizadas com
qualquer uma das formas de iniciar a compilação.

Exemplos no PowerShell, considerando a execução a partir da raiz do
projeto:

``` powershell
# Compilar um arquivo; o .vm será gravado junto ao arquivo de entrada.
.\build-cli\jack_cli.exe --compile .\Main.jack

# Compilar os arquivos .jack diretamente contidos em um diretório,
# gravando os resultados no diretório informado.
.\build-cli\jack_cli.exe --compile .\fontes --output .\saida

# Forma alternativa, utilizando compile e -o.
.\build-cli\jack_cli.exe compile .\Main.jack -o .\saida

# Exibir a ajuda do modo não interativo.
.\build-cli\jack_cli.exe --help

# Forma abreviada para exibir a ajuda.
.\build-cli\jack_cli.exe -h
```

Exemplos equivalentes no Linux, a partir da raiz do checkout:

```bash
./build-linux-release/jack_cli --compile ./Main.jack
./build-linux-release/jack_cli --compile ./fontes --output ./saida
./build-linux-release/jack_cli --help
```

Na invocação do modo de compilação, o primeiro argumento após o nome do
executável deve ser `--compile` ou `compile`. O argumento seguinte
identifica um arquivo `.jack` ou um diretório de entrada. Se a opção
`--output` ou `-o` for informada, ela define o diretório de destino dos
arquivos `.vm`. Quando essa opção é omitida, os arquivos gerados são
gravados no mesmo diretório do arquivo de entrada ou do diretório
processado.

As opções `--help` e `-h` são equivalentes: ambas solicitam a exibição
da ajuda e não exigem um arquivo ou diretório de entrada. `-h` é a forma
abreviada de `--help`.

Quando a entrada é um diretório, a busca por arquivos `.jack` é não
recursiva: somente os arquivos diretamente contidos nele são
considerados. Subdiretórios não são percorridos.

Esse modo é independente do menu interativo. Para consultar a sintaxe
reconhecida pelo executável, utilize `--help` ou `-h`.

### 3.13. Traduzir arquivos VM para Assembly Hack

A CLI também disponibiliza a tradução de arquivos da linguagem VM para
Assembly Hack. Essa operação é distinta da compilação de arquivos Jack
para VM descrita na seção anterior.

Sintaxe:

```text
jack_cli --translate <arquivo.vm|diretorio>
```

Exemplos no PowerShell:

```powershell
# Traduzir um arquivo VM individual.
.\build-cli\jack_cli.exe --translate .\Main.vm

# Traduzir, como uma única unidade, os arquivos VM diretamente contidos
# em um diretório.
.\build-cli\jack_cli.exe --translate .\Projeto
```

Exemplos equivalentes no Linux, a partir da raiz do checkout:

```bash
./build-linux-release/jack_cli --translate ./Main.vm
./build-linux-release/jack_cli --translate ./Projeto
```

Quando a entrada é um arquivo individual, o resultado é
`<nome-base>.asm` no mesmo diretório do arquivo VM. Quando a entrada é
um diretório, os arquivos `.vm` diretamente contidos nele são reunidos
em uma unidade de tradução e o resultado é
`<nome-do-diretório>.asm` dentro do próprio diretório.

A busca por arquivos VM é não recursiva e considera a extensão `.vm` em
minúsculas. Os arquivos são ordenados deterministicamente pelo nome
nativo antes da composição da unidade. Subdiretórios não são percorridos.

O Bootstrap segue uma regra diferente conforme o tipo de entrada:

- arquivo individual: não ativa Bootstrap, mesmo que o arquivo se
  chame `Sys.vm`;
- diretório: ativa Bootstrap somente quando existe um arquivo chamado
  exatamente `Sys.vm` diretamente no nível superior;
- `Sys.vm` encontrado apenas em subdiretório não ativa Bootstrap.

A tradução é preparada antes da publicação. Erros de leitura, parsing
ou pré-análise interrompem a operação antes da publicação do Assembly.
A publicação utiliza o `AssemblyPublisher` e a mensagem de sucesso é
apresentada somente após a conclusão da operação.

A operação `--translate` não altera nem substitui o fluxo `--compile`,
que continua responsável pela compilação Jack → VM.

#### Compatibilidade da publicação Assembly

A estratégia POSIX de publicação com garantia forte é implementada para
Linux. Em outros sistemas POSIX, a operação retorna erro de operação não
suportada (`ENOTSUP`), sem utilizar um mecanismo alternativo com
proteções inferiores contra sobrescrita concorrente. No Windows, é
utilizada a implementação nativa específica dessa plataforma.

A publicação pressupõe que o diretório de saída seja confiável e esteja
sob controle do usuário ou do processo que executa a CLI. Após o
fechamento do arquivo temporário e antes da publicação, outro agente com
permissão de escrita nesse diretório ainda pode substituir o pathname
temporário. Não há garantia documentada de durabilidade da entrada do
diretório após queda de energia.

### 3.14. Montar Assembly Hack para código de máquina

Além da tradução VM → Assembly (`--translate`), a CLI oferece a montagem
Assembly Hack → código de máquina Hack por meio de `--assemble`.

Sintaxe:

```text
jack_cli --assemble <arquivo.asm>
```

Exemplo no PowerShell:

```powershell
.\build-cli\jack_cli.exe --assemble .\Programa.asm
```

Exemplo no Linux:

```bash
./build-linux-release/jack_cli --assemble ./Programa.asm
```

A operação recebe exatamente um arquivo `.asm`. O resultado é gravado no
mesmo diretório, com o mesmo nome-base e extensão `.hack` (`Programa.hack`).
Não são aceitos diretórios, múltiplos arquivos, processamento em lote ou
recursividade. O comando não altera o menu interativo nem substitui
`--compile` ou `--translate`.

A montagem é concluída antes da publicação do arquivo final. Se houver erro
de leitura, sintaxe, símbolo ou codificação, a CLI não publica saída parcial.
Quando já existe um `.hack`, o Publisher utiliza o sufixo de backup
`.bak.assembler` para proteger a substituição e informar caminhos de
recuperação quando necessário.

Códigos de saída documentados para o comando:

| Código | Significado |
|---:|---|
| `0` | Montagem e publicação concluídas. |
| `2` | Argumentos inválidos, entrada inexistente ou entrada que não é um arquivo `.asm`. |
| `3` | Falha na leitura da entrada. |
| `4` | Erro de sintaxe, símbolo ou codificação. |
| `5` | Falha na preparação ou publicação do arquivo `.hack`. |

Os diagnósticos incluem linha e coluna quando disponibilizadas pelo
Assembler. A ajuda geral pode ser consultada com `jack_cli --help`.

**Limite operacional conhecido:** a homologação do Incremento C aceitou
expressamente a observação residual `OBS-C-002-TOCTOU` no Publisher Windows.
Os testes executados passaram, mas não houve estresse concorrente capaz de
demonstrar ausência absoluta de uma janela de troca do temporário. Utilize
um diretório de saída confiável e controlado pelo usuário/processo. Essa
observação não significa que a janela tenha sido corrigida ou eliminada.

Consulte também [Montador Hack pela CLI](../assembler-cli.md) para os
pormenores dos diagnósticos e da publicação.

### 3.15. Sair

No modo interativo, a opção 0 encerra a aplicação e apresenta a mensagem
de encerramento.

## 4. Mensagens apresentadas no terminal

A CLI utiliza identificadores textuais para facilitar a interpretação
dos resultados:

| Identificador | Significado |
| --- | --- |
| `[INFO]` | Informação sobre a operação em andamento ou seus resultados. |
| `[OK]` | Operação concluída com sucesso. |
| `[AVISO]` | Situação que exige atenção, mas não necessariamente representa uma falha. |
| `[ERRO]` | Falha na operação ou entrada inválida. |

Quando o terminal oferece suporte, essas mensagens também são
apresentadas com cores.

## 5. Fluxo de utilização recomendado

Para analisar um arquivo individual, recomenda-se o seguinte fluxo:

1.  Iniciar a aplicação;
2.  Selecionar um arquivo Jack;
3.  Exibir o arquivo, se necessário;
4.  Executar a análise completa;
5.  Exportar o XML léxico ou sintático, caso desejado;
6.  Comparar os XMLs exportados com as respectivas referências, utilizando
    as opções 10 e 11;
7.  Encerrar a aplicação.

Para verificar léxica e sintaticamente vários arquivos de uma vez,
utilize a opção 9. Para executar a coleção de testes organizada entre
arquivos válidos e inválidos, utilize a opção 8. Para compilar Jack → VM, utilize a seção 3.12;
para traduzir VM → Assembly Hack, utilize a seção 3.13. Ambas são
operações do modo não interativo.

## 6. Limitações da interface

Os exemplos Linux deste manual utilizam o executável no diretório de
build `build-linux-release`, conforme o ambiente de homologação da CLI
0.5. Eles ilustram a execução a partir da árvore de compilação, não um
procedimento de instalação. Na preparação pós-Assembler de 08/12/2026 foi
utilizado o diretório isolado `build-linux-release-atualizado`; ao seguir
os exemplos com essa build, substitua o caminho do executável pelo novo
diretório. O pacote `.tar.gz` foi produzido e teve sua extração e execução
básica verificadas; a instalação automatizada por GNU Make e `makeinstall`
permanece como trabalho futuro e não deve ser apresentada como disponível.
Consulte [Instalação e requisitos da CLI no Linux](../instalacao/instalacao-linux.md).


O menu interativo disponibiliza as análises léxica e sintática, a
exportação e comparação de XML e as operações de teste descritas neste
manual. A compilação Jack → VM (`--compile`) e a tradução VM → Assembly
Hack (`--translate`) são disponibilizadas separadamente pelo modo não
interativo.

A existência da tabela de símbolos e de verificações utilizadas durante
a geração VM não deve ser interpretada como comprovação de uma etapa de
análise semântica completa e abrangente.

Os modos `--compile` e `--translate` aceitam, respectivamente, um
arquivo `.jack`/diretório e um arquivo `.vm`/diretório. Em ambos os
casos, o processamento de diretórios é não recursivo. Para confirmar as
opções aceitas pelo executável, consulte `jack_cli --help`.


## 7. Pacote Linux pós-Assembler preparado em 08/12/2026

Foi preparado um pacote Linux x86-64 atualizado que inclui os modos
`--compile`, `--translate` e `--assemble`. O pacote contém o executável,
este manual, o manual específico do Assembler (`assembler-cli.md`), as
licenças e um `README.txt` com instruções de extração.

O arquivo produzido foi
`jack-cli-compiler-linux-x64-atualizado.tar.gz`. Após extração em diretório
limpo, foram verificados a ajuda (`./jack_cli --help`) e o menu interativo.
O teste de distribuição não incluiu uma nova execução manual de compilação,
tradução ou montagem com arquivos de entrada; para esses fluxos, a build
local associada ao pacote teve CTest 8/8 conforme registrado em
[`Testes do JackCompiler`](../tecnico/testes.md).

**Situação de publicação:** o pacote foi preparado e transferido para o
ambiente Windows, mas não foi publicado em uma nova GitHub Release. Ele não
é o mesmo asset Linux da Release CLI 0.55, que corresponde à distribuição
CLI 0.5 anterior à integração do Assembler. Consulte
[`Instalação e requisitos da CLI no Linux`](../instalacao/instalacao-linux.md)
para os hashes, o ambiente de preparação e as limitações de validação.
