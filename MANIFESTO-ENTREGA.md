# Manifesto de entrega — documentação JackCompiler / Assembler Hack

**Data de referência:** 08/12/2026  
**Base documental:** `JackCompiler_documentos_corrigidos.zip` (último pacote de correções documentais fornecido anteriormente).  
**Complemento de contexto:** árvore `compilador(1).zip`, coletada antes da limpeza comunicada pelo responsável, e handoffs atuais dos agentes.  
**Escopo:** consolidação documental após a homologação dos incrementos B e C do Assembler Hack.

## Arquivos incluídos

- `README.md` — SHA-256 `f5defadb6cd1ee917d89ba39d3ce70f385a9267bb40babc1db93af2b83815ed8`
- `docs/contexto/README.md` — SHA-256 `fb9a1f096bf8f3f45051b436299f6eb8cb9b778933c86f87ed413011ad8f5d5d`
- `docs/contexto/estado-atual.md` — SHA-256 `2077d5cc7f8399ab2dafbe93ab8b6f4d87205e4ef23ff69f7e746acd29b58498`
- `docs/contexto/decisoes-e-pendencias.md` — SHA-256 `354c963229eef0a1d87cfd1d8bad3e6b62320e3d365338f5e57d494dceed7041`
- `docs/contexto/handoffs/README.md` — SHA-256 `f2437af4233f9d2fe4b1f81d01f3cecded642110fb695c0708cd38f80615bfdc`
- `docs/contexto/handoffs/arquiteto-documentacao.md` — SHA-256 `71a43c7b8064a23218296efa99620f935ec4f152331f990b6196b5d1230289f8`
- `docs/contexto/handoffs/auditoria-documental.md` — SHA-256 `68273cdc5866c783a6229902bfb776dfe324b4d6d95fbbdf8d7514ec4979f49e`
- `docs/tecnico/arquitetura.md` — SHA-256 `7adb591aadc0fb7293d0d56a7f185488ca192fd9e616fb7160ef7981c980b4be`
- `docs/tecnico/testes.md` — SHA-256 `3d8f92cf3f4c75c6aec4c0aa98e569031a696211e04c04bb4486c4f8b02d560e`
- `docs/instalacao/compilacao.md` — SHA-256 `e8151be99916a08f40e9955f77746b3ed2d5dae8f7aa3b7d9146d600b1f2bdbb`
- `docs/instalacao/instalacao-linux.md` — SHA-256 `24ef5a3821065c109ad02d293b921cbe70e53b37ae51d8089cf6498ee97ecbfe`
- `docs/usuario/manual-cli.md` — SHA-256 `81fa8ef2e4e60c655c7d9816941cc3e453975aef9c39d4b1ed135d66dd6c81f1`
- `docs/assembler-cli.md` — SHA-256 `125ffb315d6ecadb056a659509ed52bd500b406aca9455d404f8353b432b3131`

## Regras de integridade e proveniência

- Foram alterados somente os documentos listados neste manifesto.
- Os únicos handoffs de agentes alterados são `docs/contexto/handoffs/arquiteto-documentacao.md` e `docs/contexto/handoffs/auditoria-documental.md`, ambos sob responsabilidade do Arquiteto de Documentação.
- Os handoffs do Analista, Desenvolvedor, Testador, GitKeeper, Revisor e UX Designer foram preservados byte a byte em relação à árvore de referência recebida.
- `docs/contexto/handoffs/README.md` foi atualizado apenas como índice/navegação, não como handoff de agente.
- A entrega não inclui código-fonte, builds, executáveis, artefatos de testes ou os documentos transitórios informados como removidos.
- A documentação registra os pareceres e testes conforme a proveniência dos handoffs; o Arquiteto não reexecutou build, CTest ou validação funcional.
- O responsável comunicou que a limpeza do diretório foi concluída; o checkout pós-limpeza não foi inspecionado pelo Arquiteto.
- O pacote é uma proposta de substituição/revisão documental. Não foi aplicado ao checkout e não houve operação Git, commit, push, tag, release ou publicação.

## Verificações automáticas desta entrega

- Todos os 13 arquivos listados existem e foram lidos em UTF-8.
- Links Markdown relativos dos arquivos incluídos apontam para destinos presentes na árvore de trabalho extraída.
- Blocos de código Markdown estão balanceados.
- Não foram encontrados espaços ou tabs finais nas linhas dos arquivos incluídos.
- Os arquivos foram compactados preservando seus caminhos relativos.
