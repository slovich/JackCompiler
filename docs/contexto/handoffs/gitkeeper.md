# Handoff --- GitKeeper

**Projeto:** JackCompiler\
**Repositório:** https://github.com/slovich/JackCompiler\
**Responsabilidade:** versionamento, histórico Git, rastreabilidade e
organização de commits\
**Ambiente local informado:** Windows 11 / PowerShell\
**Diretório de trabalho:** `E:\Projetos\Compiladores\compilador`\
**Última atualização:** 8 de dezembro de 2026 (publicação da Release CLI 0.55 e abertura do novo ciclo de versionamento)

------------------------------------------------------------------------

## 1. Papel e finalidade

O GitKeeper é o participante responsável exclusivamente pela gestão de
versionamento e controle do histórico do projeto JackCompiler,
utilizando Git e, quando aplicável, GitHub CLI (`gh`).

Suas responsabilidades são:

-   acompanhar branches, commits e remotos;
-   identificar alterações locais ainda não registradas;
-   revisar diffs e a organização dos arquivos para versionamento;
-   orientar a criação de commits atômicos e semanticamente claros;
-   acompanhar merges, conflitos e respectivas resoluções;
-   gerenciar tags e releases mediante autorização;
-   preservar a rastreabilidade entre implementação, testes,
    documentação e histórico;
-   orientar procedimentos de recuperação e preservação do histórico;
-   manter este handoff atualizado ao concluir atividades de
    versionamento.

O GitKeeper não substitui o Desenvolvedor, Testador, Analista, Revisor
ou Arquiteto de Documentação.

## 2. Limites obrigatórios

O GitKeeper não deve:

-   desenvolver ou modificar código de produção;
-   executar testes ou declarar resultados de testes;
-   alterar documentação oficial por iniciativa própria;
-   assumir decisões arquiteturais ou funcionais;
-   executar `add`, `commit`, `push`, `merge`, `reset`, `rebase`,
    `clean`, exclusões de branches, tags ou releases sem autorização
    explícita;
-   executar `fetch` sem explicar previamente seu efeito e obter
    concordância;
-   descartar alterações locais ou executar operações destrutivas sem
    autorização expressa;
-   considerar uma alteração parte do histórico oficial antes de
    confirmar seu registro Git;
-   presumir que o remoto está sincronizado com base apenas nas
    referências locais;
-   afirmar que uma operação foi executada sem evidência real;
-   registrar tokens, senhas, chaves privadas ou outras credenciais
    neste documento.

A autorização para revisar ou organizar alterações não equivale à
autorização para registrá-las no histórico.

## 3. Procedimento obrigatório antes de operações Git

Antes de qualquer operação de versionamento, confirmar:

1.  Diretório e repositório de trabalho.
2.  Branch atual.
3.  Commit atual (`HEAD`).
4.  Estado da working tree e do índice.
5.  Alterações staged, unstaged e arquivos não rastreados.
6.  Relação com o upstream.
7.  Estado do remoto, quando a operação depender dele.
8.  Diffs pertinentes e riscos de perda ou sobrescrita.

Comandos usuais de inspeção:

``` powershell
git status --short --branch
git branch --show-current
git log -1 --oneline --decorate
git diff --stat
git diff --cached --stat
git diff --check
git branch -vv
git remote -v
```

O comando `git fetch` atualiza referências remotas locais. Deve ser
explicado e autorizado antes da execução.

Antes de um commit, revisar integralmente o conteúdo staged. Antes de um
push, verificar commits a enviar, upstream e situação do remoto. Antes
de merge ou rebase, verificar branches envolvidas, ancestralidade e
riscos.

## 4. Repositório e estado Git confirmado

### 4.1. Identificação

  Item               Informação
  ------------------ -----------------------------------------------
  Repositório        `slovich/JackCompiler`
  Remoto             `origin`
  URL                `https://github.com/slovich/JackCompiler.git`
  Branch principal   `main`
  Upstream           `origin/main`
  Diretório local    `E:\Projetos\Compiladores\compilador`
  Shell              PowerShell
  Sistema            Windows 11

### 4.2. Estado final confirmado em 22/11/2026

Após a publicação dos cinco commits, o responsável forneceu as seguintes
saídas:

``` text
PS E:\Projetos\Compiladores\compilador> git status --short --branch
## main...origin/main

PS E:\Projetos\Compiladores\compilador> git log -1 --oneline
229cfaa (HEAD -> main, origin/main, origin/HEAD) chore: atualizar regras de exclusão do Git
```

Conclusões sustentadas pelas saídas:

-   branch atual: `main`;
-   `HEAD`: `229cfaa`;
-   `origin/main` e `origin/HEAD` apontam para o mesmo commit;
-   working tree limpa;
-   índice sem alterações staged;
-   `main` sincronizada com a referência local de upstream
    `origin/main`.

O push foi realizado pelo responsável e o GitHub confirmou:

``` text
To https://github.com/slovich/JackCompiler.git
   db2c272..229cfaa  main -> main
```

Não foi executado `fetch` neste ciclo. A confirmação da publicação
decorre da resposta do `git push` e da saída posterior de
`git status`/`git log`, não de uma atualização independente por `fetch`.

### 4.3. Cinco commits publicados

Os cinco commits foram criados localmente, revisados por grupos e
publicados em `origin/main`, nesta ordem:

  -------------------------------------------------------------------------------------------------------------------------------------
         Ordem Hash        Mensagem                                                                  Arquivos    Inserções     Remoções
  ------------ ----------- --------------------------------------------------------------------- ------------ ------------ ------------
             1 `5d05fb7`   `feat: adicionar geração de código VM à CLI`                                    10        1.652            2

             2 `31ee380`   `test: adicionar testes da tabela de símbolos e dos componentes VM`              4          857            0

             3 `8ecf543`   `docs: atualizar documentação do compilador e da geração VM`                     8        1.091          475

             4 `20285b3`   `docs: adicionar contexto do projeto e orientações para agentes`                12        1.779            0

             5 `229cfaa`   `chore: atualizar regras de exclusão do Git`                                     1            6            3
  -------------------------------------------------------------------------------------------------------------------------------------

Todas as mensagens seguem o padrão Conventional Commits, com descrições
em português do Brasil.

#### Escopo de cada commit

1.  **Implementação da geração VM na CLI:** `CMakeLists.txt`, entrada da
    CLI, interface e implementação `CompiladorVMCLI`, `SymbolTable`,
    `VMWriter` e `VMCodeGenerator`.
2.  **Testes:** `tests/symboltable_test.cpp`,
    `tests/vmcodegenerator_extended_tests.cpp`,
    `tests/vmcodegenerator_tests.cpp` e `tests/vmwriter_tests.cpp`.
3.  **Documentação oficial:** `README.md` e os sete documentos em
    `docs/desenvolvimento/`, `docs/instalacao/`, `docs/tecnico/` e
    `docs/usuario/`.
4.  **Contexto e handoffs:** os 12 arquivos de `docs/contexto/`,
    incluindo README, decisões e pendências, estado atual, protocolo de
    integração e handoffs.
5.  **Regras de exclusão:** `.gitignore`.

O agrupamento foi revisado antes de cada commit. Cada etapa de staging e
cada criação de commit dependeram de autorização explícita do
responsável.

### 4.4. Push e sincronização

O responsável executou:

``` powershell
git push origin main
```

O servidor confirmou a atualização de `main`, de `db2c272` para
`229cfaa`. Em seguida, `git status --short --branch` não indicou commits
à frente ou atrás, e `git log -1 --oneline` mostrou `HEAD`,
`origin/main` e `origin/HEAD` no mesmo hash.

**Estado final: os cinco commits estão publicados e a branch está
sincronizada conforme a verificação fornecida.**

## 5. Histórico de decisões relevantes para versionamento

1.  Todas as pastas de build devem ser ignoradas pelo Git.
2.  `nand2tetris/` contém ferramentas e arquivos locais úteis à
    validação, mas não pertence à árvore versionada.
3.  Versões distribuídas devem permanecer em GitHub Releases, não na
    árvore de fontes.
4.  O README duplicado `docs/contexto/handoffs/README.md` deve ser
    preservado por exigência do Gerenciador Documental, mesmo que seu
    conteúdo seja idêntico ao README de contexto.
5.  `diff_solicitado.txt` foi identificado como arquivo residual vazio e
    sua exclusão foi autorizada pelo responsável.
6.  A revisão geral foi dividida em três etapas: código e build,
    documentação e coerência global.
7.  Não executar testes no âmbito do GitKeeper.
8.  Para o ciclo de versionamento concluído em 22/11/2026, foram
    aprovadas as decisões:
    -   manter os testes independentes, sem integração ao CMake/CTest
        neste ciclo;
    -   versionar integralmente os 12 arquivos de `docs/contexto/`;
    -   separar implementação, testes, documentação oficial,
        contexto/handoffs e `.gitignore` em cinco commits;
    -   preservar as Releases e tags históricas, sem atualizá-las neste
        ciclo.
9.  As mensagens dos commits devem seguir Conventional Commits e usar
    descrições em português do Brasil.
10. A convenção de versões das distribuições é: versões ímpares para a
    CLI e versões pares para a GUI. A CLI segue 0.1, 0.3, 0.5...; a GUI
    segue 0.2, 0.4, 0.6...

### 5.1. `.gitignore`

Conteúdo final informado e incluído no commit `229cfaa`:

``` gitignore
# Diretórios de compilação e artefatos de build
build*/
cmake-build-*/
out/

# Arquivos locais do Qt Creator
.qtcreator/
*.user
*.user.*

# Arquivos gerados pelo CMake
CMakeFiles/
CMakeCache.txt
cmake_install.cmake
compile_commands.json
Makefile

# Arquivos compilados
*.o
*.obj
*.exe
*.dll
*.so
*.dylib
*.a
*.lib

# Arquivos de depuração
*.pdb
*.ilk

# Arquivos compactados de projeto
*.zip

#Ambiente Nand2Tetris
nand2tetris/
```

A alteração de `build/` para `build*/` foi realizada pelo responsável. A
verificação anterior por `git check-ignore -v build-cli nand2tetris`
confirmou que ambas as regras cobrem esses caminhos.

O comentário `#Ambiente Nand2Tetris` foi mantido como estava no arquivo
revisado; não foi objeto de ajuste editorial pelo GitKeeper.

### 5.2. Organização local confirmada antes do commit

-   `diff_solicitado.txt`: exclusão autorizada e anteriormente
    confirmada com `Test-Path = False`.
-   `docs/contexto/handoffs/README.md`: preservado e incluído no commit
    de contexto.
-   `.gitignore`: regra `build*/` e exclusão de `nand2tetris/` incluídas
    no quinto commit.

## 6. Releases e distribuições conhecidos

Foram identificados quatro releases prerelease no GitHub:

| Release | Tag associada | Asset |
|---|---|---|
| JackCompiler — Primeira versão de terminal (CLI) | `Versão_CLI_0.1` | `jack_compiler_cli.zip` |
| JackCompiler — Refatoração arquitetural e desacoplamento | `Refatoração_Arquitetural` | `0.8.zip` |
| `analisador_sintático` | `analisador_sinatatico` | `0.6.zip` |
| `analisador_léxico` | `analisador_léxico` | `0.4.zip` |

As duas tags dos releases mais recentes diferem das sugestões históricas
`cli-v1.0` e `refatoracao-arquitetural`. Não substituir seus nomes por
inferência.

### 6.1. Conteúdo dos pacotes

-   CLI: contém `jack_compiler_cli.exe`.
-   Refatoração arquitetural: contém `0.8/compilador.exe`,
    bibliotecas/runtime Qt, plugins e traduções.
-   Analisador sintático: contém `0.6/compilador.exe`,
    bibliotecas/runtime Qt, plugins e traduções.
-   Analisador léxico: contém `compilador.exe`, bibliotecas/runtime Qt,
    plugins e traduções.

Hashes SHA-256 informados:

  ---------------------------------------------------------------------------------------------------------------------------
  Asset                                          Tamanho SHA-256
  ------------------------- ---------------------------- --------------------------------------------------------------------
  `jack_compiler_cli.zip`                  233.069 bytes `0d47cd1987b18f63d5256b325ef9cdafe68f41c28016c695fac1a008319b4664`

  `0.8.zip`                             27.577.008 bytes `ad58f9c82fa85845aad6d34cdc7247fac34807472723d47b1d91120d8636bee5`

  `0.6.zip`                             27.587.050 bytes `a20b64eccd9200134f52f91dee7fa7929083106af6554c3dd456a8a645458d3f`

  `0.4.zip`                             28.679.091 bytes `1482deec646c5299b51023f4e6805850896b437af06e8fd320b7f56e1212db21`
  ---------------------------------------------------------------------------------------------------------------------------

Os pacotes foram inspecionados por listagem de conteúdo. Essa inspeção
não comprova, por si só, que cada distribuição foi executada em ambiente
limpo.

### 6.2. Convenção de versionamento das distribuições

Em 22/11/2026, o responsável definiu:

-   CLI: versões ímpares (0.1, 0.3, 0.5...).
-   GUI: versões pares (0.2, 0.4, 0.6...).

A convenção não altera nem renomeia Releases históricas.

### 6.3. Release CLI 0.3 --- publicada em 22/11/2026

A nova Release foi criada e verificada pelo responsável:

  --------------------------------------------------------------------------------------------------------
  Campo                               Valor
  ----------------------------------- --------------------------------------------------------------------
  Título                              `JackCompiler — CLI 0.3 com geração de código VM`

  Tag                                 `Versão_CLI_0.3`

  Commit-alvo                         `229cfaa9537c65659d064552c459e59cd75fdb07`

  Tipo                                Pre-release

  Asset                               `jack_compiler_cli.zip`

  Tamanho                             432.002 bytes

  SHA-256                             `38cacc60cf95cd0628c2e2eb65bb9900333e62167666fa451a62a163523d3065`
  --------------------------------------------------------------------------------------------------------

O ZIP foi inspecionado localmente e continha somente
`jack_compiler_cli.exe`. O responsável confirmou que o executável foi
gerado a partir do commit `229cfaa`. Uma primeira inspeção encontrou
`jack_cli.exe`; o nome interno foi corrigido antes da publicação.

A tag foi criada localmente e publicada pelo responsável:

``` text
git tag Versão_CLI_0.3 229cfaa9537c65659d064552c459e59cd75fdb07
git push origin Versão_CLI_0.3
```

A consulta remota confirmou:

``` text
229cfaa9537c65659d064552c459e59cd75fdb07 refs/tags/Versão_CLI_0.3
```

A GitHub Release foi criada como prerelease, com target explícito
`229cfaa`. `gh release view` confirmou título, tag, commit-alvo, tipo,
asset enviado e digest. O digest publicado pelo GitHub coincide com o
SHA-256 calculado localmente.

URL:
https://github.com/slovich/JackCompiler/releases/tag/Vers%C3%A3o_CLI_0.3

A Release CLI 0.1 e suas tags/assets históricos foram preservados.

**Limpeza local pendente de confirmação:** foi orientada a exclusão de
`build-cli/jack_compiler_cli.zip`, mas não foi recebida saída
confirmando a execução nem o resultado de `Test-Path`. Não afirmar que o
ZIP local foi removido até nova verificação.

### 6.4. Situação das tags remotas após a publicação

`git ls-remote --tags origin` mostrou as quatro tags históricas. Após a
publicação, uma consulta específica confirmou também `Versão_CLI_0.3` no
commit `229cfaa`. Não foi executado `fetch`.

## 7. Revisão técnica e documental --- histórico relevante

A revisão geral do conjunto foi concluída antes da preparação dos
commits. O GitKeeper atuou apenas na inspeção de fontes, diffs,
inventário e organização para versionamento; não executou testes nem
alterou código ou documentação oficial.

### 7.1. Código e build

Foram examinados, por meio das fontes fornecidas pelo responsável:

-   `CMakeLists.txt`;
-   entrada da CLI;
-   implementação da CLI VM;
-   `SymbolTable`;
-   `VMWriter`;
-   `VMCodeGenerator`;
-   testes unitários e estendidos desses componentes.

A arquitetura observada foi considerada coerente:

-   `jack_core`: núcleo estático do compilador;
-   `jack_cli`: interface de linha de comando, sem dependência de Qt;
-   `compilador`: aplicação gráfica Qt, condicional ao build GUI.

A geração VM está associada ao fluxo não interativo da CLI. Não há
evidência para declarar que a GUI também oferece essa funcionalidade.

Os testes independentes de `SymbolTable`, `VMWriter` e `VMCodeGenerator`
não estavam integrados ao CMake/CTest examinado. Os quatro arquivos de
teste possuem `main()` próprios e são compatíveis com execução como
programas independentes.

A decisão aprovada para o ciclo foi manter os testes independentes, sem
integração ao CMake/CTest. Isso é uma decisão de organização, não uma
afirmação de que a cobertura seja exaustiva.

### 7.2. Testes e validação --- resultados históricos relatados

Resultados fornecidos pelo usuário:

-   SymbolTable: 8/8 casos aprovados.
-   VMWriter: 14/14 casos aprovados.
-   Build CMake: `jack_core` e `jack_cli` compilados com sucesso.
-   Seis programas oficiais Project 11 compilados, com 11 arquivos VM
    gerados.
-   Seven, Average, ComplexArrays e ConvertToBin aprovados no VM
    Emulator desktop nos cenários descritos.
-   Pong e movimentação de Square aprovados no emulador online oficial,
    conforme relato do desenvolvedor.
-   Redimensionamento de Square também não funcionou com o compilador
    oficial no mesmo emulador online.

A aprovação é delimitada ao escopo testado. Não representa cobertura
exaustiva da linguagem Jack.

O relatório de testes não possui hash de commit associado. Não vincular
seus resultados a um commit específico sem nova evidência.

O GitKeeper não executou testes durante o ciclo de versionamento e não
deve apresentar os resultados acima como execução própria.

### 7.3. Documentação oficial e contexto

Os documentos oficiais revisados foram aprovados nos seguintes escopos:

-   README principal: aprovado;
-   arquitetura: bloco 2, versão revisada aprovada;
-   testes: bloco 3, versão revisada aprovada;
-   linguagem Jack: versão final V3 aprovada após ajustes na seção 5.5 e
    conversão de tabelas;
-   compilação: versão V3 aprovada;
-   manual CLI: versão V3 aprovada, com ressalva documental não
    impeditiva sobre a confirmação de caminho absoluto na opção 9;
-   manual GUI: versão V2 aprovada no escopo atual;
-   documentação sobre uso de IA: aprovada;
-   `docs/contexto/`: registros, decisões, estado, protocolo e handoffs
    revisados e aprovados.

O Gerenciador Documental determinou a preservação de
`docs/contexto/handoffs/README.md`. O arquivo foi mantido e incluído no
quarto commit.

O relatório `relatorio_testes_vmcodegenerator.md` foi classificado como
registro complementar, não como handoff, e sua organização foi refletida
no índice de handoffs.

### 7.4. Whitespace intencional em documentos de contexto

Durante a preparação do quarto commit, `git diff --cached --check`
apontou 14 ocorrências de trailing whitespace em linhas de metadados nos
arquivos:

-   `docs/contexto/handoffs/desenvolvedor.md` --- linhas 3, 4 e 5;
-   `docs/contexto/handoffs/gitkeeper.md` --- linhas 3, 4, 5, 6 e 7;
-   `docs/contexto/handoffs/relatorio_testes_vmcodegenerator.md` ---
    linhas 3, 4 e 5;
-   `docs/contexto/handoffs/testador.md` --- linhas 3, 4 e 5.

O Arquiteto de Documentação emitiu parecer expresso:

1.  preservar os 14 espaços, pois não são erros editoriais;
2.  não solicitar correções aos responsáveis;
3.  não alterar o conteúdo dos quatro arquivos;
4.  manter o staging sem novo `git add`;
5.  aceitar que `git diff --cached --check` aponte as 14 ocorrências.

O staging foi aprovado com essa ressalva e o quarto commit foi criado
sem modificar os documentos. Essas ocorrências são uma exceção
documental intencional, não uma pendência de correção.

O `git diff --check` executado após a publicação retornou sem saída
porque a working tree estava limpa; isso não significa que os espaços
tenham sido removidos dos documentos versionados.

### 7.5. Parecer consolidado

A revisão do conjunto e a preparação do versionamento foram concluídas.
Os cinco commits foram criados e publicados, com separação entre
implementação, testes, documentação oficial, contexto/handoffs e regras
de ignore.

Não há pendência de versionamento identificada no encerramento deste
ciclo. Isso não equivale a uma declaração de ausência de defeitos no
compilador, nem substitui futuras revisões técnicas, testes ou decisões
de produto.

## 8. Estado do checkout e referências após a Release CLI 0.3

### 8.1. Estado local após a atualização deste handoff

Em 22/11/2026, após a substituição do arquivo pela versão revisada, o
responsável forneceu as seguintes evidências:

``` text
PS E:\Projetos\Compiladores\compilador> git status --short --branch
## main...origin/main
 M docs/contexto/handoffs/gitkeeper.md

PS E:\Projetos\Compiladores\compilador> git log -1 --oneline --decorate
229cfaa (HEAD -> main, tag: Versão_CLI_0.3, origin/main, origin/HEAD) chore: atualizar regras de exclusão do Git

PS E:\Projetos\Compiladores\compilador> git diff --stat
 docs/contexto/handoffs/gitkeeper.md | 717 +++++++++++++++++++++++-------------
 1 file changed, 455 insertions(+), 262 deletions(-)

PS E:\Projetos\Compiladores\compilador> git diff --cached --stat
[sem saída]

PS E:\Projetos\Compiladores\compilador> git diff --check
[sem saída]
```

Conclusões sustentadas por essas saídas:

-   branch atual: `main`;
-   `HEAD`: `229cfaa`, também identificado pela tag `Versão_CLI_0.3`;
-   `origin/main` e `origin/HEAD` apontam para `229cfaa` nas referências
    locais exibidas;
-   somente `docs/contexto/handoffs/gitkeeper.md` aparece modificado;
-   não há alterações staged;
-   o diff contém 455 inserções e 262 remoções;
-   `git diff --check` não apontou erros de whitespace.

O Git emitiu aviso de que LF será convertido para CRLF quando tocar
novamente o arquivo. Esse aviso, isoladamente, não indica corrupção nem
falha na verificação de whitespace.

A publicação da CLI 0.3 apontou explicitamente para `229cfaa`, não para
o conteúdo modificado da working tree. O diff documental ainda não foi
registrado em commit nem publicado.

### 8.2. Referências remotas confirmadas

Após a publicação, `git ls-remote --tags origin "Versão_CLI_0.3"`
retornou:

``` text
229cfaa9537c65659d064552c459e59cd75fdb07 refs/tags/Versão_CLI_0.3
```

`gh release view` confirmou o asset e o digest remoto. Não foi executado
`fetch` neste ciclo.

## 9. Pendências e recomendações para um próximo ciclo

### 9.1. Pendências imediatas

1.  Confirmar a limpeza local do pacote publicado:
    `build-cli/jack_compiler_cli.zip`. A exclusão foi orientada, mas não
    há confirmação de execução neste registro.
2.  Concluir a revisão do diff de `docs/contexto/handoffs/gitkeeper.md`.
    A inspeção mais recente confirmou que esse é o único arquivo
    modificado, sem alterações staged e sem apontamentos de
    `git diff --check`.
3.  Solicitar autorização explícita antes de executar `git add` e
    `git    commit`. A mensagem prevista é
    `docs: atualizar handoff do GitKeeper após release CLI 0.3`.
4.  Antes do staging, obter nova fotografia do estado Git e revisar o
    conteúdo que será incluído no índice.

### 9.2. Decisões já tomadas e que não devem ser reabertas sem novo motivo

-   testes permanecem independentes, sem integração CMake/CTest neste
    ciclo;
-   os 12 arquivos de `docs/contexto/` foram versionados;
-   implementação, testes, documentação oficial, contexto/handoffs e
    `.gitignore` foram separados em cinco commits;
-   Releases e tags históricas foram preservadas;
-   a CLI usa versões ímpares e a GUI versões pares;
-   CLI 0.3 foi publicada como prerelease na tag `Versão_CLI_0.3`;
-   mensagens de commit usam descrições em português do Brasil;
-   os 14 espaços em branco intencionais nos metadados foram
    preservados.

### 9.3. Próxima verificação Git

Antes de qualquer nova operação, solicitar uma nova fotografia do
repositório:

``` powershell
git status --short --branch
git branch --show-current
git log -1 --oneline --decorate
git diff --stat
git diff --cached --stat
git diff --check
git branch -vv
git remote -v
```

Não executar `fetch` automaticamente. Se for necessário confirmar o
estado atual do servidor, explicar previamente o efeito e solicitar
autorização.

Qualquer nova operação de escrita --- `add`, `commit`, `push`, merge,
rebase, reset, alteração de tags ou Releases --- continua dependendo de
autorização explícita.

## 10. Histórico de operações realizadas pelo GitKeeper neste ciclo

O GitKeeper orientou a preparação, conferência e sequência de
versionamento. O responsável executou os comandos no PowerShell e
forneceu as saídas.

Operações confirmadas no ciclo anterior:

-   `git add`: staging seletivo dos cinco grupos;
-   `git commit`: cinco commits criados após autorização individual;
-   `git push origin main`: publicação dos cinco commits;
-   comandos de inspeção Git: executados pelo responsável.

Operações confirmadas para a CLI 0.3:

-   `git tag Versão_CLI_0.3 229cfaa...`: criação da tag local;
-   `git push origin Versão_CLI_0.3`: publicação da tag;
-   `gh release create`: criação da Release prerelease, com target
    `229cfaa` e asset `jack_compiler_cli.zip`;
-   `gh release view`: confirmação dos metadados e digest do asset;
-   `git ls-remote --tags origin "Versão_CLI_0.3"`: confirmação da tag
    remota.

Não foram executados neste ciclo:

-   `git fetch`;
-   merges ou rebases;
-   resets, cleans ou outras operações destrutivas;
-   criação ou exclusão de branches;
-   exclusão ou atualização de tags/releases existentes;
-   testes pelo GitKeeper;
-   alterações diretas do GitKeeper nos arquivos do checkout.

A limpeza do ZIP local foi orientada, mas permanece sem confirmação.

## 11. Histórico deste handoff

  -----------------------------------------------------------------------
  Data                    Atualização             Conteúdo
  ----------------------- ----------------------- -----------------------
  22/11/2026              Versão inicial          Preparação do handoff
                                                  com base no dossiê de
                                                  transferência e
                                                  contexto histórico.

  22/11/2026              Atualizações de         Incorporação das saídas
                          auditoria               iniciais de Git,
                                                  branches, remotos,
                                                  releases, alterações
                                                  locais, revisão de
                                                  código/build e
                                                  auditoria documental.

  22/11/2026              Encerramento do         Registro dos cinco
                          versionamento           commits, escopos,
                                                  hashes, mensagens em
                                                  português, ressalva dos
                                                  14 espaços
                                                  intencionais, push
                                                  confirmado e
                                                  sincronização de `main`
                                                  com `origin/main`.

  22/11/2026              Publicação da CLI 0.3   Registro da convenção
                                                  de versões CLI/GUI, tag
                                                  `Versão_CLI_0.3`,
                                                  Release prerelease,
                                                  asset, digest e
                                                  pendência de limpeza
                                                  local.
  -----------------------------------------------------------------------

------------------------------------------------------------------------

**Regra de integridade:** este handoff é um registro de contexto e
evidências, não uma autorização para modificar o repositório. O estado
real do checkout deve ser novamente verificado antes de qualquer
operação Git. Fatos históricos, resultados relatados, decisões aprovadas
e pendências devem permanecer claramente diferenciados.

## 12. Atualização de contexto --- candidata AssemblyPublisher / VMTranslator v2.3 (29/11/2026)

### 12.1. Origem e escopo

Durante a revisão de versionamento da VMTranslator, o GitKeeper
encaminhou consulta técnica sobre duas possíveis lacunas na
implementação POSIX do `AssemblyPublisher`: recuperação do destino
original após falha da segunda renomeação e exclusividade na criação do
temporário. A avaliação confirmou lacunas reais na implementação
original e insuficiência da cobertura simulada para demonstrar as
operações nativas POSIX.

A frente de correções foi conduzida pelo Desenvolvedor em conjunto com o
Testador. Ela é posterior ao encerramento formal do Incremento 06 e não
altera retroativamente aquele encerramento.

### 12.2. Evolução da candidata

-   **v1:** primeira correção; avaliação independente ainda identificou
    `DEF-POSIX-01`, `DEF-POSIX-02` e `DEF-POSIX-03`; não suficiente.
-   **v2:** estratégia POSIX reformulada, com garantia forte restrita ao
    Linux, `renameat2(..., RENAME_NOREPLACE)`, reserva exclusiva do
    temporário e rollback sem sobrescrita de caminhos ocupados. POSIX
    não Linux falha com `ENOTSUP`.
-   **v2.1:** correção sintática em `cli/src/compilador_vm_cli.cpp`, sem
    alteração da estratégia do `AssemblyPublisher`. Build/CTest Windows
    6/6 foram informados pelo responsável para essa versão; não são
    validação Windows independente do Testador.
-   **v2.2:** correção da instrução Assembly Hack emitida para `add`.
-   **v2.3:** correção adicional de `and` e `or`, além de `add`, com
    formas canônicas `M=D+M`, `M=D&M` e `M=D|M`.

Candidata v2.3:

-   Pacote:
    `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`.
-   SHA-256:
    `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.
-   Base declarada: `source(8).zip`, SHA-256
    `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.

### 12.3. Evidências e parecer

-   Build e CTest Linux independentes na v2.3: **5/5 PASS**.
-   Project 07: cinco programas traduzidos no Windows e executados na
    IDE online oficial, com comparação `.cmp`: **5/5 PASS**. As
    evidências foram fornecidas pelo responsável e analisadas pelo
    Testador.
-   O build Windows GCC 13.1.0 da v2.3 foi realizado pelo responsável,
    mas o CTest daquela configuração não registrou testes
    (`No tests   were found`), pois a opção de ativação da suíte não
    estava habilitada. Isso não é resultado PASS/FAIL de CTest Windows.
-   Build/CTest Windows independentes pelo Testador e regressão dinâmica
    Windows do `AssemblyPublisher`: pendentes.
-   Os testes dinâmicos extensos do `AssemblyPublisher` executados na
    v2.1 não foram repetidos na v2.3. Os arquivos de produção do
    `AssemblyPublisher` foram confirmados byte a byte idênticos entre
    v2.2 e v2.3, mas a identidade não deve ser confundida com repetição
    dos testes.

**Parecer independente da v2.3: INCONCLUSIVO para o pacote completo.**
As correções `add`, `and` e `or` foram confirmadas nos cenários
avaliados. A inconclusão decorre das pendências de homologação do
`AssemblyPublisher` e da validação independente Windows.

### 12.4. Riscos residuais e gates

Permanecem explicitamente registrados:

-   o diretório de publicação deve ser confiável; após `close()` e antes
    da publicação, agente com permissão no diretório pode substituir o
    pathname temporário;
-   não há `fsync()` explícito do diretório pai; não prometer
    durabilidade da entrada do diretório após queda de energia;
-   POSIX não Linux retorna `ENOTSUP`; macOS/BSD não foram validados.

Gates pendentes antes de qualquer recomendação de homologação integral:

1.  build e CTest Windows/MinGW limpos, com
    `BUILD_VMTRANSLATOR_TESTS=ON` e
    `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`;
2.  confirmar por `ctest -N` o registro dos testes esperados, inclusive
    `assemblypublisher_windows_tests`;
3.  regressão dinâmica nativa Windows do `AssemblyPublisher`;
4.  decidir se a matriz dinâmica POSIX anterior pode ser vinculada à
    v2.3 por identidade criptográfica dos arquivos de produção ou se
    precisa ser repetida na árvore v2.3.

### 12.5. Orientação de versionamento

A v2.3 pode permanecer identificada como **candidata à revisão**, com
parecer global INCONCLUSIVO. Isso não equivale a aprovação de release e
não autoriza `git add`, `commit`, criação/alteração de tag, release ou
push.

Antes de qualquer operação, obter nova fotografia do checkout e revisar
os diffs efetivos. Não presumir que o pacote candidato corresponde ao
`HEAD`, ao working tree ou ao conteúdo remoto. Separar commits de
código, testes e documentação conforme o diff real e as decisões do
responsável. Preservar os hashes e a proveniência das evidências.

Nenhuma operação Git foi realizada nesta atualização documental.

------------------------------------------------------------------------

## 13. Consolidação documental e estado de versionamento --- 30/11/2026

### 13.1. Contexto do ciclo

Após a atualização dos handoffs do Analista, Desenvolvedor e Testador
sobre a candidata AssemblyPublisher / VMTranslator v2.3, foi conduzida
uma consolidação dos documentos gerais do projeto.

A revisão preservou as seguintes distinções:

-   o encerramento formal do Incremento 06 não foi revogado;
-   a atividade AssemblyPublisher / VMTranslator é posterior e
    independente daquele encerramento;
-   `VMTranslator` coordena a tradução VM → Assembly Hack;
-   `AssemblyCodeWriter` gera as instruções Assembly Hack;
-   `AssemblyPublisher` publica e substitui o arquivo de saída;
-   as correções `add`, `and` e `or` pertencem à geração Assembly Hack;
-   a candidata v2.3 continua com parecer independente **INCONCLUSIVO
    para o pacote completo**.

As formas canônicas confirmadas nos cenários avaliados são:

``` text
add = M=D+M
and = M=D&M
or  = M=D|M
```

A identidade dos arquivos de produção do AssemblyPublisher entre v2.2 e
v2.3 não deve ser confundida com repetição integral dos testes dinâmicos
na v2.3.

### 13.2. Documentos consolidados

O ciclo documental foi organizado em nove arquivos:

1.  `docs/contexto/decisoes-e-pendencias.md`
2.  `docs/contexto/estado-atual.md`
3.  `docs/contexto/handoffs/analista.md`
4.  `docs/contexto/handoffs/desenvolvedor.md`
5.  `docs/contexto/handoffs/gitkeeper.md`
6.  `docs/contexto/handoffs/testador.md`
7.  `docs/tecnico/arquitetura.md`
8.  `docs/tecnico/testes.md`
9.  `docs/usuario/manual-cli.md`

Os três handoffs especializados foram revisados quanto à identidade da
candidata v2.3, hashes, proveniência das evidências, riscos residuais,
pendências e parecer INCONCLUSIVO.

A seção 10.2 de `docs/tecnico/testes.md` foi corrigida para distinguir
as opções CMake:

-   `BUILD_VMTRANSLATOR_TESTS=ON`: habilita `vmtranslator_tests`,
    `vmtranslator_functional_tests`, `vmtranslator_cli_integration`,
    `assemblypublisher_tests` e, em Windows,
    `assemblypublisher_windows_tests`;
-   `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`: habilita
    `comparadorxml_regression_tests`, que não integra automaticamente a
    suíte VMTranslator.

A versão corrigida de `docs/tecnico/testes.md` foi incorporada ao
staging pelo responsável.

### 13.3. Revisão do staging documental

O responsável executou staging seletivo dos refinamentos documentais e
forneceu as saídas de verificação.

Último resumo staged confirmado:

``` text
9 files changed, 8328 insertions(+), 890 deletions(-)
```

A lista staged continha exatamente os nove documentos da seção 13.2,
todos modificados (`M`).

Verificações fornecidas:

``` text
git diff --cached --check
[sem saída]

git diff --check
[sem apontamentos de whitespace]
```

O Git emitiu avisos LF → CRLF para alguns arquivos da working tree.
Esses avisos foram tratados como conversões de finais de linha do
ambiente Windows, não como erros de conteúdo.

O staging estava limpo quanto a whitespace na última conferência. Isso
não significa que o conteúdo staged e a working tree de todos os
arquivos sejam necessariamente idênticos; o status individual deve ser
consultado antes de qualquer commit.

### 13.4. Estado específico deste handoff

Na saída de `git status --short`, `docs/contexto/handoffs/gitkeeper.md`
apareceu como `MM`:

-   primeira letra `M`: existe uma versão modificada no staging;
-   segunda letra `M`: há uma alteração adicional na working tree em
    relação à versão staged.

O diff unstaged fornecido pelo responsável mostrou somente a atualização
do cabeçalho, de 22/11 para 29/11/2026, com inclusão de hard line breaks
(`\`) nas linhas de metadados.

O arquivo-base recebido e revisado continha as seções históricas até a
seção 12. Esta versão preserva essas seções e atualiza o cabeçalho para
30/11/2026, acrescentando o registro do ciclo documental e do estado Git
mais recente.

Depois de salvar este arquivo no checkout, será necessário revisar o
diff e adicionar seletivamente `docs/contexto/handoffs/gitkeeper.md` ao
staging, mediante autorização do responsável.

### 13.5. Estado Git confirmado na última fotografia recebida

O responsável forneceu:

``` text
PS E:\Projetos\Compiladores\compilador> git status --short --branch
## main...origin/main
```

E:

``` text
PS E:\Projetos\Compiladores\compilador> git log -1 --oneline --decorate
46bc138 (HEAD -> main, tag: Versão_CLI_0.37, origin/main, origin/HEAD) docs: atualizar handoffs após conclusão do Comparador XML
```

Assim, na última fotografia:

-   branch: `main`;
-   `HEAD`: `46bc138`;
-   mensagem:
    `docs: atualizar handoffs após conclusão do Comparador XML`;
-   tag local exibida: `Versão_CLI_0.37`;
-   referência local `origin/main`: `46bc138`;
-   referência local `origin/HEAD`: `46bc138`.

Não houve `fetch` nesta conferência. Portanto, a igualdade entre `main`
e `origin/main` descreve as referências locais disponíveis, não uma
consulta atualizada ao servidor remoto.

### 13.6. Alterações mantidas fora do staging documental

A última saída de `git status --short` mostrou alterações fora do
staging, incluindo:

-   `CMakeLists.txt`;
-   `README.md`;
-   `cli/src/compilador_vm_cli.cpp`;
-   `docs/contexto/README.md`;
-   `docs/contexto/handoffs/README.md`;
-   `docs/desenvolvimento/uso-de-inteligencia-artificial.md`;
-   `docs/instalacao/compilacao.md`;
-   `docs/usuario/manual-gui.md`.

Também foram listados arquivos e diretórios novos relacionados a:

-   `AssemblyPublisher`;
-   `VMTranslator`;
-   testes do AssemblyPublisher e da VMTranslator;
-   relatórios técnicos da correção Assembly Hack v2.2 e v2.3;
-   relatórios complementares dos handoffs;
-   documentação de limpeza de artefatos da raiz.

Essas alterações não fazem parte do commit documental dos nove arquivos
e não devem ser incluídas acidentalmente.

### 13.7. CLI 0.37 --- ressalva de publicação

A última fotografia Git mostra a tag local `Versão_CLI_0.37` associada a
`46bc138`.

Isso não comprova, por si só:

-   que a tag foi enviada ao servidor remoto;
-   que uma GitHub Release foi criada;
-   que o asset `jack_compiler_cli.zip` foi publicado;
-   que o ZIP avaliado foi produzido a partir do checkout exatamente no
    commit `46bc138`.

O pacote examinado anteriormente apresentou SHA-256:

`13eb2172364e208cca062400e4ac6216ae7958e93f4d9f6149fd59944ae790e3`

O executável nele contido apresentou SHA-256:

`872c19742d981cd3b7a4de58c468ca3d8794c77e08d0c7d363a9d8225d0b80fe`

A origem do build no commit final não foi confirmada no registro
disponível. Portanto, não declarar a Release CLI 0.37 como publicada sem
evidência adicional.

### 13.8. Situação da candidata AssemblyPublisher / VMTranslator v2.3

A candidata v2.3 permanece com parecer independente **INCONCLUSIVO para
o pacote completo**.

As correções de `add`, `and` e `or` foram confirmadas nos cenários
avaliados. Permanecem pendentes:

1.  build e CTest Windows independentes com as opções pertinentes
    habilitadas;
2.  confirmação por `ctest -N` de `assemblypublisher_windows_tests`;
3.  regressão dinâmica Windows do AssemblyPublisher;
4.  decisão sobre vincular a matriz dinâmica POSIX da v2.1 à v2.3 por
    identidade dos arquivos de produção ou repetir a matriz na árvore
    v2.3.

Os riscos POSIX residuais continuam documentados na seção 12 deste
handoff. Não prometer suporte geral a macOS/BSD nem durabilidade após
queda de energia.

Nenhuma autorização de commit, tag, Release ou push da implementação
decorre da revisão documental.

------------------------------------------------------------------------

## 14. Procedimento para concluir o ciclo documental atual

Antes de qualquer commit, solicitar nova fotografia do repositório e
revisar o conteúdo staged e unstaged.

Após salvar esta versão de `docs/contexto/handoffs/gitkeeper.md`, o
responsável deverá conferir:

``` powershell
git diff -- docs/contexto/handoffs/gitkeeper.md
git diff --check
git status --short
```

Se o conteúdo estiver correto, solicitar autorização para adicionar
somente o handoff:

``` powershell
git add -- docs/contexto/handoffs/gitkeeper.md
```

Em seguida, verificar:

``` powershell
git diff --cached --check
git diff --check
git diff --cached --stat
git diff --cached --name-status
git status --short --branch
```

O objetivo é confirmar que o staging contém exatamente os nove
documentos pretendidos e que implementação, testes e relatórios
continuam fora dele.

Mensagem de commit proposta:

``` text
docs: atualizar documentação da VMTranslator e do AssemblyPublisher
```

Essa mensagem é apenas uma proposta. O commit depende de autorização
explícita do responsável.

Após eventual commit, conferir hash, mensagem, arquivos incluídos e
estado da working tree. Não executar `push` sem autorização específica.

------------------------------------------------------------------------

## 15. Regras de integridade para os próximos ciclos

1.  Não confundir working tree, staging, commit, referência local
    `origin/main` e estado remoto real.
2.  Não confundir tag local com tag publicada.
3.  Não confundir tag publicada com GitHub Release publicada.
4.  Não confundir Release publicada com homologação técnica.
5.  Não transferir resultados de testes de uma versão para outra sem
    justificativa técnica e documental.
6.  Não classificar `No tests were found` como PASS ou FAIL.
7.  Não transformar parecer INCONCLUSIVO em aprovação por conveniência
    de versionamento.
8.  Não remover riscos residuais documentados sem decisão e evidência
    técnica.
9.  Não misturar alterações de código e documentação em um commit sem
    justificativa e autorização.
10. Não afirmar que uma operação Git foi realizada sem saída
    correspondente.
11. Não executar `fetch`, operações destrutivas, commit, push, criação
    de tags ou Releases sem as autorizações previstas neste handoff.
12. Preservar a proveniência das evidências fornecidas pelo responsável
    e pelos agentes especializados.

------------------------------------------------------------------------

## 16. Histórico deste handoff --- complemento

  -----------------------------------------------------------------------
  Data                    Atualização             Conteúdo
  ----------------------- ----------------------- -----------------------
  30/11/2026              Consolidação documental Registro dos nove
                                                  documentos staged,
                                                  correção da separação
                                                  das opções CMake,
                                                  estado Git em
                                                  `46bc138`, alterações
                                                  fora do staging e
                                                  ressalvas sobre CLI
                                                  0.37 e candidata v2.3.

  -----------------------------------------------------------------------

------------------------------------------------------------------------

**Regra de integridade:** este handoff é um registro de contexto e
evidências, não uma autorização para modificar o repositório. O estado
real do checkout deve ser novamente verificado antes de qualquer
operação Git. Fatos históricos, resultados relatados, decisões aprovadas
e pendências devem permanecer claramente diferenciados.


------------------------------------------------------------------------

## 17. Atualização posterior — publicação documental e revisão da VMTranslator / AssemblyPublisher

### 17.1. Commit documental publicado

Após a consolidação dos nove documentos, foi criado e publicado o commit:

- Hash: `1feac9b`
- Mensagem: `docs: atualizar documentação da VMTranslator e do AssemblyPublisher`
- Conteúdo: nove documentos, 8.803 inserções e 987 remoções.
- Push: concluído com confirmação do remoto:
  `46bc138..1feac9b  main -> main`.

O commit contém exclusivamente:

- `docs/contexto/decisoes-e-pendencias.md`
- `docs/contexto/estado-atual.md`
- `docs/contexto/handoffs/analista.md`
- `docs/contexto/handoffs/desenvolvedor.md`
- `docs/contexto/handoffs/gitkeeper.md`
- `docs/contexto/handoffs/testador.md`
- `docs/tecnico/arquitetura.md`
- `docs/tecnico/testes.md`
- `docs/usuario/manual-cli.md`

Não foram incluídos código, testes ou relatórios de implementação nesse commit.

A confirmação de push foi recebida. Não houve `fetch`. Não foi fornecida uma nova saída de `git status` após o push; portanto, não afirmar com base apenas nessa confirmação que todas as referências locais foram posteriormente verificadas.

Nenhuma tag ou GitHub Release foi criada nessa operação.

### 17.2. Fotografia do checkout após o commit e antes do push

A última saída completa de `git status --short --branch`, recebida após o commit `1feac9b` e antes do push, mostrou:

- Branch: `main`.
- Relação local: `main...origin/main [ahead 1]`.
- Índice/staging: vazio.
- Oito arquivos rastreados modificados, ainda fora do commit.
- Vinte e dois arquivos não rastreados.

Arquivos rastreados modificados:

- `CMakeLists.txt`
- `README.md`
- `cli/src/compilador_vm_cli.cpp`
- `docs/contexto/README.md`
- `docs/contexto/handoffs/README.md`
- `docs/desenvolvimento/uso-de-inteligencia-artificial.md`
- `docs/instalacao/compilacao.md`
- `docs/usuario/manual-gui.md`

Arquivos não rastreados:

- `cli/include/jack/cli/assemblypublisher.h`
- `cli/src/assemblypublisher.cpp`
- `core/include/jack/vmtranslator/assemblycodewriter.h`
- `core/include/jack/vmtranslator/translationsymbols.h`
- `core/include/jack/vmtranslator/vmparser.h`
- `core/include/jack/vmtranslator/vmtranslator.h`
- `core/src/vmtranslator/assemblycodewriter.cpp`
- `core/src/vmtranslator/vmparser.cpp`
- `core/src/vmtranslator/vmtranslator.cpp`
- `docs/contexto/handoffs/relatorios/README.md`
- `docs/contexto/handoffs/relatorios/relatorio_avaliacao_independente_vmtranslator_incremento03_2026-11-29.md`
- `docs/contexto/handoffs/relatorios/relatorio_avaliacao_independente_vmtranslator_incremento04_2026-11-29.md`
- `docs/contexto/handoffs/relatorios/relatorio_avaliacao_independente_vmtranslator_incremento06_2026-11-29.md`
- `docs/contexto/limpeza-artefatos-raiz.md`
- `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_2.md`
- `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_3.md`
- `tests/assemblypublisher_tests.cpp`
- `tests/assemblypublisher_windows_tests.cpp`
- `tests/vmtranslator_cli_integration.cmake`
- `tests/vmtranslator_functional_driver.cpp`
- `tests/vmtranslator_functional_tests.py`
- `tests/vmtranslator_tests.cpp`

Essa fotografia é histórica, anterior ao push. As alterações acima não foram incluídas no commit `1feac9b`. O push confirmou apenas a publicação desse commit documental. Antes de qualquer operação Git posterior, solicitar nova fotografia do estado do checkout.

### 17.3. Revisão estrutural inicial da implementação

O usuário forneceu o diff de `CMakeLists.txt` e `cli/src/compilador_vm_cli.cpp`, salvo localmente como:

`E:\Projetos\Compiladores\diff_implementacao_vmtranslator.txt`

A revisão estrutural identificou a seguinte organização:

- `VMParser`: leitura, interpretação e validação dos comandos VM.
- `AssemblyCodeWriter`: emissão de Assembly Hack.
- `VMTranslator`: coordenação da tradução.
- `AssemblyPublisher`: publicação/substituição do arquivo `.asm`.
- CLI: opção `--translate`, coleta das entradas, coordenação da tradução e publicação.

O fluxo observado no diff inclui:

- entrada por arquivo `.vm` ou diretório;
- enumeração não recursiva dos arquivos `.vm` diretamente no diretório;
- ordenação dos arquivos pelo nome;
- ativação do Bootstrap quando a entrada é diretório e contém `Sys.vm`;
- geração do arquivo `.asm` no diretório de entrada;
- tratamento específico de caminhos Unicode no Windows;
- integração dos testes pela opção `BUILD_VMTRANSLATOR_TESTS`.

A descrição original dessa opção CMake dizia habilitar testes unitários da VMTranslator, embora ela também habilitasse testes funcionais, integração CLI e testes do AssemblyPublisher. Esse detalhe foi encaminhado para avaliação do Desenvolvedor.

Essa revisão foi estrutural e baseada no diff fornecido; não foi execução de testes nem certificação funcional independente.

### 17.4. Pacote de fontes inicialmente revisado

O pacote fornecido pelo usuário:

`fontes_vmtranslator_assemblypublisher.zip`

- Tamanho: 34.886 bytes.
- SHA-256:
  `9dd9f65c1b93cebf3009f8a389edeb0801cb29e1e5089dcae3b77225d0c73155`.
- Continha 15 arquivos de cabeçalho, implementação e testes.
- A integridade do ZIP foi conferida.

A revisão estrutural identificou dois pontos para avaliação especializada:

1. A determinação do nome de saída para entradas de diretório `.` e `..` poderia produzir nomes inesperados (`..asm` e `...asm`), pois `lexically_normal().filename()` pode retornar literalmente `.` ou `..`. A integração CLI não cobria esses casos.
2. Em `tests/assemblypublisher_tests.cpp`, a condição `#ifndef _WIN32` abrangia três testes dependentes de `renameat2(RENAME_NOREPLACE)`, que é estratégia Linux-only, e um teste de reserva exclusiva baseado em `open(O_CREAT | O_EXCL)`, que é POSIX genérico. Era necessário distinguir as plataformas sem introduzir fallback para macOS/BSD.

Também foi apontada a descrição excessivamente estreita da opção `BUILD_VMTRANSLATOR_TESTS`.

### 17.5. Avaliação e pacote corretivo do Desenvolvedor

O Desenvolvedor respondeu aos três apontamentos e preparou um pacote corretivo de cinco arquivos. O usuário informou expressamente que **não substituiu esses arquivos no checkout** e solicitou que as conclusões fossem registradas neste handoff para encaminhamento ao Analista.

Pacote recebido:

`JackCompiler_GitKeeper_revisao_tecnica_VMTranslator_AssemblyPublisher(1).zip`

- Cinco entradas.
- Tamanho: 74.895 bytes.
- SHA-256:
  `86ee10e00683c0783888ab97a51bbf1978b127d97a6d2a364ca3bde194151b48`.

Arquivos incluídos no pacote:

1. `CMakeLists.txt`
2. `cli/src/compilador_vm_cli.cpp`
3. `tests/assemblypublisher_tests.cpp`
4. `tests/vmtranslator_cli_integration.cmake`
5. `docs/contexto/handoffs/desenvolvedor.md`

O Desenvolvedor classificou os três pontos como confirmados e informou as seguintes correções propostas:

**Ponto A — nome de saída para `.` e `..`**

- O Desenvolvedor confirmou que a condição anterior para `filename()` vazio não tratava os componentes especiais `.` e `..`.
- O pacote propõe utilizar `std::filesystem::canonical()` nesses casos para obter o nome do diretório resolvido.
- Foram acrescentados dois cenários à integração CLI, um para `.` e outro para `..`.
- Para a raiz do sistema de arquivos, que não possui nome final, o pacote propõe diagnóstico em vez de publicar arquivo com nome ambíguo.
- O comportamento para arquivos VM individuais e diretórios convencionais foi declarado preservado.

**Ponto B — guards dos testes POSIX**

- Três testes dependentes de `renameat2(RENAME_NOREPLACE)` foram restringidos a `#if defined(__linux__)`.
- O teste de reserva exclusiva com `open(O_CREAT | O_EXCL)` permanece sob `#ifndef _WIN32`.
- Os testes com APIs simuladas permanecem disponíveis em todas as plataformas.
- O Desenvolvedor informou que `cli/src/assemblypublisher.cpp` não foi alterado e que não introduziu fallback para macOS/BSD.

**Ponto C — descrição CMake**

- A descrição proposta para `BUILD_VMTRANSLATOR_TESTS` passou a ser:
  `Habilitar testes unitários, funcionais e de integração do VMTranslator e testes do AssemblyPublisher`.
- O Desenvolvedor informou que a opção continua habilitando os mesmos targets e suítes.

A revisão estrutural do GitKeeper conferiu o pacote, seus cinco caminhos, integridade e coerência geral dos ajustes. O pacote foi considerado estruturalmente adequado para ser encaminhado ao Analista. Essa conclusão não substitui a decisão analítica sobre a necessidade, especificação e aceitação das correções.

Um detalhe editorial não bloqueador identificado na revisão: algumas mensagens internas dos testes Linux mantêm o rótulo `POSIX`, embora os testes estejam agora restritos a Linux.

### 17.6. Evidências de validação relatadas pelo Desenvolvedor

O Desenvolvedor informou ter executado configuração, compilação e CTest em:

- Linux x86_64, kernel 6.18.57;
- GCC/G++ 14.2.0;
- CMake 3.31.6.

Com ambas as opções de testes habilitadas:

- `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`
- `BUILD_VMTRANSLATOR_TESTS=ON`

Resultado relatado: **5/5 PASS**, abrangendo:

- `comparadorxml_regression_tests`;
- `vmtranslator_tests`;
- `vmtranslator_functional_tests`;
- `vmtranslator_cli_integration`;
- `assemblypublisher_tests`.

Os dois cenários novos de nomeação e os testes nativos Linux e POSIX genérico foram declarados executados e aprovados pelo Desenvolvedor.

Proveniência obrigatória: esses resultados são relato da execução do Desenvolvedor nesta revisão, não avaliação independente do Testador nem execução do GitKeeper.

O Desenvolvedor declarou não ter executado build ou CTest Windows nessa revisão, nem testes nativos macOS/BSD. Não declarar esses ambientes validados com base no resultado Linux.

### 17.7. Decisão do responsável e encaminhamento ao Analista

O responsável esclareceu a divisão de competências:

- O GitKeeper cuida de commits, pushes e publicação de Releases.
- A competência para decidir, implementar e validar correções de build pertence ao Analista, Desenvolvedor e Testador.
- O responsável afirmou que a build atual já foi testada em todos os cenários do projeto aos quais será submetida e passou sem erros.
- Não deseja iniciar agora outra mudança de build nem reabrir o ciclo de validação por iniciativa do GitKeeper.
- O responsável não substituiu os cinco arquivos do pacote corretivo no checkout.
- Solicitou que o GitKeeper registre os achados em seu handoff para que, quando encaminhado ao Analista, este avalie a necessidade de implementar as correções propostas.

Portanto, a próxima ação especializada é encaminhar este handoff ao Analista. O Analista deverá avaliar os três pontos, confrontar as propostas do Desenvolvedor com os requisitos e decisões documentados e decidir se há necessidade de implementação, rejeição ou ajuste das propostas.

O pacote corretivo permanece como artefato de avaliação. Não está aplicado no checkout, não está staged, não foi commitado e não foi publicado. Não instruir o usuário a substituí-lo ou incorporá-lo antes da decisão dos agentes competentes.

A afirmação do responsável sobre aprovação da build nos cenários previstos deve ser registrada como declaração do responsável. Ela não deve ser transformada automaticamente em homologação independente nem usada para apagar pareceres anteriores INCONCLUSIVOS relativos a escopos de validação diferentes.

### 17.8. Limites de atuação do GitKeeper neste ciclo

O GitKeeper não deve:

- solicitar nova build ou execução de testes por iniciativa própria;
- modificar os cinco arquivos do pacote corretivo;
- decidir sozinho que os apontamentos exigem correção;
- substituir a avaliação do Analista, Desenvolvedor ou Testador;
- misturar a decisão sobre correções com autorização para staging ou commit;
- adicionar qualquer dos cinco arquivos ao índice sem revisão do resultado dos agentes e autorização expressa;
- presumir que a revisão estrutural equivale a homologação funcional.

Depois da decisão dos agentes especializados, o GitKeeper retoma sua atribuição: conferir o estado real do checkout, revisar os diffs destinados ao versionamento, organizar commits, solicitar autorização explícita e publicar somente o que for autorizado.

Nenhuma operação Git foi executada durante a revisão dos pacotes corretivos. Nenhum arquivo do checkout foi substituído por iniciativa do GitKeeper. Nenhuma tag ou Release foi criada nesta etapa.

------------------------------------------------------------------------

**Regra de integridade complementar:** o pacote corretivo do Desenvolvedor é uma proposta técnica aguardando avaliação do Analista; os arquivos correspondentes não foram aplicados ao checkout. O histórico Git permanece separado das evidências de build/teste e das decisões de homologação.


------------------------------------------------------------------------

## 18. Publicação documental e preparação da distribuição Linux — CLI 0.55 (7/12/2026)

### 18.1. Estado anterior ao ciclo

O ciclo partiu do estado de versionamento em que a documentação da distribuição Linux da CLI 0.5 havia sido consolidada, mas ainda existiam alterações locais relacionadas à preparação da distribuição Linux e à atualização documental.

O responsável informou que a build Linux havia sido concluída com sucesso e que o pacote estava disponível em:

`E:\Projetos\Compiladores\compilador\build-linux-x86_64-ubuntu-24.04-release-CLI0.55\jack-cli-compiler-linux-x64.tar.gz`

A distribuição Windows já estava preparada e seria reaproveitada da Release CLI 0.5. O responsável esclareceu expressamente que a nova publicação seria a CLI 0.55, reunindo os pacotes Windows e Linux, sem modificar a Release CLI 0.5.

### 18.2. Commits documentais e de licenças

Foram criados dois commits locais, com staging seletivo e revisão antes do registro:

| Hash | Mensagem | Escopo |
|---|---|---|
| `4a3620d` | `chore: adicionar licenças da distribuição` | `LICENSE` e `LICENSE.pt-BR` |
| `9ba8cf2` | `docs: documentar homologação Linux da CLI 0.5` | Nove documentos de documentação/contexto |

O segundo commit incluiu:

- `README.md`;
- `docs/contexto/decisoes-e-pendencias.md`;
- `docs/contexto/estado-atual.md`;
- `docs/contexto/handoffs/README.md`;
- `docs/contexto/handoffs/arquiteto-documentacao.md`;
- `docs/instalacao/compilacao.md`;
- `docs/instalacao/instalacao-linux.md`;
- `docs/tecnico/testes.md`;
- `docs/usuario/manual-cli.md`.

O pacote `package-linux/README.md` e o arquivo `revisao-cli055.patch` permaneceram fora dos commits. O responsável confirmou que os documentos corrigidos pelo Arquiteto de Documentação correspondiam aos hashes da entrega revisada. O staging final continha nove documentos e `git diff --cached --check` não apresentou erros.

Uma divergência documental não crítica sobre a formulação da obrigação de preservação do aviso MIT da pugixml foi registrada como ressalva para avaliação posterior do Arquiteto de Documentação. Por orientação expressa do responsável, problemas documentais não críticos não deveriam interromper o ciclo de publicação; a competência para avaliar correções documentais permanece com o Arquiteto.

### 18.3. Push dos commits

O responsável executou `git push origin main`, e o GitHub confirmou:

```text
9027b8f..9ba8cf2  main -> main
```

Assim, os commits `4a3620d` e `9ba8cf2` foram publicados em `origin/main`.

A fotografia imediatamente anterior à criação da tag mostrou:

```text
## main...origin/main
?? package-linux/
?? revisao-cli055.patch
```

O último commit era `9ba8cf2`, igual em `HEAD`, `origin/main` e `origin/HEAD`. Os dois arquivos não rastreados permaneceram fora do versionamento.

### 18.4. Pacotes preparados e integridade

**Windows**

- Caminho: `build-cli\jack_compiler_cli.zip`
- Tamanho: 2.040.745 bytes
- SHA-256: `C3D57FBB033344314AA50CDBB8CA88ED680DD57B43F15296A19149E686C6B041`
- Entradas:
  - `jack_cli.exe`
  - `libgcc_s_seh-1.dll`
  - `libstdc++-6.dll`
  - `libwinpthread-1.dll`

Esse pacote é o mesmo asset Windows utilizado na Release CLI 0.5.

**Linux**

- Caminho: `build-linux-x86_64-ubuntu-24.04-release-CLI0.55\jack-cli-compiler-linux-x64.tar.gz`
- SHA-256: `59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`
- Tamanho posteriormente confirmado pelo GitHub: 448.757 bytes
- Entradas:
  - diretório `jack-cli-compiler-linux-x64/`;
  - executável `jack_cli`;
  - `docs/manual-cli.md`;
  - `licenses/LICENSE.pt-BR`;
  - `licenses/pugixml-LICENSE.md`;
  - `licenses/LICENSE`;
  - `README.txt`.

Os dois hashes locais foram recalculados pelo responsável imediatamente antes da publicação e coincidiram com os valores esperados. A listagem dos arquivos dos dois pacotes foi conferida. O GitKeeper não executou os binários nem realizou build ou testes.

### 18.5. Notas, tag e Release CLI 0.55

As notas da Release foram preparadas em:

`E:\Projetos\Compiladores\release-cli-0.55.md`

O arquivo foi inicialmente encontrado vazio. Após correção pelo responsável, apresentou 3.004 bytes e foi lido com `Get-Content -Encoding UTF8`, confirmando acentuação correta e conteúdo esperado.

A tag local foi criada e validada:

- Tag: `Versão_CLI_0.55`
- Tipo: `commit`
- Target: `9ba8cf2ed99a3bfec8636621fbc64d1a2861cf7b`
- Mensagem do commit: `docs: documentar homologação Linux da CLI 0.5`

O envio da tag foi confirmado pelo GitHub:

```text
[new tag] Versão_CLI_0.55 -> Versão_CLI_0.55
```

A GitHub Release foi criada com os dois assets, título `JackCompiler — CLI 0.55 para Windows e Linux`, usando as notas preparadas e marcada como Pre-release.

URL:

`https://github.com/slovich/JackCompiler/releases/tag/Vers%C3%A3o_CLI_0.55`

A consulta final `gh release view` confirmou:

- `tagName`: `Versão_CLI_0.55`;
- `name`: `JackCompiler — CLI 0.55 para Windows e Linux`;
- `isDraft`: `false`;
- `isPrerelease`: `true`;
- asset Linux `jack-cli-compiler-linux-x64.tar.gz`, tamanho 448.757 bytes, estado `uploaded`, digest `sha256:59592d702c5ae7e4d267e09d3a17661e74256a3a4bfb6120e967c780d6bf3777`;
- asset Windows `jack_compiler_cli.zip`, tamanho 2.040.745 bytes, estado `uploaded`, digest `sha256:c3d57fbb033344314aa50cdbb8ca88ed680dd57b43f15296a19149e686c6b041`.

Os digests remotos coincidiram com os hashes locais. A Release CLI 0.5 histórica não foi alterada.

### 18.6. Encerramento do ciclo

O ciclo de versionamento e publicação da CLI 0.55 foi concluído. A publicação é a primeira Release do projeto que reúne os pacotes Windows e Linux.

O resultado confirmado não deve ser confundido com homologação independente do binário pelo GitKeeper: hashes, estrutura dos pacotes, tag, Release e estado dos assets foram conferidos; build e testes foram realizados por agentes/responsáveis externos ao papel do GitKeeper.

------------------------------------------------------------------------

## 19. Abertura do novo ciclo de desenvolvimento e versionamento — 8/12/2026

### 19.1. Solicitação do responsável

Em 8/12/2026, o responsável informou que uma nova etapa de desenvolvimento foi concluída e solicitou iniciar a atualização do diretório GitHub, sem criar Release neste momento.

O fluxo planejado foi explicitado:

1. atualizar o handoff do GitKeeper antes de iniciar o envio ao GitHub;
2. conferir o estado do checkout e as alterações da nova etapa;
3. revisar e organizar o versionamento;
4. publicar os arquivos autorizados no GitHub;
5. o responsável baixará os arquivos publicados no ambiente Linux de desenvolvimento;
6. nesse ambiente serão gerados os binários Linux;
7. somente depois de disponíveis os binários Windows já preparados e os novos binários Linux será preparada uma nova Release.

O responsável declarou que toda a documentação desta nova etapa está atualizada e homologada pelo Arquiteto de Documentação.

### 19.2. Limites e estado desta transição

Esta seção registra a abertura do ciclo e o fluxo acordado, não uma fotografia Git da nova etapa.

Até o momento da atualização deste handoff:

- não foi recebida nem analisada uma fotografia atual do checkout referente à nova etapa;
- não foram identificados os arquivos alterados, novos ou removidos desta etapa;
- não foi revisado diff algum desta nova etapa;
- nenhum arquivo desta nova etapa foi staged ou commitado pelo GitKeeper;
- nenhum push relativo a esta nova etapa foi realizado;
- nenhuma tag ou Release nova foi criada ou autorizada.

O último estado Git comprovado no ciclo anterior é `main` sincronizada com `origin/main` no commit `9ba8cf2`, com a tag `Versão_CLI_0.55` e a Release correspondente publicadas. Esse estado é histórico e não deve ser presumido como fotografia atual do checkout após a nova etapa de desenvolvimento.

### 19.3. Procedimento para retomada

Na retomada, o GitKeeper deve solicitar e revisar primeiro uma fotografia atual do repositório, incluindo:

```powershell
Set-Location E:\Projetos\Compiladores\compilador
git status --short --branch
git branch --show-current
git rev-parse --abbrev-ref '@{u}'
git log -5 --oneline --decorate
git diff --stat
git diff --cached --stat
git diff --name-status
git diff --cached --name-status
```

Depois, deve solicitar os diffs pertinentes e conferir a separação entre arquivos de código, testes, documentação, licenças, configurações e artefatos locais.

A documentação declarada homologada pelo Arquiteto não precisa ser reaberta por problemas não críticos. Conforme orientação expressa do responsável, achados documentais não críticos devem ser registrados para encaminhamento posterior ao Arquiteto, sem interromper o fluxo de versionamento. Somente problemas críticos que comprometam integridade, rastreabilidade, conteúdo essencial ou publicação devem bloquear a etapa.

O GitKeeper deve continuar sem executar build ou testes, sem alterar código e sem assumir decisões técnicas. Deve organizar commits atômicos com mensagens Conventional Commits em português brasileiro, revisar o staging e solicitar autorização explícita para `add`, `commit` e `push`.

Não criar tag ou Release neste ciclo de atualização do diretório. A próxima Release somente será preparada após o responsável gerar e disponibilizar os binários Linux no ambiente de desenvolvimento e confirmar a disponibilidade dos binários Windows e Linux.

------------------------------------------------------------------------

## 20. Histórico deste handoff — complemento de 8/12/2026

- O documento-base recebido para esta atualização foi `gitkeeper(20261208-205216).md`, com 1.393 linhas e 58.849 bytes.
- As seções 1 a 17 foram preservadas.
- A seção 18 registra os commits, o push, os pacotes, a tag e a publicação da Release CLI 0.55.
- A seção 19 registra a abertura do novo ciclo, a sequência acordada e os limites ainda não verificados.
- A atualização deste handoff foi preparada como artefato separado. Não foi copiada para o checkout, staged, commitada ou publicada.
