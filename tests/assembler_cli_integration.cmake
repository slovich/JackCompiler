if(NOT DEFINED CLI OR NOT DEFINED WORK_DIR)
    message(FATAL_ERROR "CLI e WORK_DIR devem ser informados")
endif()

file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}/diretorio com espaços")
set(INPUT "${WORK_DIR}/diretorio com espaços/Programa.asm")
set(OUTPUT "${WORK_DIR}/diretorio com espaços/Programa.hack")

file(WRITE "${INPUT}" "@2\nD=A\n@3\nD=D+A\n")
execute_process(COMMAND "${CLI}" --assemble "${INPUT}"
    RESULT_VARIABLE RESULT OUTPUT_VARIABLE STDOUT ERROR_VARIABLE STDERR)
if(NOT RESULT EQUAL 0)
    message(FATAL_ERROR "Montagem válida falhou (${RESULT}): ${STDOUT}${STDERR}")
endif()
if(NOT EXISTS "${OUTPUT}")
    message(FATAL_ERROR "Arquivo .hack não foi criado")
endif()
file(READ "${OUTPUT}" MACHINE_CODE)
execute_process(COMMAND "${CLI}" --help
    RESULT_VARIABLE HELP_RESULT OUTPUT_VARIABLE HELP_TEXT ERROR_VARIABLE HELP_ERROR)
if(NOT HELP_RESULT EQUAL 0 OR NOT HELP_TEXT MATCHES "--assemble")
    message(FATAL_ERROR "Ajuda não documenta --assemble: ${HELP_TEXT}${HELP_ERROR}")
endif()

# Uma montagem válida também substitui o destino anterior integralmente.
file(WRITE "${INPUT}" "@7\nD=A\n")
execute_process(COMMAND "${CLI}" --assemble "${INPUT}"
    RESULT_VARIABLE OVERWRITE_RESULT OUTPUT_VARIABLE OVERWRITE_OUT ERROR_VARIABLE OVERWRITE_ERR)
if(NOT OVERWRITE_RESULT EQUAL 0)
    message(FATAL_ERROR "Substituição válida falhou: ${OVERWRITE_OUT}${OVERWRITE_ERR}")
endif()
file(READ "${OUTPUT}" OVERWRITTEN)
if(NOT OVERWRITTEN STREQUAL "0000000000000111\n1110110000010000\n")
    message(FATAL_ERROR "Substituição não publicou o conteúdo integral esperado")
endif()
file(WRITE "${INPUT}" "@2\nD=A\n@3\nD=D+A\n")
execute_process(COMMAND "${CLI}" --assemble "${INPUT}"
    RESULT_VARIABLE RESTORE_RESULT OUTPUT_VARIABLE RESTORE_OUT ERROR_VARIABLE RESTORE_ERR)
if(NOT RESTORE_RESULT EQUAL 0)
    message(FATAL_ERROR "Montagem subsequente falhou: ${RESTORE_OUT}${RESTORE_ERR}")
endif()
file(READ "${OUTPUT}" MACHINE_CODE)
set(EXPECTED "0000000000000010\n1110110000010000\n0000000000000011\n1110000010010000\n")
if(NOT MACHINE_CODE STREQUAL EXPECTED)
    message(FATAL_ERROR "Conteúdo .hack inesperado: [${MACHINE_CODE}]")
endif()

# Falha de montagem não pode substituir um resultado anterior.
file(WRITE "${OUTPUT}" "conteudo-anterior\n")
file(WRITE "${INPUT}" "@SYMBOL WITH SPACE\n")
execute_process(COMMAND "${CLI}" --assemble "${INPUT}"
    RESULT_VARIABLE RESULT OUTPUT_VARIABLE STDOUT ERROR_VARIABLE STDERR)
if(RESULT EQUAL 0)
    message(FATAL_ERROR "Entrada inválida foi aceita")
endif()
if(NOT STDERR MATCHES ":1:1:")
    message(FATAL_ERROR "Diagnóstico do Assembler não informou linha/coluna: ${STDERR}")
endif()
file(READ "${OUTPUT}" PRESERVED)
if(NOT PRESERVED STREQUAL "conteudo-anterior\n")
    message(FATAL_ERROR "Falha de montagem alterou o .hack anterior")
endif()

# Sem destino anterior, falha não pode deixar saída parcial.
file(REMOVE "${OUTPUT}")
execute_process(COMMAND "${CLI}" --assemble "${INPUT}"
    RESULT_VARIABLE RESULT OUTPUT_VARIABLE STDOUT ERROR_VARIABLE STDERR)
if(RESULT EQUAL 0 OR EXISTS "${OUTPUT}")
    message(FATAL_ERROR "Falha de montagem publicou arquivo .hack parcial")
endif()

# Argumentos inválidos e extensão incorreta.
execute_process(COMMAND "${CLI}" --assemble
    RESULT_VARIABLE RESULT OUTPUT_VARIABLE STDOUT ERROR_VARIABLE STDERR)
if(RESULT EQUAL 0)
    message(FATAL_ERROR "Comando sem caminho deveria falhar")
endif()
file(WRITE "${WORK_DIR}/Programa.txt" "@0\n")
execute_process(COMMAND "${CLI}" --assemble "${WORK_DIR}/Programa.txt"
    RESULT_VARIABLE RESULT OUTPUT_VARIABLE STDOUT ERROR_VARIABLE STDERR)
if(RESULT EQUAL 0)
    message(FATAL_ERROR "Extensão diferente de .asm deveria falhar")
endif()

# Arquivo de entrada inexistente.
execute_process(COMMAND "${CLI}" --assemble "${WORK_DIR}/inexistente.asm"
    RESULT_VARIABLE RESULT OUTPUT_VARIABLE STDOUT ERROR_VARIABLE STDERR)
if(RESULT EQUAL 0)
    message(FATAL_ERROR "Arquivo inexistente deveria falhar")
endif()

message(STATUS "Integração CLI do Assembler aprovada")
