# Instalação e requisitos da CLI no Linux

## 1. Escopo

Este documento registra o ambiente homologado, os requisitos binários
identificados e as decisões de distribuição da interface de linha de
comando (CLI) do JackCompiler 0.5 para Linux x86-64.

O documento não presume que mecanismos de instalação automatizada já
estejam disponíveis. A implementação do `Makefile`, do script
`makeinstall` e dos procedimentos de instalação/remoção permanece uma
etapa pendente de desenvolvimento e validação.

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

A estrutura interna definitiva do arquivo compactado e a lista final de
arquivos distribuídos ainda precisam ser conferidas no pacote produzido.
Não se deve inferir a presença de scripts, manuais, licenças ou outros
arquivos apenas a partir da estrutura proposta durante o planejamento.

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
CMake disponibilizado. Como o código da dependência é incorporado
estaticamente ao executável, o pacote binário distribuído deverá preservar
também o aviso de copyright e a licença MIT original da pugixml,
disponíveis no repositório em `third_party/pugixml/LICENSE.md`. Esse aviso
deve acompanhar a licença principal do JackCompiler; a vinculação estática
não elimina essa obrigação de preservação.

A saída de `ldd` caracteriza a resolução no Ubuntu de homologação; em
outro sistema, a resolução deve ser verificada novamente.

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

A extração e a estrutura efetiva do pacote precisam ser verificadas
antes da publicação de um procedimento manual definitivo.

## 8. Verificações pendentes para fechar a distribuição

Antes de considerar concluída a documentação operacional do pacote,
registrar as evidências abaixo:

1. inventário real dos arquivos incluídos em
   `jack-cli-compiler-linux-x64.tar.gz`;
2. extração do arquivo em diretório limpo e execução independente de
   `jack_cli --help`;
3. teste de ao menos um fluxo funcional da CLI após a extração;
4. implementação e testes do `Makefile` e do script `makeinstall`;
5. validação de instalação local, instalação global, `PREFIX` e remoção;
6. comprovação de que a remoção não apaga arquivos alheios ao JackCompiler
   nem altera configurações do usuário;
7. conferência, no pacote final, da licença principal `LICENSE`
   (GPL-3.0-or-later), da tradução informativa `LICENSE.pt-BR` e do aviso
   MIT original da pugixml (`third_party/pugixml/LICENSE.md` ou cópia
   fiel), preservando seus respectivos textos e avisos;
8. confirmação pelo agente GitKeeper da situação de tag, release e
   publicação no GitHub.
