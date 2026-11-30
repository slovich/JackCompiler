# Relatório de avaliação independente — JackCompiler
## VMTranslator — Parte 2 — Incremento 06: integração final da CLI

**Data:** 29/11/2026  
**Papel:** Testador independente  
**Parecer:** **APROVADO COM RESSALVAS**  
**Escopo:** snapshot do Incremento 06 identificado abaixo e cenários efetivamente avaliados.

---

## 1. Identificação e proveniência

| Item | Identificação |
|---|---|
| Pacote-fonte | `source(7)_incremento06_cli_integracao(2).zip` |
| SHA-256 | `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9` |
| Integridade | ZIP íntegro; 146 entradas |
| Especificação normativa | `JackCompiler_Incremento06_Especificacao_Operacional_Revisao_v1.2(2).md` |
| SHA-256 da especificação | `28154fd0febef1085ce81ab4c763803b07517871db37e13a7be87acaa5781715` |
| Build Windows recebido | `build-inc06-mingw1310(1).zip` |
| SHA-256 do build Windows | `ae024b8d222c9be6162e616a50235691af62d747e18afbdb77db692a43e68da6` |
| Referência Nand2Tetris | `nand2tetris(1).zip` |
| SHA-256 da referência | `296dcde294d7e3d45fba62f82835f2a31e0efcf7e11bd7b507fab16acbb6d409` |

A especificação v1.2 contém no seu texto uma indicação documental anterior de que aguardava aprovação. O responsável confirmou expressamente nesta conversa que a versão foi aprovada. Para esta avaliação, a v1.2 foi tratada como normativa, conforme essa confirmação posterior.

A aprovação normativa da especificação não equivale ao encerramento formal do incremento. Nenhum código de produção foi alterado pelo Testador e nenhuma operação Git foi realizada.

## 2. Ambientes e build independente

### Linux — execução do Testador

- GCC 14.2.0
- CMake 3.31.6
- `BUILD_GUI=OFF`
- `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`
- `BUILD_VMTRANSLATOR_TESTS=ON`

O snapshot foi configurado e compilado independentemente. O executável `jack_cli` e os alvos de teste necessários foram construídos com sucesso.

**CTest: 5/5 PASS**

1. `comparadorxml_regression_tests`
2. `vmtranslator_tests`
3. `vmtranslator_functional_tests`
4. `vmtranslator_cli_integration`
5. `assemblypublisher_tests`

`assemblypublisher_windows_tests` é condicional à plataforma Windows e não foi registrado nessa execução Linux.

### Windows — execução do responsável

O responsável executou CTest em `build-inc06-mingw1310`, no ambiente Windows PowerShell 5.1, e forneceu a transcrição integral:

**CTest: 6/6 PASS**

1. `comparadorxml_regression_tests` — PASS
2. `vmtranslator_tests` — PASS
3. `vmtranslator_functional_tests` — PASS
4. `vmtranslator_cli_integration` — PASS
5. `assemblypublisher_tests` — PASS
6. `assemblypublisher_windows_tests` — PASS

Tempo total informado: 7,86 s. Esta execução é evidência fornecida pelo responsável, não uma execução Windows realizada diretamente pelo Testador.

## 3. Matriz CLI-06-01 a CLI-06-17

Os cenários abaixo foram avaliados no snapshot identificado na seção 1. A classificação PASS indica evidência funcional suficiente no escopo descrito; observações de plataforma e proveniência são mantidas.

| ID | Cenário | Resultado | Evidência / observação |
|---|---|---|---|
| CLI-06-01 | Arquivo VM individual | **PASS** | Tradução individual pelo fluxo `--translate`, com publicação do `.asm` correspondente. |
| CLI-06-02 | `Sys.vm` individual | **PASS** | Arquivo individual não ativa Bootstrap; saída `Sys.asm`. |
| CLI-06-03 | Diretório com `Sys.vm` | **PASS** | Bootstrap automático habilitado; inicialização emitida uma única vez, incluindo SP=256 e chamada a `Sys.init`. |
| CLI-06-04 | Diretório sem `Sys.vm` | **PASS** | Tradução sem Bootstrap. |
| CLI-06-05 | `Sys.vm` somente em subdiretório | **PASS** | Busca não recursiva; presença em subdiretório não ativa Bootstrap. |
| CLI-06-06 | Unidade com múltiplos arquivos | **PASS** | Arquivos `.vm` de nível superior traduzidos conjuntamente, em ordem determinística. |
| CLI-06-07 | Pré-análise global | **PASS** | Referências cruzadas entre arquivos e chamadas externas permitidas verificadas. |
| CLI-06-08 | Definições conflitantes | **PASS** | Conflitos cross-file rejeitados antes da publicação; destino anterior preservado. |
| CLI-06-09 | Isolamento de `static` | **PASS** | Símbolos estáticos separados por nome-base dos arquivos. |
| CLI-06-10 | Erro em arquivo posterior | **PASS** | Erro tardio impede publicação parcial; destino anterior comparado byte a byte e preservado. |
| CLI-06-11 | Diretório sem arquivos VM | **PASS** | Diagnóstico e código 2; destino não criado nem alterado. |
| CLI-06-12 | Entrada inválida | **PASS** | Arquivo inexistente e extensão inválida rejeitados com código diferente de zero. |
| CLI-06-13 | Caminhos Unicode e espaços no Windows | **PASS** | Teste adicional concluído no Windows; detalhes na seção 4. |
| CLI-06-14 | Determinismo | **PASS** | Repetições da mesma unidade produziram Assembly idêntico; publicação repetida verificada. |
| CLI-06-15 | Falha de publicação | **PASS, com ressalva de plataforma** | Falha integrada à CLI reproduzida em Linux; destino anterior preservado e temporário ausente. Testes nativos do AssemblyPublisher passaram no Windows, mas a mesma falha integrada não foi reproduzida pela CLI Windows. |
| CLI-06-16 | Regressão de `--compile` e `--help` | **PASS** | `--compile` preservado e `--help` funcional. |
| CLI-06-17 | Suíte automatizada | **PASS** | Linux 5/5 pelo Testador e Windows 6/6 segundo transcrição do responsável. |

### Observações específicas sobre CLI-06-15

A falha integrada à CLI foi provocada em Linux por esgotamento dos nomes de backup disponíveis. A operação retornou código 5, preservou o destino anterior e não deixou temporário residual. Isso verificou o caminho integrado de erro de publicação, não apenas o teste isolado do `AssemblyPublisher`.

No Windows, `assemblypublisher_windows_tests` passou. A evidência Windows não demonstra que o mesmo cenário de falha integrada à CLI tenha sido reproduzido naquela plataforma. Por isso, o PASS fica limitado à evidência Linux integrada, complementada pelos testes nativos Windows do publicador.

## 4. CLI-06-13 — validação Windows de Unicode e espaços

O responsável executou o teste no Windows PowerShell 5.1 com:

- Executável: `C:\Teste JackCompiler\build-inc06-mingw1310\jack_cli.exe`
- Origem: `...\vmtranslator_cli_integration\ComSys`
- Entrada copiada: `Main.vm` e `Sys.vm`
- Diretório de destino: `C:\Teste JackCompiler\CLI06 Unicode ç - Teste\Entrada com espaços`

Comando executado:

```powershell
& $exe --translate $destino
```

Resultados observados:

- dois arquivos VM presentes no diretório de teste;
- tradução concluída;
- código de saída `0`;
- arquivo produzido em `...\Entrada com espaços\Entrada com espaços.asm`;
- tamanho do Assembly: 1.029 bytes.

**Conclusão:** caminhos contendo espaços e Unicode foram resolvidos e usados corretamente na leitura e publicação do Assembly.

**Observação de console:** a mensagem exibida pelo terminal apresentou caracteres acentuados corrompidos (`Tradu├º├úo`, `conclu├¡da`). Isso não afetou a operação nem a resolução do caminho. Não foi classificado como defeito funcional de tradução/publicação; permanece observação de codificação da saída do console.

## 5. Testes funcionais oficiais — Project 08

Os seis projetos oficiais foram traduzidos com o executável Linux construído a partir do snapshot do Incremento 06. Os Assembly resultantes foram executados em emulador Hack independente, e os resultados observados foram comparados com os arquivos `.cmp` oficiais incluídos no pacote Nand2Tetris.

O Hack CPU Emulator oficial com interface gráfica não estava disponível neste ambiente. A especificação permite alternativa tecnicamente equivalente que execute Assembly Hack e permita verificar resultados. O emulador utilizado foi independente, não o oficial. A execução funcional e a comparação com os `.cmp` foram realizadas; não se afirma que a interface gráfica oficial ou um interpretador integral dos comandos `.tst` tenha sido executado.

| Projeto | Entrada / invocação | Bootstrap esperado | Resultado |
|---|---|---:|---|
| ProgramFlow / BasicLoop | `BasicLoop.vm`, arquivo individual | Não | **PASS** |
| ProgramFlow / FibonacciSeries | `FibonacciSeries.vm`, arquivo individual | Não | **PASS** |
| FunctionCalls / SimpleFunction | `SimpleFunction.vm`, arquivo individual | Não | **PASS** |
| FunctionCalls / NestedCall | Diretório com `Sys.vm` | Sim | **PASS** |
| FunctionCalls / FibonacciElement | Diretório com `Main.vm` e `Sys.vm` | Sim | **PASS** |
| FunctionCalls / StaticsTest | Diretório com `Class1.vm`, `Class2.vm` e `Sys.vm` | Sim | **PASS** |

**Resultado Project 08: 6/6 PASS.**

NestedCall foi invocado como diretório e recebeu Bootstrap. Não foi aplicada exceção pelo nome do projeto. Isso segue a decisão normativa de manter a regra geral de ativação por `Sys.vm` no nível superior.

## 6. Regressão oficial — Project 07

Os cinco projetos oficiais da Parte 1 foram traduzidos pelo fluxo `--translate` do snapshot e executados no emulador Hack independente, com comparação aos resultados `.cmp` oficiais.

| Projeto | Resultado |
|---|---|
| SimpleAdd | **PASS** |
| StackTest | **PASS** |
| BasicTest | **PASS** |
| PointerTest | **PASS** |
| StaticTest | **PASS** |

**Resultado Project 07: 5/5 PASS.**

## 7. Inspeção de integração e regressões

A inspeção do snapshot confirmou que:

- o fluxo `--translate` encaminha a unidade completa a uma única chamada de `VMTranslator::translateUnit()`;
- arquivo individual forma unidade de um único arquivo e não ativa Bootstrap;
- diretório coleta arquivos `.vm` diretamente no nível superior, ordena deterministicamente e ativa Bootstrap somente com `Sys.vm` nesse nível;
- o `AssemblyPublisher` existente é reutilizado;
- `--compile` permanece no fluxo Jack → VM;
- o `--help` apresenta as opções CLI;
- a implementação não exige definição local para toda chamada externa;
- a unidade é pré-analisada antes da emissão/publicação, evitando saída parcial em caso de erro posterior.

O build Windows recebido continha executáveis de teste, mas sua presença não foi usada como prova de execução. A execução Windows foi considerada somente após o responsável fornecer a transcrição do CTest 6/6.

## 8. Ressalvas e limites do parecer

1. **Proveniência Windows:** CTest 6/6 e CLI-06-13 foram executados pelo responsável e registrados a partir das transcrições fornecidas. Não foram executados diretamente pelo Testador em Windows.
2. **CLI-06-15:** falha de publicação integrada à CLI reproduzida em Linux; no Windows há CTest 6/6, incluindo testes nativos do publicador, mas não reprodução do mesmo fault injection integrado pela CLI.
3. **Emulador:** Project 07 e Project 08 executados em emulador Hack independente, não no Hack CPU Emulator oficial. Os resultados foram comparados com os `.cmp` oficiais.
4. **Console Windows:** caracteres acentuados corrompidos na mensagem de sucesso; a leitura e publicação em caminho Unicode foram bem-sucedidas.
5. **Snapshot:** parecer restrito ao SHA-256 do pacote-fonte indicado. Não certifica alterações posteriores ou outras árvores de trabalho.
6. **Git:** nenhuma operação Git foi realizada ou verificada pelo Testador. Não há neste parecer confirmação de commit, tag, release ou push.

## 9. Parecer técnico

**APROVADO COM RESSALVAS**, para o snapshot `source(7)_incremento06_cli_integracao(2).zip`, SHA-256 `9a30a017041f1402d525671ad37b5e6d4fefb6864f438836a9d159eb732bfde9`, e para os cenários efetivamente examinados.

Fundamentação:

- build e CTest Linux 5/5 PASS;
- CTest Windows 6/6 PASS, conforme execução do responsável;
- matriz CLI-06-01 a CLI-06-17 aprovada, com a ressalva de plataforma explicitada para CLI-06-15;
- CLI-06-13 validado no Windows com caminho Unicode e espaços;
- Project 08 6/6 PASS;
- regressão Project 07 5/5 PASS;
- nenhuma regressão funcional atribuível ao Incremento 06 foi reproduzida nos cenários avaliados.

O parecer é favorável tecnicamente, mas não substitui a decisão formal do responsável. Conforme a especificação v1.2, o encerramento formal do Incremento 06 depende de decisão expressa do responsável após este parecer. Não há autorização implícita para operações Git ou para iniciar outro incremento.

---

**Fim do relatório.**
