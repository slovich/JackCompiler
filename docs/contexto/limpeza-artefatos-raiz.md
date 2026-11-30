# Revisão dos artefatos que estavam na raiz do projeto

**Inventário original:** `docs(1).zip`, recebido em 29/11/2026.
**Conferência documental posterior:** `docs(3).zip`, recebido em
29/11/2026.

## Instruções transitórias — remoção recomendada

| Arquivo identificado na raiz | Decisão | Fundamentação |
|---|---|---|
| `APLICACAO_VMTRANSLATOR_PARTE1.txt` | Remover | Instruções de aplicação e validação da Parte 1; etapa avaliada e consolidada nos handoffs. |
| `COMPLEMENTO_TESTES_PUB_01_14_README.txt` | Remover | Instruções de aplicação do complemento de testes PUB; conteúdo operacional superado após integração e avaliação. |
| `INCREMENTO_02_README.txt` | Remover | Instruções transitórias do Incremento 02; escopo e resultado registrados nos handoffs. |
| `INCREMENTO_03_README.txt` | Remover | Instruções transitórias do Incremento 03; escopo e resultado registrados nos handoffs e relatório independente. |
| `INCREMENTO_04_README.txt` | Remover | Instruções transitórias do Incremento 04; escopo, correção e reavaliação registrados nos handoffs e relatório independente. |
| `INCREMENTO_ETAPA1_README.txt` | Remover | Instruções transitórias do Incremento 01; conteúdo histórico consolidado no handoff do Desenvolvedor. |
| `INSTRUCOES_APLICACAO.txt` | Remover | Instruções de aplicação da correção Unicode; finalidade operacional encerrada após aplicação e validação registradas. |
| `README_CORRECAO_DEF_INC04_01.txt` | Remover | Instruções de aplicação da correção DEF-INC04-01; correção reavaliada e registrada no handoff e relatório do Incremento 04. |

A recomendação de remoção permanece válida. Entretanto, `docs(3).zip`
contém a árvore `docs/` e o `README.md` principal, não um inventário
completo dos demais arquivos da raiz. Portanto, este pacote não permite
confirmar se os oito arquivos acima já foram efetivamente removidos do
checkout.

## Relatórios independentes — preservação e localização observada

Os três relatórios abaixo, identificados inicialmente na raiz, estão
presentes no pacote documental recebido dentro de
`docs/contexto/handoffs/relatorios/`:

| Relatório | Localização no pacote recebido |
|---|---|
| `relatorio_avaliacao_independente_vmtranslator_incremento03_2026-11-29.md` | `docs/contexto/handoffs/relatorios/` |
| `relatorio_avaliacao_independente_vmtranslator_incremento04_2026-11-29.md` | `docs/contexto/handoffs/relatorios/` |
| `relatorio_avaliacao_independente_vmtranslator_incremento06_2026-11-29.md` | `docs/contexto/handoffs/relatorios/` |

Esses relatórios são evidências formais da avaliação independente, não
meros READMEs de aplicação. Sua preservação mantém disponíveis os
detalhes, a proveniência, os pareceres e as ressalvas. Os handoffs
resumem os resultados, mas não substituem os relatórios originais.

### Lacuna identificada — relatório do Incremento 05

O handoff do Testador também referencia
`relatorio_avaliacao_independente_vmtranslator_incremento05_bootstrap_2026-11-29.md`.
Esse arquivo não está presente na pasta `relatorios/` do pacote
`docs(3).zip`. Sua localização deve ser conferida com o Testador ou com
o responsável pela entrega. Não reconstruir nem substituir o relatório
por um resumo sem recuperar a fonte original.

## Preservar na raiz

- `README.md`: documento público principal do projeto. Deve permanecer
  na raiz; a versão recebida descreve a VMTranslator.

## Limite desta revisão

A classificação e a conferência de localização são documentais e
baseadas nos ZIPs recebidos. Elas não comprovam remoção de arquivos da
raiz, aplicação de alterações ao checkout, staging ou publicação Git.
O GitKeeper deve conferir o estado efetivo do repositório antes dos
commits.
