#include "jack/assembler/code.h"

#include <unordered_map>

namespace jack::assembler {
namespace {

const std::unordered_map<std::string, std::string>& destTable()
{
    static const std::unordered_map<std::string, std::string> table = {
        {"", "000"}, {"M", "001"}, {"D", "010"}, {"MD", "011"},
        {"DM", "011"}, {"A", "100"}, {"AM", "101"}, {"AD", "110"},
        {"AMD", "111"}, {"ADM", "111"}
    };
    return table;
}

const std::unordered_map<std::string, std::string>& compTable()
{
    static const std::unordered_map<std::string, std::string> table = {
        {"0", "0101010"}, {"1", "0111111"}, {"-1", "0111010"},
        {"D", "0001100"}, {"A", "0110000"}, {"M", "1110000"},
        {"!D", "0001101"}, {"!A", "0110001"}, {"!M", "1110001"},
        {"-D", "0001111"}, {"-A", "0110011"}, {"-M", "1110011"},
        {"D+1", "0011111"}, {"A+1", "0110111"}, {"M+1", "1110111"},
        {"D-1", "0001110"}, {"A-1", "0110010"}, {"M-1", "1110010"},
        {"D+A", "0000010"}, {"D+M", "1000010"}, {"D-A", "0010011"},
        {"D-M", "1010011"}, {"A-D", "0000111"}, {"M-D", "1000111"},
        {"D&A", "0000000"}, {"D&M", "1000000"}, {"D|A", "0010101"},
        {"D|M", "1010101"}
    };
    return table;
}

const std::unordered_map<std::string, std::string>& jumpTable()
{
    static const std::unordered_map<std::string, std::string> table = {
        {"", "000"}, {"JGT", "001"}, {"JEQ", "010"}, {"JGE", "011"},
        {"JLT", "100"}, {"JNE", "101"}, {"JLE", "110"}, {"JMP", "111"}
    };
    return table;
}

bool lookup(const std::unordered_map<std::string, std::string>& table,
            const std::string& mnemonic, std::string& bits)
{
    const auto found = table.find(mnemonic);
    if (found == table.end()) return false;
    bits = found->second;
    return true;
}

} // namespace

bool Code::dest(const std::string& mnemonic, std::string& bits)
{
    return lookup(destTable(), mnemonic, bits);
}

bool Code::comp(const std::string& mnemonic, std::string& bits)
{
    return lookup(compTable(), mnemonic, bits);
}

bool Code::jump(const std::string& mnemonic, std::string& bits)
{
    return lookup(jumpTable(), mnemonic, bits);
}

} // namespace jack::assembler
