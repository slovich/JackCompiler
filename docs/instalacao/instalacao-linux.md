# Instalação e requisitos da CLI no Linux

## 1. Escopo

Este documento registra o ambiente homologado, os requisitos binários,
o conteúdo da distribuição `.tar.gz` e as decisões de instalação da
interface de linha de comando (CLI) do JackCompiler 0.5 para Linux
AMD64/x86-64.

A distribuição compactada foi preparada e homologada no escopo descrito
neste documento. Ela tem origem na CLI 0.5 e antecede a integração do
Assembler Hack (`--assemble`) concluída posteriormente; portanto, este
pacote histórico não deve ser apresentado como a distribuição pós-Assembler
nem como o primeiro release oficial do escopo atual. Isso não significa que
exista um instalador automatizado:
a implementação do `Makefile`, do script `makeinstall` e dos procedimentos
de instalação/remoção permanece como trabalho futuro aprovado.

## 2. Distribuição prevista

| Item | Definição |
|---|---|
| Versão de referência | CLI 0.5 |
| Arquitetura | AMD64 / x86-64 |
| Formato | Arquivo `.tar.gz` |
| Nome definido | `jack-cli-compiler-linux-x64.tar.gz` |
| Pacote `.deb` | Não previsto para esta distribuição |
| Instalação local padrão | `~/.local/` |
| Instalação global opcional | `/usr/local/` |

A estrutura do pacote produzido e testado foi informada pelo responsável
como:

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

O pacote contém o executável, instruções de apresentação e uso, o manual
da CLI e os avisos de licença aplicáveis. `LICENSE` contém a GPL-3.0-or-later;
`LICENSE.pt-BR` é uma tradução informativa não oficial. `pugixml-LICENSE.md`
preserva o aviso de copyright e o texto da licença MIT da pugixml 1.16,
compilada estaticamente e vinculada ao `jack_core`. Esse aviso deve
acompanhar a distribuição binária.

O responsável informou que os arquivos foram conferidos por SHA-256
antes e depois da compactação, com valores coincidentes. O SHA-256 do
arquivo `.tar.gz`, fornecido posteriormente pelo responsável, é:

`59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`

Esse valor deverá ser conferido pelo GitKeeper contra o arquivo efetivo
antes da publicação. Os valores individuais dos arquivos internos não
foram fornecidos.

## 3. Ambiente de homologação

A referência de homologação informada para esta distribuição é:

| Componente | Ambiente/versão |
|---|---|
| Sistema operacional | Ubuntu Server 24.04.5 LTS (Noble Numbat) |
| Arquitetura | AMD64 / x86-64 |
| GCC/G++ | 13.3.0 |
| CMake | 3.28.3 |
| GLIBC instalada | 2.39 (`2.39-0ubuntu8.12`) |
| GLIBCXX disponibilizada pela libstdc++ | até `GLIBCXX_3.4.33` |

O checkout de referência informado para a homologação foi o commit
`23c14ddabaa35d5f1bcd5d05c92c583870867da0`. A identificação do commit
não comprova, por si só, a existência de uma tag ou release publicada.

A configuração de homologação desabilitou a GUI e habilitou os dois
conjuntos opcionais de testes CMake. O build foi aprovado e o CTest
registrou 5/5 testes aprovados no ambiente descrito. Os nomes registrados
foram:

- `comparadorxml_regression_tests`;
- `vmtranslator_tests`;
- `vmtranslator_functional_tests`;
- `vmtranslator_cli_integration`;
- `assemblypublisher_tests`.

O teste funcional da VMTranslator é registrado quando o CMake encontra
Python 3. O resultado 5/5 é evidência do ambiente de homologação, não uma
garantia de que o mesmo conjunto será registrado em qualquer sistema.

## 4. Requisitos de ABI identificados

A inspeção de `build-linux-release/jack_cli` com `readelf --version-info`
identificou as seguintes versões de símbolos referenciadas pelo binário:

| Interface ABI | Maior versão identificada |
|---|---:|
| GLIBC | `GLIBC_2.38` |
| GLIBCXX | `GLIBCXX_3.4.32` |
| CXXABI | `CXXABI_1.3.9` |

Esses valores representam as maiores versões encontradas na tabela de
versionamento do executável. Para execução em outro sistema, as
bibliotecas correspondentes precisam disponibilizar os símbolos
necessários. Não se deve converter esses números, isoladamente, em uma
lista de distribuições Linux suportadas.

## 5. Dependências dinâmicas observadas

A saída de `ldd build-linux-release/jack_cli` no Ubuntu de homologação
resolveu as seguintes dependências:

| Dependência | Observação |
|---|---|
| `libstdc++.so.6` | Biblioteca padrão C++ |
| `libm.so.6` | Biblioteca matemática |
| `libgcc_s.so.1` | Runtime GCC |
| `libc.so.6` | Biblioteca padrão C |
| `/lib64/ld-linux-x86-64.so.2` | Carregador dinâmico ELF |
| `linux-vdso.so.1` | Interface virtual fornecida pelo kernel |

A inspeção não apresentou dependência dinâmica de Qt. A pugixml 1.16 é
compilada como biblioteca estática privada do `jack_core`, conforme o
CMake disponibilizado. A saída de `ldd` caracteriza a resolução no
Ubuntu de homologação; em outro sistema, a resolução deve ser verificada
novamente.

## 6. Compatibilidade e limites

A distribuição foi homologada no Ubuntu Server 24.04.5 LTS, AMD64/x86-64.
Não há, nas evidências reunidas para esta versão, homologação equivalente
em Debian, Fedora, Arch Linux, outras versões do Ubuntu, outras
arquiteturas ou sistemas POSIX não Linux.

Embora o executável referencie GLIBC até 2.38, GLIBCXX até 3.4.32 e
CXXABI até 1.3.9, a compatibilidade também depende do carregador ELF,
das bibliotecas dinâmicas e das características do ambiente de destino.
Portanto, não declarar suporte genérico a qualquer distribuição que
aparentemente possua essas versões.

## 7. Instalação e remoção — interface planejada

As modalidades aprovadas para a distribuição são:

| Modalidade | Prefixo padrão | Privilégios |
|---|---|---|
| Local | `~/.local/` | Não exige privilégios administrativos |
| Global | `/usr/local/` | Exige privilégios administrativos |

A interface prevista utiliza GNU Make e contempla os seguintes alvos e
parâmetros:

| Alvo/parâmetro planejado | Finalidade prevista |
|---|---|
| `make install` | Instalar os arquivos do JackCompiler no prefixo selecionado |
| `make uninstall` | Remover somente os arquivos instalados pelo JackCompiler |
| `make help` | Exibir a ajuda de instalação |
| `PREFIX` | Permitir configurar o prefixo de instalação |

Também está prevista a implementação de um script `makeinstall` para
apoiar o processo. O comportamento deverá incluir verificação de
dependências e permissões, funcionamento offline e remoção restrita aos
arquivos pertencentes ao JackCompiler, sem alteração silenciosa de
configurações do usuário.

**A interface acima representa o comportamento aprovado, não uma
funcionalidade disponível.** O `Makefile` e o script `makeinstall` ainda
não foram implementados nem validados. Portanto, `make install`,
`make uninstall`, `make help`, `PREFIX` e `makeinstall` não devem ser
executados ou apresentados como procedimentos operacionais até que
existam evidências de implementação e testes. A sintaxe exata para
selecionar a modalidade global e definir `PREFIX` também deverá ser
confirmada na implementação.

A extração e a estrutura do pacote foram verificadas pelo responsável,
conforme registrado acima. Isso não equivale à implementação ou validação
de um instalador automatizado; o procedimento de instalação/remoção por
GNU Make e `makeinstall` permanece como trabalho futuro aprovado.

## 8. Validações concluídas e trabalhos futuros

O responsável informou que o pacote `.tar.gz` real foi extraído e testado
fora da árvore original do projeto. Foram verificados:

- extração do arquivo compactado;
- permissão de execução do binário;
- execução de `./jack_cli --help`;
- inicialização do menu interativo;
- integridade dos arquivos por SHA-256, com coincidência entre os valores
  anteriores à compactação e os calculados após a extração.

Essas verificações comprovam os procedimentos relatados para o pacote
produzido. Não representam uma nova execução de CTest nem uma homologação
em outra distribuição Linux. O SHA-256 do `.tar.gz` foi fornecido
posteriormente pelo responsável e está registrado na seção 2; os valores
individuais dos arquivos internos não foram fornecidos.

Permanecem como trabalho futuro aprovado, mas fora da distribuição atual:

1. implementar o `Makefile` e o script `makeinstall`;
2. validar instalação local em `~/.local/` e instalação global em
   `/usr/local/`;
3. validar `PREFIX`, permissões, funcionamento offline e remoção segura;
4. comprovar que a remoção não apaga arquivos alheios ao JackCompiler nem
   altera configurações do usuário.

A publicação oficial no GitHub também permanece pendente, como etapa
posterior e distinta do encerramento técnico. O GitKeeper deverá conferir
o estado Git, a tag existente, o asset binário e os dados necessários à
criação da GitHub Release. Não considerar a Release publicada até haver
confirmação explícita.
