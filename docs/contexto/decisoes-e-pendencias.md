# Decisões, fatos e pendências

## Decisões e regras de coordenação

1. A documentação oficial existente será preservada em seus caminhos atuais.
2. `docs/contexto/` será uma estrutura complementar, não substitutiva.
3. O código e os testes atuais prevalecem sobre descrições documentais divergentes.
4. Não presumir implementação de análise semântica. A geração de código VM possui implementação e validação funcional registradas, conforme o encerramento da etapa VMCodeGenerator. Distinguir a existência dos componentes, sua integração e o alcance efetivamente validado.
5. Não alterar documentos oficiais sem apresentar diagnóstico e proposta.
6. Não realizar commits, tags ou releases sem autorização explícita.
7. Toda mudança proposta deve vir acompanhada de comandos PowerShell seguros para aplicação e validação.
8. Chats especialistas devem registrar evidências, arquivos afetados, verificações e pendências.
9. A frente UX Designer é responsável pelo estudo e pela especificação da experiência de uso da GUI, incluindo organização visual, navegação, fluxos de interação, estados visuais, feedback e responsividade. Suas propostas não constituem decisões aprovadas nem autorizam implementação. Após aprovação do responsável pelo projeto, as especificações são encaminhadas ao Analista para formalização dos requisitos e critérios de aceitação, antes de serem conduzidas às etapas de desenvolvimento.

## Fatos confirmados na auditoria inicial

- Branch `main`, commit `db2c2726526160a158a4a2579f9ebf74df7edefa`, sincronizada com `origin/main` na coleta.
- Working tree limpa na coleta.
- Sete documentos em `docs/`, mais README na raiz.
- CMake define `jack_core`, `jack_cli` e, com `BUILD_GUI=ON`, `compilador`.
- Qt está vinculado ao alvo GUI; CLI e core não recebem essa dependência no CMake examinado.
- `JACK_PROJECT_ROOT` é definido para `jack_cli` e usado pela opção 8.
- Não há configuração CTest no CMake examinado.
- O inventário de testes contém 8 arquivos válidos e 9 inválidos.
- Opção 8 executa testes classificados; opção 9 executa processamento em lote.
- A GUI executa lexer antes do parser e só chega ao parser se o lexer passar.
- A árvore sintática da GUI é construída a partir do XML sintático.
- O parser rejeita tokens extras após a classe.
- Expressões binárias são construídas com associatividade à esquerda, sem níveis de precedência separados na rotina examinada.

## Pendências documentais remanescentes da auditoria inicial

1. `docs/instalacao/compilacao.md`: revisar a tabela de diretórios, que aparenta duplicar `build`/`build/` e listar diretórios de build distintos; comparar com a árvore real antes de editar.
2. `docs/tecnico/linguagem-jack.md`: corrigir a formatação da tabela de operadores, preservando os dados e a terminologia.
3. `docs/usuario/manual-gui.md`: deixar explícito que a navegação/seleção do arquivo e o acionamento do botão de seleção/análise são etapas distintas; a análise é executada pelo slot `on_pushButton_selecionar_clicked()`.
4. `docs/usuario/manual-cli.md`: a distinção entre seleção individual, opção 8 e opção 9 foi preservada; a revisão de 28/11 acrescenta as opções 10/11 e a comparação XML.
5. `docs/tecnico/testes.md`: atualizado para distinguir os testes independentes não integrados ao CTest do alvo opcional `comparadorxml_regression_tests`, habilitado por `BUILD_XML_COMPARATOR_REGRESSION_TESTS`.
6. `docs/tecnico/arquitetura.md`: atualizado para incluir o Comparador XML, pugixml 1.16, o alvo `jack_pugixml`, a integração CLI e os testes opcionais.
7. `README.md`: atualizado com o Comparador XML e os resultados recentes. Continua pendente apenas decidir se a página pública deve mencionar a pasta interna `docs/contexto/`.

## Pendências de verificação herdadas da auditoria inicial

> Os itens abaixo foram registrados na auditoria de 20/11/2026 e não foram
> reavaliados como parte do encerramento do Comparador XML em 28/11/2026.
> Não devem ser confundidos com pendências de implementação dessa etapa.

- Confirmar o trecho final do fluxo GUI após a linha de sucesso sintático, especialmente a apresentação de falha sintática e mensagens finais.
- Confirmar a parte final do resumo apresentado pela opção 9, pois a extração fornecida terminou antes do fim do método.
- Se uma revisão técnica detalhada exigir, examinar o código integral e os testes correspondentes das afirmações sobre lexer, parser e regras da linguagem.
- Antes de cada trabalho especialista, atualizar branch, commit e working tree; o estado registrado aqui é uma fotografia de 20/11/2026, não uma garantia do estado futuro.
- Validar a estrutura atual de `docs/contexto/` no repositório: ela não apareceu na listagem enviada na última coleta, embora tenha sido informada anteriormente como criada.

## Não assumir

- Não afirmar que o projeto possui testes CTest.
- Não afirmar que a árvore GUI percorre diretamente a AST.
- Não tratar a opção 9 como a mesma rotina da opção 8.
- Não afirmar que o caminho padrão dos testes é relativo ao diretório corrente; é derivado de `JACK_PROJECT_ROOT`.
- Não afirmar que a análise semântica está implementada sem evidência específica.
- Não confundir a implementação e validação do VMWriter e VMCodeGenerator com prova de cobertura exaustiva da linguagem Jack.
- Não classificar as limitações reproduzidas com o compilador oficial ou as inconsistências do VM Emulator desktop como defeitos confirmados do JackCompiler.

### VMWriter — esclarecimento sobre comandos aritméticos/lógicos

**Decisão:** a implementação do VMWriter aceita os nove comandos
aritméticos/lógicos previstos na linguagem VM:

`add`, `sub`, `neg`, `eq`, `gt`, `lt`, `and`, `or` e `not`.

A conferência do documento acadêmico "Próxima Etapa — Geração
de Código VM", seção "Geração de código — Etapa 1: expressões
e comandos", esclareceu que o enunciado apresenta operadores
da linguagem Jack, não uma exigência de dez comandos VM.

Multiplicação e divisão devem ser traduzidas em chamadas ao
sistema operacional:

- `*` → `call Math.multiply 2`
- `/` → `call Math.divide 2`

Portanto, não há evidência de requisito para um décimo comando
aritmético/lógico no VMWriter.

**Validação:** 14/14 cenários aprovados.

**Pendência:** nenhuma relativa à quantidade de comandos
aritméticos/lógicos.

### VMCodeGenerator e integração CLI/VM — etapa encerrada

**Decisão:** considerar concluída a etapa de implementação e validação funcional do VMCodeGenerator, com aprovação restrita aos programas e cenários efetivamente testados.

Resultados registrados no parecer final do Testador:

- SymbolTable: 8/8 cenários aprovados.
- VMWriter: 14/14 cenários aprovados.
- Seis programas oficiais do Project 11 compilados com sucesso: Seven, ConvertToBin, Square, Average, Pong e ComplexArrays.
- Seis programas com funcionalidades principais validadas no escopo definido.
- Seis diretórios processados.
- Onze arquivos VM gerados.
- 2.396 linhas de código VM submetidas à inspeção textual.
- Integração CLI/VM validada nos cenários apresentados.

**Ressalvas preservadas:**

1. O redimensionamento do Square não funcionou e apresentou o mesmo comportamento com o compilador oficial no mesmo emulador. Não há evidência suficiente para atribuir a ocorrência ao JackCompiler.
2. O VM Emulator desktop apresentou inconsistências na interação por teclado, sem causa determinada.
3. A hipótese de perda de contexto de `pointer 0` em chamadas encadeadas permanece como registro histórico, sem defeito confirmado.

Os resultados do emulador online foram relatados pelo desenvolvedor e não reproduzidos pessoalmente pelo Testador nesta conversa.

**Limite da aprovação:** os resultados não representam prova exaustiva de correção para todas as construções da linguagem Jack, nem garantem ausência de regressões em programas não testados.

**Encaminhamento:** etapa encerrada. Não solicitar alterações especulativas no código com base nas ocorrências acima. Novas intervenções devem depender de evidências de defeito ou de novos requisitos.


## Etapa Comparador XML — encerramento técnico em 28/11/2026

**Estado:** implementação e avaliação funcional encerradas, conforme
handoffs atualizados do Desenvolvedor e do Testador.

### Decisões finais preservadas

1. O Comparador XML integra o `jack_core`, sem dependência de Qt e sem
   acesso próprio a arquivos ou terminal.
2. A implementação utiliza pugixml 1.16, encapsulada no alvo estático
   `jack_pugixml` e vinculada privadamente ao `jack_core`.
3. A CLI oferece comparação léxica na opção 10 e sintática na opção 11.
   Cada operação solicita diretamente o caminho do XML de referência e
   o caminho do XML gerado; os arquivos podem estar em diretórios
   diferentes.
4. A comparação considera estrutura, hierarquia, ordem dos elementos,
   atributos e conteúdo textual. A ordem textual dos atributos não é
   significativa. Somente whitespace estrutural entre elementos pode
   ser ignorado; o conteúdo textual terminal é preservado integralmente.
5. Comentários, declaração XML e instruções de processamento são
   desconsiderados. DTD efetivo é rejeitado; não há resolução de
   recursos externos.
6. Os exportadores sugerem nomes distintos: `_lexico.xml` e
   `_sintatico.xml`.
7. As propostas anteriores de comando não interativo `compare-xml`,
   comparação por diretórios, busca automática e processamento em lote
   foram substituídas pela interface interativa aprovada. Não devem ser
   reabertas como pendências sem novo requisito do responsável.
8. A opção CMake `BUILD_XML_COMPARATOR_REGRESSION_TESTS` permanece
   desativada por padrão e habilita quatro casos automatizados de
   regressão registrados no CTest.

### Evidências de encerramento

- DEF-XML-01 e DEF-XML-02 aprovados.
- Testes funcionais das opções 10 e 11 aprovados nos cenários
  documentados pelo Testador.
- Teste automatizado de regressão: CTest 1/1 aprovado, reunindo quatro
  casos de DTD.
- Distribuição Windows validada no ambiente independente Windows 11
  testado, sem Qt, CMake ou MinGW instalados, com `jack_cli.exe` e
  `libwinpthread-1.dll`.
- Regressão VM: seis projetos Project 11 compilados, 11/11 arquivos VM
  gerados e resultados funcionais positivos nos cenários observados.
- Ressalva de Square preservada: movimentação funcional, redimensionamento
  não funcional também com o compilador oficial no emulador comparado.
- W-13 aprovou a identificação de falha real de permissão de leitura do
  XML gerado; a condição equivalente no arquivo de referência não foi
  demonstrada.

### Pendência de integração e publicação

Não há pendência de código identificada para esta fase segundo o
parecer do Desenvolvedor. A etapa documental agora inclui atualizar
README, arquitetura, manual da CLI, testes e instruções de compilação,
além deste estado e registro de decisões.

O handoff do Desenvolvedor informa que não foram realizados commit,
tag, release ou push para a etapa. O GitKeeper deve confirmar a situação
real do checkout, revisar os diffs e o staging e organizar a publicação
em commits isolados. A conclusão técnica não deve ser confundida com
publicação no GitHub.


### Revisão documental de 28/11/2026

Foram atualizados nesta revisão:

- `README.md`;
- `docs/usuario/manual-cli.md`;
- `docs/tecnico/arquitetura.md`;
- `docs/tecnico/testes.md`;
- `docs/instalacao/compilacao.md`;
- `docs/contexto/estado-atual.md`;
- `docs/contexto/decisoes-e-pendencias.md`.

A revisão incorpora a conclusão do Comparador XML, os resultados de
avaliação independente, a regressão VM W-12, a validação de distribuição
Windows e o procedimento de runtime estático da CLI. Os documentos de
handoff do Desenvolvedor e do Testador fornecidos no pacote foram
preservados como registros de evidência, sem reescrita nesta atualização.

A documentação preparada não comprova commit, tag, release ou push.
Essas operações dependem da conferência do checkout e do procedimento
de autorização do GitKeeper.


## VMTranslator — estado consolidado em 29/11/2026

### Funcionalidade e fronteiras

1. O projeto dispõe de duas operações não interativas distintas:
   `--compile` (Jack → VM) e `--translate` (VM → Assembly Hack).
2. A VMTranslator aceita um arquivo `.vm` individual ou um diretório,
   processando somente os arquivos `.vm` diretamente contidos nele.
3. A tradução de diretório compõe uma unidade única, com ordenação
   determinística e pré-análise global antes da emissão.
4. Bootstrap é desativado para entrada por arquivo individual. Para
   entrada por diretório, é ativado somente pela presença de `Sys.vm`
   diretamente no nível superior.
5. A publicação do Assembly utiliza `AssemblyPublisher`. Não confundir
   os resultados de tradução VM → Assembly com a geração Jack → VM
   realizada por `VMCodeGenerator`.
6. A existência de componentes da VMTranslator não implica suporte a
   comandos além do escopo implementado nem validação exaustiva de todas
   as entradas possíveis.

### Encerramento formal do Incremento 06

**Estado:** FORMALMENTE ENCERRADO pelo responsável em 29/11/2026.

- Escopo: integração final da CLI, arquivo individual/diretório,
  composição da unidade, Bootstrap automático, pré-análise global e
  publicação.
- Snapshot: `source(7)_incremento06_cli_integracao(2).zip`.
- SHA-256: `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`.
- Parecer independente: **APROVADO COM RESSALVAS**.
- Build/CTest: Linux 5/5 pelo Testador; Windows 6/6 conforme execução
  fornecida pelo responsável.
- Project 07: 5/5; Project 08: 6/6, ambos executados em emulador Hack
  independente e comparados aos `.cmp` oficiais.
- CLI-06-15: falha de publicação integrada reproduzida em Linux; não
  reproduzida da mesma forma no Windows. Testes nativos do publicador
  passaram no CTest Windows.
- CTest Windows e teste de caminhos Unicode/espaços foram executados
  pelo responsável, não diretamente pelo Testador.

A decisão de encerramento não elimina as ressalvas, não amplia o
snapshot validado e não representa commit, tag, release ou push. Não há
registro de operações Git realizadas nesta fase.

### Pendências e encaminhamentos

- **Git:** GitKeeper deve conferir branch, HEAD, working tree, diff,
  staging e referências remotas no checkout vigente. Não presumir que
  o snapshot avaliado corresponde ao checkout atual.
- **Publicação:** nenhuma publicação decorre automaticamente do
  encerramento técnico; exige o fluxo normal de revisão e autorização.
- **Próxima fase:** não há autorização automática para iniciar novo
  incremento da VMTranslator. A definição de escopo e a autorização
  pertencem ao responsável pelo projeto.
- **Documentação:** README, arquitetura, manual CLI, testes e compilação
  devem descrever separadamente Jack → VM e VM → Assembly Hack.

### Organização dos artefatos da fase

Os arquivos `*_README.txt` e `INSTRUCOES_APLICACAO.txt` que ficaram na
raiz durante a implementação eram instruções transitórias de aplicação
de pacotes incrementais e correções. Com a implementação e as avaliações
registradas nos handoffs, sua utilidade operacional cessou. Eles podem
ser removidos da raiz, desde que a limpeza seja conferida pelo GitKeeper
e não se removam os relatórios independentes.

Os relatórios independentes dos Incrementos 03, 04 e 06 são registros
de avaliação. Devem ser preservados e organizados em
`docs/contexto/handoffs/relatorios/`, não descartados como instruções
temporárias. Os handoffs permanecem como índice e consolidação do
histórico.

## Correções posteriores — AssemblyPublisher e geração Assembly Hack (29/11/2026)

Esta frente é posterior e separada do encerramento formal do Incremento
06. O encerramento daquele incremento permanece válido para seu
snapshot; as correções aqui registradas não o reabrem nem ampliam seu
escopo.

### Decisões técnicas registradas

1. A publicação POSIX com garantia forte é restrita ao Linux. Em POSIX
   não Linux, a operação falha explicitamente com `ENOTSUP`; não há
   fallback baseado em operações que não preservem a garantia de não
   sobrescrita concorrente pretendida.
2. No Linux, a estratégia utiliza `renameat2(...,
   RENAME_NOREPLACE)` para movimentação do destino para backup,
   publicação do temporário e tentativa de restauração. Nomes de backup
   ocupados levam à tentativa de sufixos alternativos, sem sobrescrever
   o objeto existente.
3. O temporário é reservado por `open()` com `O_CREAT | O_EXCL`, e o
   descritor permanece aberto durante a escrita. O fluxo usa `write()`,
   trata `EINTR`, executa `fsync()` do arquivo e `close()`.
4. A estratégia pressupõe que o diretório de publicação seja confiável
   e controlado pelo usuário/processo. A janela após `close()` e antes
   da publicação ainda permite que um agente com permissão no diretório
   substitua o pathname temporário.
5. Não há `fsync()` explícito do diretório pai. Não prometer durabilidade
   da entrada do diretório após queda de energia.
6. As formas canônicas emitidas para `add`, `and` e `or` na v2.3 são,
   respectivamente, `M=D+M`, `M=D&M` e `M=D|M`.

### Histórico resumido e classificação

- A implementação POSIX original apresentava lacunas reais, não apenas
  interpretação incorreta da revisão. A avaliação da v1 ainda
  identificou `DEF-POSIX-01`, `DEF-POSIX-02` e `DEF-POSIX-03`.
- A v2 reformulou a estratégia Linux; a v2.1 corrigiu uma chave
  excedente em `cli/src/compilador_vm_cli.cpp` sem alterar essa
  estratégia.
- A v2.2 corrigiu a emissão de `add`; a v2.3 corrigiu também `and` e
  `or`. O código de produção do `AssemblyPublisher` permaneceu idêntico
  entre v2.2 e v2.3.
- O parecer independente da v2.3 é **INCONCLUSIVO para o pacote
  completo**, embora as correções Hack tenham sido confirmadas nos
  cenários avaliados. Não classificar as limitações residuais do
  diretório temporário, durabilidade do diretório e POSIX não Linux como
  novos defeitos sem evidência adicional.

### Pendências de validação

- Executar build e CTest Windows/MinGW em configuração limpa, com
  `BUILD_VMTRANSLATOR_TESTS=ON` e
  `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`.
- Confirmar com `ctest -N` o registro dos testes esperados, inclusive
  `assemblypublisher_windows_tests`, antes de executar CTest.
- Executar regressão dinâmica nativa Windows do `AssemblyPublisher`.
- Decidir, com o processo de validação independente, se a matriz
  dinâmica POSIX anterior pode ser vinculada à candidata v2.3 pela
  identidade dos arquivos de produção ou se deve ser repetida sobre a
  árvore v2.3.
- Não declarar homologação multiplataforma integral enquanto esses
  gates permanecerem pendentes.

### Identificação da candidata e controle de versão

- Pacote: `JackCompiler_AssemblyPublisher_v2.3_HackAssembly_logic_fix_candidate(1).zip`.
- SHA-256: `26b0b83a59d5e204e51da103efa916106d9b6a7f8f18c9450f629995c5694d7d`.
- Base declarada: `source(8).zip`, SHA-256
  `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9`.
- Não há commit, tag, release ou push confirmado para a candidata v2.3.
  A inclusão documental não constitui autorização para essas operações.


## Distribuição Linux da CLI 0.5 — decisões e pendências (05/12/2026)

### Decisões aprovadas

1. A primeira distribuição Linux da CLI será fornecida em arquivo
   `.tar.gz`, com o nome `jack-cli-compiler-linux-x64.tar.gz`.
2. Não será produzido pacote `.deb` nesta etapa.
3. A instalação local padrão será em `~/.local/`, sem exigir privilégios
   administrativos.
4. A instalação global opcional será em `/usr/local/` e exigirá
   privilégios administrativos.
5. Está prevista a criação de `Makefile` e script `makeinstall` com
   operações de instalação, remoção, ajuda e configuração de `PREFIX`;
   verificação de dependências e permissões; funcionamento offline; e
   remoção limitada aos arquivos do JackCompiler, sem alteração
   silenciosa de configurações do usuário.
6. O conteúdo final do pacote, os procedimentos e os mecanismos de
   instalação só serão documentados como disponíveis após implementação
   e validação.
7. Os arquivos `LICENSE` (GPL-3.0-or-later) e `LICENSE.pt-BR`
   (tradução não oficial e informativa) já estão presentes na raiz do
   projeto, conforme confirmação do responsável. O texto original em
   inglês é a referência dos termos da licença.
8. O aviso de licença MIT da pugixml 1.16, mantido junto à dependência
   em `third_party/pugixml/`, deve ser preservado quando essa dependência
   ou seus arquivos forem redistribuídos.
9. As atualizações documentais serão preparadas neste fluxo; staging,
   commits, tags, releases e envio ao GitHub são responsabilidade do
   agente GitKeeper.

### Homologação informada

A referência é o commit `23c14ddabaa35d5f1bcd5d05c92c583870867da0`,
Ubuntu Server 24.04.5 LTS, AMD64/x86-64, GCC/G++ 13.3.0 e CMake 3.28.3.

Com GUI desabilitada e `BUILD_XML_COMPARATOR_REGRESSION_TESTS` e
`BUILD_VMTRANSLATOR_TESTS` habilitadas, o responsável informou build
aprovado e CTest 5/5. As saídas `readelf --version-info` e `ldd` do
executável foram fornecidas e estão resumidas em
`docs/instalacao/instalacao-linux.md` e `docs/tecnico/testes.md`.

### Pendências antes de fechar a documentação de distribuição

> Registro de pendências na situação anterior ao empacotamento. A
> comunicação de encerramento de 06/12/2026 superou os itens relativos ao
> inventário, extração e execução do pacote; consultar a seção “Encerramento
> técnico da distribuição Linux CLI 0.5 (06/12/2026)” ao final deste arquivo.

- Confirmar inventário e estrutura interna do `.tar.gz` real.
- Testar extração limpa e execução independente de `jack_cli`.
- Implementar e testar `Makefile` e `makeinstall`.
- Validar instalação local, global, `PREFIX`, permissões e remoção segura.
- Os arquivos `LICENSE` (GPL-3.0-or-later) e `LICENSE.pt-BR`
  (tradução não oficial, informativa) já existem na raiz do projeto,
  conforme confirmação do responsável. Os arquivos recebidos para esta
  revisão foram conferidos e correspondem aos artefatos de licença
  anteriormente aprovados; não é necessário recriá-los nem copiá-los
  para o pacote de revisão documental.
- Antes da publicação, conferir no `.tar.gz` real a presença e a
  integridade do `LICENSE` e dos avisos de terceiros aplicáveis. A
  dependência pugixml 1.16 está em `third_party/pugixml/` e seu aviso de
  licença MIT deve ser preservado na distribuição pertinente.
- Solicitar ao GitKeeper confirmação de tag, release, assets e estado
  publicado no GitHub.

### Limites de compatibilidade

A homologação informada é restrita ao Ubuntu Server 24.04.5 LTS,
AMD64/x86-64. Os máximos de símbolos identificados são GLIBC 2.38,
GLIBCXX 3.4.32 e CXXABI 1.3.9. Esses valores não constituem, isoladamente,
uma matriz de distribuições suportadas.


## Encerramento técnico da distribuição Linux CLI 0.5 (06/12/2026)

Esta seção atualiza o registro de 05/12/2026. As pendências de inventário,
extração e execução independente do pacote, listadas antes da conclusão
do empacotamento, foram superadas conforme comunicação de encerramento
do responsável em 06/12/2026. O estado e a proveniência detalhados estão
registrados em `docs/contexto/estado-atual.md`.

### Decisões de escopo confirmadas

1. A distribuição técnica homologada é o arquivo
   `jack-cli-compiler-linux-x64.tar.gz`, destinado a Ubuntu Server
   24.04.5 LTS, AMD64/x86-64.
2. A distribuição atual será exclusivamente `.tar.gz`. Não serão
   produzidos `.deb`, `.rpm` ou pacotes específicos para Arch Linux nesta
   etapa. Essa exclusão é uma decisão de escopo, não uma pendência de
   homologação.
3. Não haverá homologação em outras distribuições Linux. Essa atividade
   foi expressamente excluída do escopo pelo responsável; não deve ser
   reaberta como pendência.
4. O instalador automatizado continua aprovado como trabalho futuro e
   separado da distribuição CLI 0.5. A implementação do `Makefile` e do
   script `makeinstall`, incluindo instalação/remoção, ajuda e `PREFIX`,
   não foi concluída nem validada nesta etapa.
5. Não será realizada investigação adicional sobre a relação entre a
   origem da CLI 0.5 e as correções posteriores da frente Assembly Hack /
   AssemblyPublisher. Essa verificação está fora do escopo por decisão
   expressa do responsável, não constituindo pendência.
6. A opção 8 continua utilizando `JACK_PROJECT_ROOT/tests/inputs` como
   caminho padrão. O pacote não inclui `tests/inputs`; fora da árvore
   original, o usuário deverá fornecer caminho absoluto externo contendo
   `validos/` e `invalidos/`.
7. A publicação oficial no GitHub é etapa posterior e distinta do
   encerramento técnico. Não registrar a GitHub Release como concluída.

### Encerramento técnico comunicado

O responsável comunicou build aprovado e CTest 5/5 no Ubuntu Server
24.04.5 LTS AMD64/x86-64, com GCC/G++ 13.3.0, CMake 3.28.3, GNU Make
4.3, configuração Release e GUI desabilitada. Os cinco testes e os
resultados de extração e execução independente do pacote estão
registrados em `docs/tecnico/testes.md` e
`docs/contexto/estado-atual.md`.

O pacote extraído contém o executável, `README.txt`, o manual CLI e os
três avisos de licença: GPL original, tradução informativa e aviso MIT
da pugixml. O responsável informou comparação SHA-256 dos arquivos antes
e depois da compactação, com valores coincidentes. Na comunicação inicial
de encerramento, os valores numéricos e o hash do `.tar.gz` não foram
incluídos; o hash do pacote foi fornecido posteriormente e está registrado
na atualização documental abaixo.

O Analista Técnico emitiu parecer **FAVORÁVEL AO ENCERRAMENTO DA ETAPA
TÉCNICA DE PREPARAÇÃO, COMPILAÇÃO, EMPACOTAMENTO E HOMOLOGAÇÃO LINUX DA
CLI 0.5**, conforme comunicado pelo responsável. O alcance da homologação
permanece restrito ao Ubuntu Server 24.04.5 LTS AMD64/x86-64.

### Histórico Git e próxima etapa

Segundo informação do responsável baseada no retorno do GitKeeper, os
commits documentais `fbbe0f34ebb65cabfb7bdbbccce8ac6e30d82db7` e
`9027b8f` foram enviados para `origin/main`. O push é registrado como
informação comunicada pelo GitKeeper, não como verificação independente
deste documento. A tag `Versão_CLI_0.5` não foi alterada; não foi criada
nova tag nem GitHub Release.

A próxima etapa é a preparação e publicação oficial da distribuição no
GitHub, sob condução do responsável e do GitKeeper. Permanecem para essa
etapa a conferência do asset binário e dos dados finais da Release; isso
não reabre nem invalida a homologação técnica já encerrada.


## Atualização — preparação da Release CLI 0.55 (07/12/2026)

Esta atualização distingue a origem técnica dos pacotes da identificação
da nova publicação agregadora. A distribuição Linux continua sendo a
CLI 0.5, compilada a partir da referência documentada e homologada no
Ubuntu Server 24.04.5 LTS AMD64/x86-64. A Release **CLI 0.55** reúne os
pacotes Windows e Linux: o pacote Windows já publicado na CLI 0.5 e o
pacote Linux CLI 0.5 descrito nesta documentação. A numeração 0.55
identifica a nova Release agregadora; não altera retroativamente a origem
ou o resultado da homologação Linux.

O SHA-256 do arquivo `jack-cli-compiler-linux-x64.tar.gz`, informado
posteriormente pelo responsável, é:

`59592D702C5AE7E4D267E09D3A17661E74256A3A4BFB6120E967C780D6BF3777`

Esse valor é registrado como informação fornecida pelo responsável.
Antes da publicação, o GitKeeper deve calcular o SHA-256 do arquivo real
que será anexado e confirmar a correspondência. O hash informado não
substitui essa conferência do asset.

A distribuição Linux preserva os avisos de licença da pugixml 1.16,
compilada estaticamente e vinculada ao `jack_core`. O pacote inclui
`licenses/pugixml-LICENSE.md`, que deve acompanhar a distribuição binária
com o aviso de copyright e o texto da licença MIT.

A próxima etapa passa a ser a preparação e publicação da Release CLI
0.55, agregando os assets Windows e Linux. O GitKeeper deverá confirmar
a identidade e a disponibilidade do pacote Windows já publicado na CLI
0.5, conferir o pacote Linux e seus hashes, verificar a tag de destino e
preparar os metadados da Release. Não presumir nome de tag, hash do
pacote Windows ou publicação da CLI 0.55 sem evidência. A publicação
continua condicionada à autorização explícita do responsável.


## Atualização — Assembler Hack homologado e preparação documental (08/12/2026)

Esta seção atualiza as fotografias e pendências anteriores. As avaliações
v2.2/v2.3 do `AssemblyPublisher` permanecem como histórico; suas pendências
não devem ser reapresentadas como se ainda fossem o estado mais recente após
a avaliação do Incremento C. O estado consolidado mais recente está nos
handoffs dos agentes, especialmente `handoffs/analista.md` seção 21.

### Decisões e requisitos consolidados

1. O Assembler Hack integra o JackCompiler existente, sem repositório ou
   executável independente.
2. A funcionalidade está integrada ao `jack_core` e ao `jack_cli`, em C++17,
   sem dependência de Qt.
3. O comando é `jack_cli --assemble caminho/Programa.asm`; recebe somente um
   arquivo `.asm` e gera o `.hack` correspondente no mesmo diretório e com o
   mesmo nome-base. Não há diretórios, lote ou recursividade.
4. `--compile`, `--translate`, `--help` e o menu interativo permanecem
   operações independentes.
5. A montagem é realizada antes da publicação do destino. O Assembler pode
   emitir conteúdo parcial ao `ostream` em caso de erro tardio; a camada de
   integração/publicação é responsável por impedir a publicação parcial.
6. O resultado é publicado com o mecanismo `AssemblyPublisher`; o Assembler
   usa o sufixo de backup `.bak.assembler`, enquanto o fluxo VMTranslator
   preserva `.bak.vmtranslator`.
7. As decisões P-01 a P-07 aprovadas para a tabela de símbolos permanecem:
   gramática ASCII Hack convencional; identificadores case-sensitive;
   rejeição de labels duplicados e colisões com símbolos predefinidos;
   label final permitido; referências limitadas a endereços 0–32767;
   variáveis automáticas alocadas na RAM 16–16383; primeiro erro interrompe
   o processamento com diagnóstico de linha física; tabela de símbolos
   independente da linguagem Jack; equivalências `DM`/`MD` e `ADM`/`AMD`.
8. Não ampliar a CLI para diretórios, múltiplos arquivos ou lote sem nova
   decisão expressa do responsável.

### Estado de homologação

| Incremento | Parecer independente | Homologação do responsável |
|---|---|---|
| A — parser/codificação sem símbolos | INCONCLUSIVO para homologação integral | Sem homologação isolada; base incorporada a B/C |
| B — tabela de símbolos e duas passagens | APROVADO no snapshot corrigido | HOMOLOGADO em 08/12/2026 |
| C — integração CLI e publicação | APROVADO, COM OBSERVAÇÃO RESIDUAL DOCUMENTADA | HOMOLOGADO em 08/12/2026, com aceitação expressa de `OBS-C-002-TOCTOU` |

Snapshots de referência:

- B: SHA-256 `378a7215ec55ad3e6653804f438a3f32dd9237561d02e9da03e3f9839f92d33d`.
- C: SHA-256 `f7fbfbeb1cf53d5f811a5311c37245356a193b3b59668838963d8287bc67baad`.

A primeira avaliação B foi reprovada por `DEF-B-001` (remoção indevida de
whitespace interno em identificadores). A correção foi submetida à
reavaliação independente e o defeito não foi reproduzido no snapshot
corrigido. O registro da reprovação original permanece histórico e não deve
ser confundido com a aprovação do snapshot corrigido.

### Observação residual aceita

`OBS-C-002-TOCTOU` descreve uma janela potencial entre a reserva/abertura do
temporário e a publicação no Publisher Windows. Os testes do Publisher
passaram, mas não houve teste de estresse que demonstre ausência absoluta
dessa janela. O responsável aceitou expressamente a observação para a
homologação de C. Não declarar que foi corrigida, eliminada ou considerada
inexistente. A documentação de uso e de arquitetura deve manter a ressalva
clara, sem transformar a aceitação em certificação de segurança absoluta.

`OBS-C-001` (argumentos excedentes em `--help`) e
`OBS-C-002-UNICODE` (caminhos/conteúdo Unicode em `--compile` no Windows)
foram corrigidos e aprovados na reavaliação. `OBS-C-003` foi classificado
como problema do script auxiliar de avaliação, não defeito do produto.

### Limitações de evidência que permanecem

- CPU Emulator oficial e scripts `.tst`/`.cmp`: não executados nas avaliações
  independentes A/B/C aqui consolidadas.
- Referência oficial `Pong.hack`: não disponível para comparação.
- Evidência específica de execução dos aliases `DM` e `ADM`: não localizada
  no handoff do Testador; confirmar pontualmente com o Testador se o
  responsável estabelecer isso como condição para o release.
- GUI Qt: fora do escopo das avaliações do Assembler.
- Falhas físicas reais de disco/flush/fsync/close e estresse concorrente
  TOCTOU: não executados.
- Cobertura exaustiva de todas as combinações `comp`, `dest`, `jump` e da
  gramática: não demonstrada.
- O ZIP corrigido do Incremento C não continha todos os fixtures
  `nand2tetris` necessários a `assembler_tests`; o Testador os complementou
  somente na cópia isolada Linux.

Essas limitações não invalidam automaticamente as homologações de B/C e
não autorizam reabrir os incrementos sem nova evidência e decisão do
responsável.

### Pendências para a próxima etapa

1. **Encerramento técnico formal:** o Analista recomenda declarar encerrada
   a frente de desenvolvimento do Assembler. Registrar a decisão explícita
   do responsável, mantendo a ressalva TOCTOU e as limitações aceitas.
2. **Fixtures do Assembler:** `tests/assembler_tests.cpp` referencia arquivos
   em `nand2tetris/projects/...`, enquanto `nand2tetris/` consta no
   `.gitignore`. O GitKeeper e o responsável devem decidir como garantir
   esses arquivos em clone limpo e em pacote de testes, sem presumir que
   estejam versionados.
3. **Confirmação `DM`/`ADM`:** solicitar ao Testador apenas a localização de
   evidência já produzida, se o responsável exigir essa confirmação; não
   repetir toda a avaliação por padrão.
4. **Documentação:** revisar e aprovar o pacote documental consolidado;
   conferir os links e a consistência com o checkout efetivo antes de sua
   integração pelo GitKeeper.
5. **Primeiro release oficial:** depois da aprovação documental, o GitKeeper
   deverá conferir checkout, branch, commits, staging, tags, assets e hashes.
   Commit, tag, release, push e publicação dependem de autorização explícita.

### Limpeza documental e operacional

O responsável comunicou que os artefatos transitórios apontados na análise
foram removidos, incluindo `JackCompiler_IncrementoC_Windows/`, os relatórios
intermediários v2.2/v2.3, o patch `revisao-cli055.patch`, o rascunho
`package-linux/`, o inventário `limpeza-artefatos-raiz.md` e demais itens
indicados. Esta confirmação é registrada como relato do responsável, não
como inspeção direta do checkout pelo Arquiteto.

A seção anterior de preparação da Release CLI 0.55 é histórica. Não deve ser
tratada como estado atual de publicação nem como substituta do planejamento
do primeiro release oficial pós-Assembler. A existência de tag ou release
CLI 0.55 deve ser confirmada pelo GitKeeper antes de ser mencionada como
publicada.


## Atualização — Release CLI 0.55 e distribuição Linux pós-Assembler (08/12/2026)

> Esta atualização posterior prevalece sobre registros anteriores que tratavam a publicação da CLI 0.55 ou o primeiro release como pendentes. A CLI 0.55 está publicada; a nova distribuição Linux pós-Assembler ainda não foi publicada.

### Fatos e decisões confirmados pelos handoffs atualizados

1. A Release **JackCompiler — CLI 0.55 para Windows e Linux** foi publicada
   como *pre-release*, sob a tag `Versão_CLI_0.55`, apontando para o commit
   `9ba8cf2ed99a3bfec8636621fbc64d1a2861cf7b`. URL:
   https://github.com/slovich/JackCompiler/releases/tag/Vers%C3%A3o_CLI_0.55.
2. A CLI 0.55 agrega os assets da distribuição CLI 0.5, anterior à integração
   do Assembler. Não a descrever como release pós-Assembler.
3. Assets confirmados pelo GitKeeper:
   - Windows `jack_compiler_cli.zip`, 2.040.745 bytes, SHA-256
     `c3d57fbb033344314aa50cdbb8ca88ed680dd57b43f15296a19149e686c6b041`;
   - Linux `jack-cli-compiler-linux-x64.tar.gz`, 448.757 bytes, SHA-256
     `59592d702c5ae7e4d267e09d3a17661e74256a3a4bfb6120e967c780d6bf3777`.
   O GitKeeper registra coincidência entre hashes locais e digests remotos.
4. O Desenvolvedor preparou posteriormente um novo TAR.GZ Linux x86-64 com
   `--assemble`, após build Release e CTest local 8/8 no Ubuntu Server
   24.04.5 LTS. O arquivo `jack-cli-compiler-linux-x64-atualizado.tar.gz`
   tem SHA-256 `f854e797837342987f4a0d87b6f2b10a7610ea3fa8704126aad5d93f8124420b`.
5. O novo pacote inclui `jack_cli`, `README.txt`, `docs/manual-cli.md`,
   `docs/assembler-cli.md` e licenças. Após extração limpa, foram verificados
   `--help` e o menu interativo; não houve novo teste funcional com arquivo
   de entrada no executável extraído.
6. O novo pacote não foi publicado em GitHub Release. O Desenvolvedor informa
   que não houve commit, push, tag ou Release nessa preparação.
7. O CTest 8/8 da nova build dependeu da transferência local de três fixtures
   Nand2Tetris (`MaxL.asm`, `RectL.asm`, `PongL.asm`) ausentes do checkout
   porque `nand2tetris/` é ignorado pelo Git. Eles não foram incluídos no
   pacote distribuído.

### Pendências e cuidados de rastreabilidade

- Solicitar ao GitKeeper uma fotografia atual do checkout principal antes de
  qualquer operação Git: `status`, branch, upstream, `HEAD`, diffs staged e
  unstaged, arquivos não rastreados e referências remotas.
- Preservar a distinção entre o commit `9ba8cf2` (última fotografia Git
  comprovada pelo GitKeeper no ciclo da CLI 0.55) e o commit
  `3e69cd25045feff4ab4c7e582b23590d67f6bf0b` (commit remoto informado pelo
  Desenvolvedor após atualizar a cópia Linux). Os registros não bastam para
  declarar qual deles representa o estado atual do checkout principal.
- A cópia do TAR.GZ para o Windows foi confirmada, mas não há confirmação de
  novo cálculo SHA-256 no Windows.
- A preparação de uma próxima Release depende da decisão do responsável e
  da confirmação dos binários Windows e Linux correspondentes. O GitKeeper
  registra que nenhuma nova tag/Release foi autorizada na abertura do ciclo.
- Não inferir que a GUI Qt, CPU Emulator oficial, scripts `.tst`/`.cmp`,
  falhas físicas de armazenamento ou estresse específico TOCTOU foram
  validados pela nova preparação Linux.
- A observação residual `OBS-C-002-TOCTOU` permanece aceita pelo responsável
  para homologação do Incremento C, mas não foi corrigida nem eliminada.
