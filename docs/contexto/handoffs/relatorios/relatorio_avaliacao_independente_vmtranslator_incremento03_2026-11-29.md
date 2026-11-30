# Relatório de Avaliação Independente
## JACK Compiler — VMTranslator Parte 2, Incremento 03
### Declaração de funções e inicialização de variáveis locais

**Data da avaliação:** 29/11/2026  
**Papel:** Testador Independente  
**Parecer:** **APROVADO COM RESSALVAS**

---

## 1. Identificação e integridade

Pacote avaliado: `JackCompiler_VMTranslator_Parte2_Incremento03_Functions(1).zip`

SHA-256 calculado:
`84b573bc04ffa33c509b64977c6907a74935a85c6b081b1e6f4c707c4dbae51f`

O hash confere exatamente com o informado na solicitação. O ZIP contém os seis arquivos previstos, sem arquivos adicionais:

- `core/include/jack/vmtranslator/assemblycodewriter.h`
- `core/src/vmtranslator/assemblycodewriter.cpp`
- `core/src/vmtranslator/vmtranslator.cpp`
- `tests/vmtranslator_tests.cpp`
- `docs/contexto/handoffs/desenvolvedor.md`
- `INCREMENTO_03_README.txt`

O pacote é incremental e não contém a árvore completa. Para avaliação integrada, foi usado como base o checkout completo recebido na avaliação do Incremento 02, cujo ZIP tem SHA-256:

`2749245657434f02534d9e57417642ddf38157e55bfe985292125e7ddeb2fe0f`

Os cinco arquivos sobrepostos que já existiam no checkout foram comparados byte a byte com o pacote Incremento 03; todos coincidiram com a versão entregue. O README é o único arquivo novo. A aplicação foi feita somente em cópia temporária de avaliação. Nenhum arquivo original foi alterado e nenhuma operação Git foi realizada.

## 2. Ambiente e metodologia

- Sistema de avaliação: Linux.
- Compilador: GNU C++ 14.2.0.
- Sistema de build: CMake.
- Configuração: `BUILD_GUI=OFF`, `BUILD_XML_COMPARATOR_REGRESSION_TESTS=ON`, `BUILD_VMTRANSLATOR_TESTS=ON`.
- Fontes: checkout completo do Incremento 02, sobreposto com os arquivos exatos do pacote Incremento 03.
- Revisão estática dos arquivos entregues e das dependências relevantes.
- Build e CTest independentes.
- Harness independente adicional, compilado contra `libjack_core.a`.
- Simulação independente da sequência Assembly de inicialização, usando um interpretador Hack mínimo fora da suíte do Desenvolvedor.

Não houve alteração de código de produção.

## 3. Revisão estática

### 3.1. Parser e limite de `nVars`

O Parser usa `std::from_chars` em base decimal, exige consumo integral do token e rejeita valores acima de 32767. A validação é aplicada ao comando `function` e também a `call`, que continua reconhecido pelo Parser, mas fora do escopo de emissão.

O Writer contém validação defensiva adicional para `localCount > 32767`, antes de emitir a declaração.

A revisão e os testes confirmaram:
- `0` aceito;
- `1` aceito;
- `3` aceito;
- `32767` aceito;
- `32768` rejeitado;
- negativo rejeitado;
- conteúdo não numérico rejeitado;
- argumento ausente rejeitado;
- argumentos excedentes rejeitados;
- símbolos de função no namespace interno e na convenção `$ret.N` rejeitados pelo Parser.

Não foi observada conversão permissiva ou overflow nos casos avaliados.

### 3.2. Símbolo e contexto de função

`writeFunction()` emite o nome original da função, sem prefixo `GLOBAL` e sem qualificação adicional, e chama `beginFunction()` para atualizar o contexto antes dos comandos subsequentes.

`beginFile()` reinicia o contexto para `GLOBAL`. A qualificação de labels continua centralizada em `qualifyFlowLabel()`, compartilhada entre pré-análise e Writer.

O contador de labels auxiliares de inicialização é reiniciado em `beginTranslation()` e incrementado para cada função com locais, evitando repetição desses símbolos dentro da unidade. O contador não é reiniciado por `beginFile()`, preservando unicidade entre arquivos da mesma unidade.

### 3.3. Inicialização de variáveis locais

A sequência emitida para `nVars > 0`:
1. carrega `nVars` em `D`;
2. copia a quantidade para `R13`;
3. testa o contador;
4. escreve zero no endereço apontado por `SP`;
5. incrementa `SP`;
6. decrementa `R13`;
7. repete até o contador chegar a zero.

Os labels auxiliares usam o namespace reservado `__JACKCOMPILER_INTERNAL$LOCAL_INIT_*`. O Parser rejeita símbolos de usuário nesse namespace, e a validação do nome-base de `static` também impede seu uso como prefixo de símbolos estáticos.

Para `nVars=0`, a saída é apenas a declaração da função; não há laço, escrita de memória ou alteração de `SP`.

A rotina utiliza `R13` como scratch, conforme a estratégia documentada. Para contagem positiva, `R13` termina em zero. `R14`, `R15`, o segmento `temp` (R5–R12), a memória anterior ao SP e a posição imediatamente posterior aos locais permanecem preservados nos cenários simulados.

## 4. Pré-análise global e colisões

A pré-análise percorre todos os comandos já parseados antes de iniciar a emissão. Reinicia `currentFunction` para `GLOBAL` em cada arquivo e atualiza o contexto ao encontrar cada `function`.

Foram confirmados os seguintes mecanismos:
- registro do símbolo original de cada função;
- detecção de duplicidade de função no mesmo arquivo ou em arquivos diferentes;
- registro de labels pelo símbolo qualificado;
- detecção de colisão entre função e label qualificado;
- registro de referências `static` e detecção de colisão com funções/labels;
- preservação da distinção entre labels homônimos em funções diferentes;
- validação de referências de fluxo contra declarações de label;
- rejeição de `call` e `return` antes da emissão;
- parsing integral dos arquivos antes da pré-análise;
- emissão somente após parsing e pré-análise bem-sucedidos.

As regras de qualificação são compartilhadas com `qualifyFlowLabel()`, em `translationsymbols.h`; não foi encontrada uma segunda fórmula de qualificação na emissão.

## 5. Build e CTest independentes

Comandos executados:

```bash
cmake -S . -B build-tester \
  -DBUILD_GUI=OFF \
  -DBUILD_XML_COMPARATOR_REGRESSION_TESTS=ON \
  -DBUILD_VMTRANSLATOR_TESTS=ON

cmake --build build-tester --target \
  jack_cli vmtranslator_tests assemblypublisher_tests \
  comparadorxml_regression_tests -j2

ctest --test-dir build-tester --output-on-failure
```

Resultados:
- configuração CMake: sucesso;
- `jack_cli`: compilado;
- `vmtranslator_tests`: compilado;
- `assemblypublisher_tests`: compilado;
- `comparadorxml_regression_tests`: compilado;
- CTest: **4/4 PASS**, zero falhas.

Casos CTest:
1. `comparadorxml_regression_tests`
2. `vmtranslator_tests`
3. `vmtranslator_cli_integration`
4. `assemblypublisher_tests`

## 6. Testes independentes adicionais

Foi criado e compilado um harness independente, fora da árvore de produção, para testar o Parser e `translateUnit()`.

Resultados: **todos os cenários executados passaram**.

Cobertura adicional:
- aceitação de `function F 0` e `function F 32767`;
- rejeição de `32768`, `-1`, token não numérico, argumento ausente e argumento extra;
- rejeição de nomes no namespace interno e na convenção de retorno;
- declaração de funções consecutivas;
- nome original das funções no Assembly;
- qualificação de labels em funções distintas com o mesmo nome local;
- resolução de `goto` no contexto da função corrente;
- função declarada em arquivo posterior;
- duplicidade de função;
- colisão entre símbolo `static` e função;
- colisão entre função e label global qualificado;
- duplicidade tardia em arquivo posterior, com localização correta;
- ausência de saída parcial em erros de pré-análise;
- rejeição de `call` fora do escopo.

### Simulação Hack independente

A sequência Assembly produzida pelo Writer foi executada em um simulador Hack mínimo independente para `nVars=0`, `1` e `3`.

| Locais | SP inicial | SP final | Slots inicializados | Preservação verificada |
|---:|---:|---:|---|---|
| 0 | 256 | 256 | nenhum | posição inicial, R13 e memória preservados |
| 1 | 256 | 257 | RAM[256] = 0 | RAM[255], RAM[257], R5–R12, R14–R15 |
| 3 | 256 | 259 | RAM[256..258] = 0 | RAM[255], RAM[259], R5–R12, R14–R15 |

Todos os três cenários passaram. A simulação confirma a equivalência funcional do laço para esses valores, mas não representa execução de um programa completo no Hack CPU Emulator.

O valor 32767 foi validado por parsing e emissão, não por simulação integral. Isso é coerente com a especificação: o limite define o maior valor aceito, não garante disponibilidade de RAM para todos os locais.

## 7. Regressões

A suíte CTest e a revisão dos caminhos integrados não revelaram regressão nos componentes cobertos:
- VMTranslator Parte 1 e Incrementos 01/02, cobertos pela suíte `vmtranslator_tests`;
- Comparador XML, coberto por `comparadorxml_regression_tests`;
- integração CLI existente, coberta por `vmtranslator_cli_integration`;
- AssemblyPublisher, coberto por `assemblypublisher_tests`.

O fluxo Jack → VM não foi modificado pelo pacote e a integração CLI existente passou. Não foi repetida nesta avaliação uma execução completa dos seis projetos oficiais Project 11; portanto, não declaro nova validação ponta a ponta desses projetos nesta etapa.

## 8. Evidências fornecidas pelo responsável

A solicitação registra que, após aplicar o pacote no Windows, o responsável obteve:
- configuração CMake concluída;
- build dos alvos `jack_cli`, `vmtranslator_tests`, `assemblypublisher_tests` e `comparadorxml_regression_tests`;
- CTest **5/5 PASS**, incluindo `assemblypublisher_windows_tests`;
- tempo total informado de 4,88 segundos.

Esses resultados são registrados como evidência fornecida pelo responsável. O Testador não executou essa build no Windows.

## 9. Defeitos encontrados

**Nenhum defeito confirmado** nos critérios e cenários avaliados.

Não foi aberta ocorrência de defeito.

## 10. Ressalvas, limitações e itens não testados

1. A validação independente de build/CTest foi Linux. Os resultados Windows são evidência fornecida pelo responsável, não execução independente do Testador.
2. Não foi executado um programa completo no Hack CPU Emulator. A rotina de inicialização foi simulada independentemente para 0, 1 e 3 locais.
3. `32767` foi aceito pelo Parser, Writer e `translateUnit()`, mas não foi simulado como alocação integral de RAM; isso não é exigido pelo contrato.
4. Não foi repetida a execução ponta a ponta dos seis projetos Project 11 nesta etapa.
5. `call`, `return` e bootstrap permanecem fora do escopo. Sua ausência não constitui defeito deste incremento.
6. A integração definitiva da CLI com `translateUnit()` e a tradução de diretórios como funcionalidade nova permanecem fora do escopo.
7. O relatório foi avaliado contra a solicitação de avaliação, o README e o handoff da entrega, preservando os contratos de nomenclatura anteriormente aprovados. Não foi fornecido um arquivo normativo separado da especificação operacional do Incremento 03 nesta entrega; se houver uma revisão normativa posterior não incluída nesses materiais, ela deverá ser confrontada antes de ampliar o alcance deste parecer.

## 11. Parecer final

**APROVADO COM RESSALVAS.**

A implementação do Incremento 03 atende aos requisitos funcionais examinados para `function f nVars`, declaração de símbolos, atualização de contexto, inicialização de variáveis locais, limites numéricos e pré-análise global. A build independente foi concluída, CTest passou 4/4, o harness adicional passou e a simulação Hack independente passou para 0, 1 e 3 locais.

As ressalvas são de cobertura e ambiente, não defeitos confirmados. O parecer limita-se ao Incremento 03 e às evidências listadas. Não aprova `call`, `return`, bootstrap, CLI integrada ou a Parte 2 completa.

## 12. Recomendação de continuidade

O Incremento 03 pode ser considerado tecnicamente apto ao encerramento, sujeito à apreciação do responsável e à permanência explícita das ressalvas acima.

A aprovação deste incremento não autoriza automaticamente o Incremento 04. A decisão e a autorização da próxima etapa pertencem exclusivamente ao responsável pelo projeto.

Nenhum arquivo de produção foi alterado. Nenhuma operação Git foi realizada.
