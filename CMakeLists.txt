
cmake_minimum_required(VERSION 3.16)

project(JackCompiler VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_GUI "Compilar a interface gráfica Qt" ON)
option(BUILD_XML_COMPARATOR_REGRESSION_TESTS
    "Habilitar testes de regressão do Comparador XML" OFF)
option(BUILD_VMTRANSLATOR_TESTS
    "Habilitar testes unitários do VMTranslator (Parte 1)" OFF)
option(BUILD_ASSEMBLER_TESTS
    "Habilitar testes unitários e funcionais do Assembler Hack (Incrementos A e B)" OFF)

if(BUILD_GUI)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Xml)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Xml)
endif()

set(CORE_SOURCES

    # Assembler Hack (montagem com suporte a símbolos)
    core/include/jack/assembler/assemblerparser.h
    core/src/assembler/assemblerparser.cpp
    core/include/jack/assembler/code.h
    core/src/assembler/code.cpp
    core/include/jack/assembler/assembler.h
    core/src/assembler/assembler.cpp
    core/include/jack/assembler/symboltable.h
    core/src/assembler/symboltable.cpp

    # Symbol Table
    core/include/jack/symbol/symboltable.h
    core/src/symbol/symboltable.cpp
    # VM Writer
    core/include/jack/vm/vmwriter.h
    core/src/vm/vmwriter.cpp
    # VM Code Generator
    core/include/jack/vm/vmcodegenerator.h
    core/src/vm/vmcodegenerator.cpp
    # VM Translator (VM -> Hack Assembly)
    core/include/jack/vmtranslator/vmparser.h
    core/src/vmtranslator/vmparser.cpp
    core/include/jack/vmtranslator/assemblycodewriter.h
    core/src/vmtranslator/assemblycodewriter.cpp
    core/include/jack/vmtranslator/vmtranslator.h
    core/src/vmtranslator/vmtranslator.cpp

    # AST - Infraestrutura
    core/src/ast/sourcespan.cpp
    core/include/jack/ast/sourcespan.h
    core/src/ast/astnode.cpp
    core/include/jack/ast/astnode.h

    # AST - Estrutura principal
    core/src/ast/programnode.cpp
    core/include/jack/ast/programnode.h
    core/src/ast/classnode.cpp
    core/include/jack/ast/classnode.h

    # AST - Declarações
    core/src/ast/variabledeclarationnode.cpp
    core/include/jack/ast/variabledeclarationnode.h
    core/src/ast/subroutinedeclarationnode.cpp
    core/include/jack/ast/subroutinedeclarationnode.h
    core/src/ast/parameternode.cpp
    core/include/jack/ast/parameternode.h

    # AST - Statements
    core/src/ast/statementnode.cpp
    core/include/jack/ast/statementnode.h
    core/src/ast/letstatementnode.cpp
    core/include/jack/ast/letstatementnode.h
    core/src/ast/ifstatementnode.cpp
    core/include/jack/ast/ifstatementnode.h
    core/src/ast/whilestatementnode.cpp
    core/include/jack/ast/whilestatementnode.h
    core/src/ast/dostatementnode.cpp
    core/include/jack/ast/dostatementnode.h
    core/src/ast/returnstatementnode.cpp
    core/include/jack/ast/returnstatementnode.h

    # AST - Expressions
    core/src/ast/expressionnode.cpp
    core/include/jack/ast/expressionnode.h
    core/src/ast/variablereferencenode.cpp
    core/include/jack/ast/variablereferencenode.h
    core/src/ast/arrayaccessnode.cpp
    core/include/jack/ast/arrayaccessnode.h
    core/src/ast/binaryexpressionnode.cpp
    core/include/jack/ast/binaryexpressionnode.h
    core/src/ast/unaryexpressionnode.cpp
    core/include/jack/ast/unaryexpressionnode.h
    core/src/ast/integerliteralnode.cpp
    core/include/jack/ast/integerliteralnode.h
    core/src/ast/stringliteralnode.cpp
    core/include/jack/ast/stringliteralnode.h
    core/src/ast/keywordconstantnode.cpp
    core/include/jack/ast/keywordconstantnode.h
    core/src/ast/subroutinecallnode.cpp
    core/include/jack/ast/subroutinecallnode.h

    # AST - Enums
    core/include/jack/ast/variablekind.h
    core/include/jack/ast/subroutinekind.h
    core/include/jack/ast/binaryoperator.h
    core/include/jack/ast/unaryoperator.h
    core/include/jack/ast/keywordconstant.h

    # XML
    core/include/jack/xml/geradorxmllexico.h
    core/src/xml/geradorxmllexico.cpp
    core/include/jack/xml/geradorxmlsintatico.h
    core/src/xml/geradorxmlsintatico.cpp
    core/include/jack/xml/comparadorxml.h
    core/src/xml/comparadorxml.cpp

    # Lexer
    core/include/jack/lexer/token.h
    core/src/lexer/token.cpp
    core/include/jack/lexer/analisadorlexico.h
    core/src/lexer/analisadorlexico.cpp

    # Parser
    core/include/jack/parser/analisadorsintatico.h
    core/src/parser/analisadorsintatico.cpp
)

# Dependência XML de terceiros: pugixml 1.16.
# Mantida como alvo estático privado do jack_core, sem dependência de Qt.
add_library(jack_pugixml STATIC
    third_party/pugixml/pugixml.cpp
)

target_include_directories(jack_pugixml
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/pugixml
)

target_compile_features(jack_pugixml PUBLIC cxx_std_11)

add_library(jack_core STATIC
    ${CORE_SOURCES}
    core/include/jack/parser/syntaxresult.h
    core/include/jack/ast/parenthesizedexpressionnode.h
    core/src/ast/parenthesizedexpressionnode.cpp
)

target_include_directories(jack_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/core/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/pugixml
)

target_link_libraries(jack_core PRIVATE
    jack_pugixml
)

if(BUILD_GUI)
    set(PROJECT_SOURCES

        # Aplicação Qt
        src/main.cpp
        src/mainwindow.cpp
        src/mainwindow.h
        src/mainwindow.ui

        src/realcelexico.cpp
        src/realcelexico.h

        src/realcesintatico.cpp
        src/realcesintatico.h

        src/dialogsobre.cpp
        src/dialogsobre.h
        src/dialogsobre.ui

        assets.qrc
    )


    if(QT_VERSION_MAJOR GREATER_EQUAL 6)
        qt_add_executable(compilador
            MANUAL_FINALIZATION
            ${PROJECT_SOURCES}
        )
    else()
        if(ANDROID)
            add_library(compilador SHARED
                ${PROJECT_SOURCES}
            )
        else()
            add_executable(compilador
                ${PROJECT_SOURCES}
            )
        endif()
    endif()

    target_link_libraries(compilador PRIVATE
        jack_core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Xml
    )

    if(QT_VERSION VERSION_LESS 6.1.0)
        set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.compilador)
    endif()

    set_target_properties(compilador PROPERTIES
        ${BUNDLE_ID_OPTION}
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
        MACOSX_BUNDLE TRUE
        WIN32_EXECUTABLE TRUE
    )

    include(GNUInstallDirs)

    install(TARGETS compilador
        BUNDLE DESTINATION .
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    if(QT_VERSION_MAJOR EQUAL 6)
        qt_finalize_executable(compilador)
    endif()

endif()

add_executable(jack_cli
    cli/src/main.cpp
    cli/src/compilador_vm_cli.cpp
    cli/src/assemblypublisher.cpp
    cli/include/jack/cli/assemblypublisher.h
    cli/include/jack/cli/compilador_vm_cli.h
    cli/src/terminal.cpp
    cli/include/jack/cli/terminal.h
    cli/include/jack/cli/menu.h
    cli/src/menu.cpp
    cli/include/jack/cli/application.h
    cli/src/application.cpp
    cli/include/jack/cli/resultado_lote.h
    cli/include/jack/cli/testadorlote.h
    cli/src/testadorlote.cpp
)

set_target_properties(jack_cli PROPERTIES
    AUTOMOC OFF
    AUTOUIC OFF
    AUTORCC OFF
)

target_include_directories(jack_cli PRIVATE
    cli/include
)

target_compile_definitions(jack_cli PRIVATE
    JACK_PROJECT_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(jack_cli PRIVATE
    jack_core
)

if(WIN32)
    target_link_libraries(jack_cli PRIVATE shell32)
endif()




# Vincula estaticamente os runtimes GCC somente no executável CLI
# em builds Windows com compilador GNU (MinGW).
# A dependência libwinpthread-1.dll permanece externa e deve ser
# considerada no empacotamento da distribuição Windows.
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(jack_cli PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()

if(BUILD_XML_COMPARATOR_REGRESSION_TESTS)
    enable_testing()

    add_executable(comparadorxml_regression_tests
        tests/comparadorxml_regression_tests.cpp
    )

    target_link_libraries(comparadorxml_regression_tests PRIVATE
        jack_core
    )

    add_test(
        NAME comparadorxml_regression_tests
        COMMAND comparadorxml_regression_tests
    )
endif()

if(BUILD_VMTRANSLATOR_TESTS)
    enable_testing()

    add_executable(vmtranslator_tests
        tests/vmtranslator_tests.cpp
    )

    target_link_libraries(vmtranslator_tests PRIVATE
        jack_core
    )

    add_test(
        NAME vmtranslator_tests
        COMMAND vmtranslator_tests
    )

    # Testes funcionais independentes: executam o Assembly em um emulador
    # Hack de referência implementado em Python, quando Python 3 está disponível.
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        add_executable(vmtranslator_functional_driver
            tests/vmtranslator_functional_driver.cpp
        )
        target_link_libraries(vmtranslator_functional_driver PRIVATE jack_core)
        add_test(
            NAME vmtranslator_functional_tests
            COMMAND ${Python3_EXECUTABLE}
                ${CMAKE_CURRENT_SOURCE_DIR}/tests/vmtranslator_functional_tests.py
                $<TARGET_FILE:vmtranslator_functional_driver>
        )
    endif()

    add_test(
        NAME vmtranslator_cli_integration
        COMMAND ${CMAKE_COMMAND}
            -DCLI=$<TARGET_FILE:jack_cli>
            -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/vmtranslator_cli_integration
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/vmtranslator_cli_integration.cmake
    )

    add_test(
        NAME cli_arguments_unicode_integration
        COMMAND ${CMAKE_COMMAND}
            -DCLI=$<TARGET_FILE:jack_cli>
            -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/cli_arguments_unicode_integration
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_arguments_unicode_integration.cmake
    )

    add_executable(assemblypublisher_tests
        tests/assemblypublisher_tests.cpp
        cli/src/assemblypublisher.cpp
    )
    target_include_directories(assemblypublisher_tests PRIVATE cli/include)
    add_test(
        NAME assemblypublisher_tests
        COMMAND assemblypublisher_tests
    )

    if(WIN32)
        add_executable(assemblypublisher_windows_tests
            tests/assemblypublisher_windows_tests.cpp
            cli/src/assemblypublisher.cpp
        )
        target_include_directories(assemblypublisher_windows_tests PRIVATE cli/include)
        if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
            target_link_options(assemblypublisher_windows_tests PRIVATE -municode)
        endif()
        add_test(
            NAME assemblypublisher_windows_tests
            COMMAND assemblypublisher_windows_tests
        )
    endif()
endif()

if(BUILD_ASSEMBLER_TESTS)
    enable_testing()
    add_test(
        NAME assembler_cli_integration
        COMMAND ${CMAKE_COMMAND}
            -DCLI=$<TARGET_FILE:jack_cli>
            -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/assembler_cli_integration
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/assembler_cli_integration.cmake
    )
    add_executable(assembler_tests tests/assembler_tests.cpp)
    target_link_libraries(assembler_tests PRIVATE jack_core)
    target_compile_definitions(assembler_tests PRIVATE
        JACK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    add_test(NAME assembler_tests COMMAND assembler_tests)
endif()
