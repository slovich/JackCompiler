#ifndef JACK_ASSEMBLER_CODE_H
#define JACK_ASSEMBLER_CODE_H

#include <string>

namespace jack::assembler {

class Code {
public:
    static bool dest(const std::string& mnemonic, std::string& bits);
    static bool comp(const std::string& mnemonic, std::string& bits);
    static bool jump(const std::string& mnemonic, std::string& bits);
};

} // namespace jack::assembler

#endif
