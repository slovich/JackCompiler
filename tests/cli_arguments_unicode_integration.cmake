if(NOT DEFINED CLI OR NOT DEFINED WORK_DIR)
    message(FATAL_ERROR "CLI e WORK_DIR são obrigatórios")
endif()

file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}")

# A ajuda deve ser aceita somente quando não houver argumentos excedentes.
execute_process(COMMAND "${CLI}" --help
    RESULT_VARIABLE HELP_RESULT OUTPUT_VARIABLE HELP_OUT ERROR_VARIABLE HELP_ERR)
if(NOT HELP_RESULT EQUAL 0 OR NOT HELP_OUT MATCHES "--compile")
    message(FATAL_ERROR "--help sem argumentos deveria funcionar: ${HELP_OUT}${HELP_ERR}")
endif()

execute_process(COMMAND "${CLI}" --help extra
    RESULT_VARIABLE EXTRA_RESULT OUTPUT_VARIABLE EXTRA_OUT ERROR_VARIABLE EXTRA_ERR)
if(EXTRA_RESULT EQUAL 0)
    message(FATAL_ERROR "--help extra deveria retornar erro, mas retornou sucesso")
endif()
if(NOT EXTRA_ERR MATCHES "argumentos adicionais")
    message(FATAL_ERROR "Diagnóstico de argumentos excedentes ausente: ${EXTRA_ERR}")
endif()

# Caminho de entrada e diretório de saída contêm caracteres fora de ASCII.
set(INPUT_DIR "${WORK_DIR}/entrada ação")
set(OUTPUT_DIR "${WORK_DIR}/saída ç")
file(MAKE_DIRECTORY "${INPUT_DIR}")
file(MAKE_DIRECTORY "${OUTPUT_DIR}")
set(INPUT_FILE "${INPUT_DIR}/ProgramaAção.jack")
set(OUTPUT_FILE "${OUTPUT_DIR}/ProgramaAção.vm")
file(WRITE "${INPUT_FILE}" "class ProgramaUnicode { function void main() { return; } }")

execute_process(COMMAND "${CLI}" --compile "${INPUT_FILE}" --output "${OUTPUT_DIR}"
    RESULT_VARIABLE COMPILE_RESULT OUTPUT_VARIABLE COMPILE_OUT ERROR_VARIABLE COMPILE_ERR)
if(NOT COMPILE_RESULT EQUAL 0)
    message(FATAL_ERROR "--compile falhou com caminho Unicode (${COMPILE_RESULT}): ${COMPILE_OUT}${COMPILE_ERR}")
endif()
if(NOT EXISTS "${OUTPUT_FILE}")
    message(FATAL_ERROR "Arquivo VM esperado não foi criado no diretório Unicode: ${OUTPUT_FILE}")
endif()
file(READ "${OUTPUT_FILE}" VM_CONTENT)
if(NOT VM_CONTENT MATCHES "function ProgramaUnicode.main 0")
    message(FATAL_ERROR "Conteúdo VM inesperado: ${VM_CONTENT}")
endif()

message(STATUS "Validação de argumentos e caminhos Unicode aprovada")
