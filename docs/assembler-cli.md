# Montador Hack pela CLI

## Uso

```text
jack_cli --assemble <arquivo.asm>
```

O comando recebe exatamente um arquivo `.asm` e produz um arquivo `.hack`
com o mesmo nome-base, no mesmo diretório da entrada. O processamento não é
recursivo e não aceita diretórios ou múltiplos arquivos na mesma execução.

Exemplo:

```text
jack_cli --assemble caminho/Programa.asm
```

Saída:

```text
caminho/Programa.hack
```

## Publicação do resultado

A CLI lê a entrada e executa o Assembler em memória. O arquivo final só é
publicado depois que a montagem termina sem erros. A gravação é preparada em
um temporário exclusivo no diretório de destino e a substituição do resultado
anterior ocorre somente após a preparação bem-sucedida.

Se a montagem ou a gravação falhar, a CLI não publica uma saída parcial. Se já
houver um `.hack`, o mecanismo de publicação procura preservar o conteúdo
anterior. Em situações excepcionais nas quais a restauração também falhe, a
mensagem de erro informa os caminhos dos arquivos que devem ser preservados.

Quando um `.hack` existente é substituído, o mecanismo usa o sufixo de backup
`.bak.assembler`. O backup é removido após publicação bem-sucedida; se a
remoção falhar, a CLI informa o caminho remanescente.

## Diagnósticos e códigos de saída

| Código | Significado |
|---:|---|
| `0` | Montagem e publicação concluídas. |
| `2` | Argumentos inválidos, entrada inexistente ou entrada que não é um arquivo `.asm`. |
| `3` | Falha na leitura da entrada. |
| `4` | Erro de sintaxe, símbolo ou codificação detectado pelo Assembler. |
| `5` | Falha na preparação ou publicação do arquivo `.hack`. |

Os diagnósticos de montagem incluem a localização de linha e coluna quando
fornecida pelo Assembler.

## Ajuda

A sintaxe também é apresentada por:

```text
jack_cli --help
```

O comando `--compile`, o comando `--translate` e o menu interativo permanecem
fluxos independentes.

## Limite de segurança aceito na homologação

A homologação do Incremento C aceitou expressamente a observação residual
`OBS-C-002-TOCTOU` no Publisher Windows. Os testes específicos do Publisher
passaram nos cenários executados, mas não houve estresse concorrente que
demonstre ausência absoluta da janela potencial entre a reserva/abertura do
temporário e sua publicação. A estratégia pressupõe um diretório de destino
confiável e controlado pelo usuário ou processo. A aceitação dessa observação
não significa que ela tenha sido corrigida ou eliminada.

A homologação não incluiu GUI Qt, CPU Emulator oficial, scripts `.tst`/`.cmp`
ou falhas físicas reais de armazenamento. A avaliação independente do
Incremento C está detalhada em `docs/tecnico/testes.md`.
