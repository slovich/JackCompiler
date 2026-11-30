# Relatório técnico — Correção das computações lógicas Hack (v2.3)

**Projeto:** JackCompiler  
**Frente:** correção complementar da geração de Assembly Hack identificada na avaliação independente v2.2  
**Versão entregue:** v2.3 — candidata à avaliação independente  
**Data:** 29/11/2026

## 1. Resumo

A avaliação independente da v2.2 identificou duas computações não canônicas na saída Assembly do VMTranslator: `M=M&D` e `M=M|D`, observadas no `StackTest`. A tabela de computações Hack adotada pelo assembler de referência define `D&M` e `D|M` como mnemônicos válidos para operações envolvendo `M`; a ordem inversa não deve ser tratada como equivalente textual pelo tradutor.

A v2.3 corrige exclusivamente a emissão dessas operações:

- VM `and`: `M=D&M`;
- VM `or`: `M=D|M`.

A correção `add` introduzida na v2.2 (`M=D+M`) foi preservada sem alteração. O AssemblyPublisher também permaneceu inalterado.

**Estado:** correção aplicada; build Linux e CTest 5/5 PASS. A versão permanece candidata, pois a montagem/execução oficial e a validação independente ainda não foram realizadas nesta etapa.

## 2. Origem e escopo

O relatório independente da v2.2 registrou as instruções `M=M&D` e `M=M|D` no Assembly traduzido para `StackTest`. O Testador não dispunha do assembler/CPU Emulator oficial e, corretamente, não declarou essas instruções rejeitadas por execução. A divergência foi então confrontada com a tabela canônica `comp` da ISA Hack: as formas válidas correspondentes são `D&M` e `D|M`.

O escopo desta correção é deliberadamente restrito a `ArithmeticOperation::And` e `ArithmeticOperation::Or`, mais as respectivas expectativas e validadores de teste. Não houve alteração no algoritmo de manipulação da pilha, na semântica VM, no `add`, no AssemblyPublisher, na CLI ou na GUI.

## 3. Arquivos modificados

| Arquivo | Alteração |
|---|---|
| `core/src/vmtranslator/assemblycodewriter.cpp` | `and` passa a emitir `M=D&M`; `or` passa a emitir `M=D|M` |
| `tests/vmtranslator_tests.cpp` | Exige as duas formas canônicas e rejeita explicitamente `M=M&D` e `M=M|D` |
| `tests/vmtranslator_functional_tests.py` | Restringe a gramática e o avaliador funcional às formas canônicas `D&M` e `D|M`; remove as formas invertidas da tabela aceita |
| `tests/vmtranslator_cli_integration.cmake` | Cenário de integração passa a traduzir `add`, `and` e `or`; exige as formas canônicas e rejeita as formas não canônicas |
| `docs/desenvolvimento/relatorio_correcao_geracao_assembly_hack_v2_3.md` | Este relatório |

Nenhum outro arquivo de produção foi alterado. A implementação de `AssemblyPublisher` é idêntica à da v2.2.

## 4. Validação executada pelo Desenvolvedor — Linux

### 4.1. Ambiente

- Linux x86_64;
- GCC/G++ 14.2.0 (Debian);
- CMake 3.31.6;
- Python 3.13.5.

### 4.2. Build e CTest

Para validar o próprio pacote de entrega, o ZIP v2.3 foi extraído em diretório temporário e configurado em uma árvore de build nova (`build-clean`), com `BUILD_GUI=OFF`, `BUILD_VMTRANSLATOR_TESTS=ON` e `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`. Foram executados:

```bash
cmake -S . -B build-clean \
  -DBUILD_GUI=OFF \
  -DBUILD_VMTRANSLATOR_TESTS=ON \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON
cmake --build build-clean -j2
ctest --test-dir build-clean --output-on-failure
```

A configuração e o build limpos do pacote extraído terminaram com sucesso. Resultado CTest: **100% tests passed, 0 tests failed out of 5**:

- `comparadorxml_regression_tests` — PASS;
- `vmtranslator_tests` — PASS;
- `vmtranslator_functional_tests` — PASS;
- `vmtranslator_cli_integration` — PASS;
- `assemblypublisher_tests` — PASS.

Tempo total informado pelo CTest na árvore limpa: 0,78 segundo.

### 4.3. Cobertura da correção

- O teste unitário verifica a presença de `M=D&M` e `M=D|M`, bem como a ausência de `M=M&D` e `M=M|D`.
- O emulador funcional interno deixou de aceitar `M&D` e `M|D` como mnemônicos `comp` válidos, de modo que não possa mascarar novamente a divergência textual.
- A integração da CLI gera Assembly a partir de uma entrada VM com `add`, `and` e `or` e inspeciona as formas emitidas.
- O cenário funcional aritmético/lógico já existente continuou passando com as operações exercitadas.

Esses testes comprovam o comportamento da implementação e do validador interno. Não equivalem à execução do assembler ou CPU Emulator oficial.

## 5. Rastreabilidade e preservação

A entrega foi construída sobre o pacote candidato v2.2 recebido nesta conversa:

- Pacote v2.2: `JackCompiler_AssemblyPublisher_v2.2_HackAssembly_fix_candidate.zip`;
- SHA-256 v2.2: `d46616fc0b1c1d7c5b16a6caf2fc3c57f500583c092d05de59dd2f7cbe8336a9`.

Foram preservados os arquivos e alterações anteriores. As únicas diferenças de código/teste em relação à v2.2 são os quatro arquivos listados na seção 3; o novo relatório é adicionado como documentação da v2.3. A correção `add` e o código do AssemblyPublisher não foram modificados.

O SHA-256 do pacote v2.3 deve ser obtido após o empacotamento e consta no handoff atualizado.

## 6. Validações pendentes

| Validação | Estado v2.3 |
|---|---|
| Build Linux | PASS — Desenvolvedor |
| CTest Linux | PASS — 5/5 — Desenvolvedor |
| Testes unitários e funcionais internos de `and`/`or` | PASS — Desenvolvedor |
| Integração CLI com `add`, `and`, `or` | PASS — Desenvolvedor |
| Build Windows/MinGW | NÃO EXECUTADO nesta sessão |
| CTest Windows/MinGW | NÃO EXECUTADO nesta sessão |
| Montagem pelo assembler oficial Nand2Tetris | NÃO EXECUTADA nesta sessão |
| CPU Emulator oficial e scripts `.tst`/`.cmp` do Project 07 | NÃO EXECUTADOS nesta sessão |
| Avaliação independente da v2.3 | PENDENTE |

Não se declara aceitação oficial das instruções nem homologação integral dos programas Project 07 com base somente nos testes internos.

## 7. Conclusão do Desenvolvedor

As duas divergências de sintaxe identificadas na avaliação v2.2 foram corrigidas na origem. A suíte interna foi ajustada para exigir as formas canônicas e não aceitar as formas invertidas. O build Linux e os cinco testes CTest passaram após a alteração.

A v2.3 é entregue como **candidata à avaliação independente**, mantendo pendentes as validações oficiais e multiplataforma. Nenhuma operação Git (commit, tag, release ou push) foi realizada.
