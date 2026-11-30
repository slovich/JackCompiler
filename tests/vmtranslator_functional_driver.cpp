#include "jack/vmtranslator/vmtranslator.h"

#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char** argv)
{
    using namespace jack::vmtranslator;
    if (argc != 2) return 2;

    const std::string scenario = argv[1];
    std::string source;
    if (scenario == "INC04-FUNC-01") {
        source = R"(function Test.main 0
push constant 10
push constant 13
label C0
call Worker.run 2
label C5
label HALT
goto HALT
function Worker.run 1
label C1
push constant 1234
pop pointer 0
push constant 2345
pop pointer 1
push constant 7
label C2
call Helper.run 1
label C4
push argument 0
push argument 1
add
return
function Helper.run 0
label C3
push constant 9
pop pointer 0
push constant 10
pop pointer 1
push constant 1
return
)";
    } else if (scenario == "INC04-FUNC-02") {
        source = R"(function Test.main 0
push constant 4
call Rec.sum 1
label DONE
goto DONE
function Rec.sum 2
push argument 0
pop local 0
push constant 123
pop local 1
push argument 0
push constant 0
eq
if-goto BASE
push argument 0
push constant 1
sub
call Rec.sum 1
push local 0
add
push local 1
push constant 123
eq
if-goto VALID
label FAIL
goto FAIL
label VALID
return
label BASE
push constant 0
return
)";
    } else if (scenario == "INC05-BOOT-01") {
        source = R"(function Sys.init 0
label ENTRY
push constant 42
label HALT
goto HALT
)";
    } else if (scenario == "ARITH-CANONICAL") {
        source = R"(push constant 7
push constant 8
add
push constant 3
sub
neg
push constant 1
eq
push constant 2
gt
push constant 3
lt
push constant 4
and
push constant 5
or
not
label HALT
goto HALT
)";
    } else {
        return 2;
    }

    std::istringstream input(source);
    std::ostringstream output;
    VMTranslator translator(output);
    const auto result = translator.translateUnit(
        {{std::ref(input), scenario + ".vm", scenario}},
        VMTranslationOptions{scenario == "INC05-BOOT-01"});
    if (!result.success) {
        std::cerr << result.message << " (" << result.location.sourceName
                  << ':' << result.location.line << ")\n";
        return 1;
    }
    std::cout << output.str();
    return std::cout ? 0 : 1;
}
