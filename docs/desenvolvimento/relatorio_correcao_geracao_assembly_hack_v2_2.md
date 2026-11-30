# Relatório técnico — Correção da geração de Assembly Hack (v2.2)

**Projeto:** JackCompiler  
**Frente:** correção funcional identificada durante a avaliação da AssemblyPublisher v2.1  
**Versão entregue:** v2.2 — candidato à avaliação independente  
**Data:** 29/11/2026

## 1. Resumo

Foi corrigida a geração da operação VM `add`, que emitia a computação `M=M+D`. A implementação agora emite `M=D+M`, forma aceita pelo assembler Hack indicado no encaminhamento. A sequência de manipulação da pilha e a semântica da soma foram preservadas.

A suíte de regressão foi corrigida e ampliada. Os testes anteriores continham uma expectativa explícita por `M=M+D`, e o emulador funcional interno aceitava essa forma; ambos os pontos foram ajustados para não mascarar a falha.

**Estado da entrega:** implementação e validação Linux executadas. A entrega permanece candidata, não homologada integralmente, porque a validação Windows/MinGW, a aceitação no CPU Emulator oficial e a execução dos cinco programas oficiais Project 07 não foram realizadas neste ambiente.

## 2. Identificação e rastreabilidade

| Artefato | SHA-256 |
|---|---|
| Base de referência `source(8).zip` | `e05c2570ae475274a0f1d6cbd8d65953574e65a15cd8f2ceba8afadacf3251e9` |
| Pacote de entrada v2.1 | `f322bbce961d240c591d7569508d67bf7068e51727c2cc3663c57d8cb105a5f9` |
| Pacote desta entrega v2.2 | `d46616fc0b1c1d7c5b16a6caf2fc3c57f500583c092d05de59dd2f7cbe8336a9` |

A integridade dos dois ZIPs de entrada foi verificada (`ZipFile.testzip()` sem erro). O hash da base `source(8).zip` coincide com o hash informado no histórico do projeto.

A v2.2 deriva do pacote v2.1, preservando as alterações de AssemblyPublisher. A comparação de diretórios identificou cinco arquivos de código/teste modificados; este relatório é o sexto arquivo incluído na entrega.

## 3. Investigação e causa raiz

### 3.1. Causa raiz confirmada

A expressão inválida era construída diretamente em:

`core/src/vmtranslator/assemblycodewriter.cpp`

No método `AssemblyCodeWriter::writeArithmetic`, o caso `ArithmeticOperation::Add` emitia:

```asm
@SP
AM=M-1
D=M
A=A-1
M=M+D
```

A forma final `M=M+D` não é aceita pelo assembler indicado na evidência. A forma correta é `M=D+M`.

### 3.2. Fator que permitiu a regressão

O teste `translatorArithmeticAndMemory()` em `tests/vmtranslator_tests.cpp` verificava positivamente a presença de `M=M+D`. Portanto, a suíte tratava a saída defeituosa como comportamento esperado.

Além disso, `tests/vmtranslator_functional_tests.py` aceitava `M+D` em sua tabela interna de computações, permitindo que a validação funcional interna não detectasse a divergência de sintaxe.

### 3.3. Escopo da causa

A inspeção de `writeArithmetic` confirmou que o defeito direto estava no caso `Add`. Os casos `Sub`, `Neg`, `And`, `Or`, `Not`, `Eq`, `Gt` e `Lt` não precisaram de alteração de produção. As expressões `M=M-D`, `M=M&D` e `M=M|D` foram preservadas conforme a orientação explícita do encaminhamento.

Não foi identificada necessidade de alterar o AssemblyPublisher, a CLI ou a GUI para corrigir a causa raiz.

## 4. Arquivos alterados

| Arquivo | Alteração |
|---|---|
| `core/src/vmtranslator/assemblycodewriter.cpp` | `add` passa a emitir `M=D+M`; comentário explica a forma exigida |
| `tests/vmtranslator_tests.cpp` | Atualiza expectativa de `add`; acrescenta verificações para `sub`, `neg`, `eq`, `gt`, `lt`, `and`, `or` e `not`; rejeita `M=M+D` |
| `tests/vmtranslator_cli_integration.cmake` | Integração exige `M=D+M` e falha se encontrar `M=M+D` |
| `tests/vmtranslator_functional_driver.cpp` | Acrescenta cenário funcional que exercita as operações aritméticas/lógicas |
| `tests/vmtranslator_functional_tests.py` | Valida a gramática de todas as C-instructions durante a montagem interna; remove `M+D` da tabela e preserva as formas `M&D` e `M|D` explicitamente requeridas no encaminhamento |
| `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_2.md` | Este relatório |

## 5. Testes e evidências Linux

### 5.1. Ambiente

- Linux x86_64, kernel `6.18.57`.
- GCC/G++ `14.2.0` (Debian).
- CMake `3.31.6`.
- Python `3.13.5`.

### 5.2. Build e CTest

Comandos executados:

```bash
cmake -S . -B build-v22-linux \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build-v22-linux -j2
ctest --test-dir build-v22-linux -N
ctest --test-dir build-v22-linux --output-on-failure
```

Resultado: build completo PASS; cinco testes registrados; **CTest 5/5 PASS**:

- `comparadorxml_regression_tests`
- `vmtranslator_tests`
- `vmtranslator_functional_tests`
- `vmtranslator_cli_integration`
- `assemblypublisher_tests`

O novo cenário `ARITH-CANONICAL` executa `add`, `sub`, `neg`, `eq`, `gt`, `lt`, `and`, `or` e `not`, verifica o resultado final da pilha e valida a sintaxe de todas as C-instructions geradas no cenário. Resultado: PASS.

### 5.3. Teste operacional da CLI

A CLI Linux traduziu um arquivo VM mínimo contendo as nove operações acima. Um verificador independente do teste CTest examinou 81 C-instructions no Assembly produzido, validando campos `dest`, `comp` e `jump` contra a tabela usada no teste. Resultado: PASS; a linha emitida para `add` foi `M=D+M`, e `M+D` não apareceu.

Esse verificador é um teste local de gramática; não é o assembler oficial do Nand2Tetris.

### 5.4. Regressão do AssemblyPublisher POSIX

O código do AssemblyPublisher não foi modificado nesta frente. Ainda assim, os harnesses POSIX de fault injection fornecidos com a avaliação independente v2.1 foram recompilados contra o `assemblypublisher.cpp` presente no pacote de trabalho v2.2. Resultados observados:

- Falha na primeira movimentação (`EACCES`): falha segura; original preservado.
- Falha na publicação (`ENOSPC`): falha segura; original preservado.
- Falha na publicação e no rollback: diagnóstico informa destino, backup e temporário; artefatos recuperáveis preservados.
- Colisão de nome de backup e colisão adicional `.1`: arquivos concorrentes preservados; nome alternativo utilizado.
- Concorrência pela criação do destino: um processo publicou; o outro recebeu colisão; origem perdedora permaneceu.
- Concorrente cria destino durante substituição: não houve sobrescrita do arquivo concorrente; backup e temporário preservados.
- `ENOSYS`, `EOPNOTSUPP` e `EINVAL` em `renameat2`: falha segura sem fallback.
- `write()` com `EIO`, `fsync()` com `EIO` e `close()` com `EIO`: CLI retornou código 5, não publicou Assembly e removeu temporário.
- `write()` com `EINTR`: repetição da escrita e publicação concluída.

Estes são testes executados pelo Desenvolvedor nesta cópia v2.2, reutilizando os harnesses fornecidos pelo Testador; não constituem uma nova avaliação independente.

## 6. Validações pendentes

| Validação | Estado nesta entrega |
|---|---|
| Build Linux | PASS — Desenvolvedor |
| CTest Linux | PASS — 5/5 |
| Teste funcional das operações aritméticas/lógicas | PASS — emulador interno com validação de sintaxe |
| Regressão POSIX de concorrência/publicação/rollback/falhas | PASS nos cenários listados — harnesses reutilizados |
| Build Windows/MinGW | NÃO EXECUTADO nesta sessão |
| CTest Windows, incluindo `assemblypublisher_windows_tests` | NÃO EXECUTADO nesta sessão |
| Tradução operacional dos cinco Project 07 no Windows | NÃO EXECUTADA nesta sessão |
| Aceitação dos cinco `.asm` pelo CPU Emulator/assembler oficial | NÃO EXECUTADA nesta sessão |
| Execução dos `.tst` oficiais e comparação com `.cmp` | NÃO EXECUTADA nesta sessão |

Os arquivos `SimpleAdd.vm`, `StackTest.vm`, `BasicTest.vm`, `PointerTest.vm`, `StaticTest.vm`, seus `.tst` e `.cmp` não estão incluídos em `source(8).zip` nem no pacote v2.1 disponibilizado para esta atividade. Por isso, não foi possível repetir esses casos sem receber os artefatos originais. Nenhum programa de Project 07 foi reconstruído ou substituído por um exemplo inventado.

O ambiente atual não dispõe da toolchain Windows/MinGW nem do CPU Emulator oficial. Resultados Windows reportados anteriormente para v2.1 não foram promovidos como resultados da v2.2.

## 7. Riscos e limitações

1. A aceitação da forma `M=D+M` está alinhada à mensagem explícita do assembler oficial fornecida no relatório do Testador; a execução efetiva no CPU Emulator oficial ainda precisa ser repetida para v2.2.
2. A gramática interna do emulador de testes foi restringida para impedir `M+D`, mas não substitui o assembler oficial.
3. A cobertura dos programas Project 07 depende do fornecimento dos arquivos originais `.vm`, `.tst` e `.cmp` ou de sua disponibilização no ambiente Windows de validação.
4. A compatibilidade Windows da alteração de `jack_core` é esperada por se tratar de alteração de string C++ portátil, mas ainda não foi demonstrada por build MinGW desta versão.
5. As ressalvas já documentadas para AssemblyPublisher v2.1 permanecem aplicáveis, pois sua implementação não foi alterada.

## 8. Conclusão do Desenvolvedor

A causa raiz foi localizada no `AssemblyCodeWriter`, corrigida na origem e coberta por testes de regressão. A validação Linux e a regressão POSIX executadas nesta sessão foram favoráveis.

A entrega v2.2 deve seguir para avaliação independente como **candidata com validação parcial**. Não declaro a atividade integralmente concluída segundo os critérios do encaminhamento: permanecem pendentes o build/CTest Windows, a aceitação dos cinco Assembly no assembler oficial e a validação funcional oficial dos Project 07.

Nenhuma operação Git (commit, tag, release ou push) foi realizada.
