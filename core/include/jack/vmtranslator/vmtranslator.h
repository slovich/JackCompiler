#ifndef JACK_VMTRANSLATOR_VMTRANSLATOR_H
#define JACK_VMTRANSLATOR_VMTRANSLATOR_H

#include "jack/vmtranslator/assemblycodewriter.h"
#include "jack/vmtranslator/vmparser.h"

#include <functional>
#include <istream>
#include <vector>
#include <ostream>
#include <string>

namespace jack::vmtranslator {

struct VMTranslationInput {
    std::reference_wrapper<std::istream> input;
    std::string sourceName;
    std::string baseName;
};

struct VMTranslationOptions {
    bool bootstrap = false;
};

struct VMTranslationResult {
    bool success = false;
    std::string message;
    SourceLocation location;
};

class VMTranslator {
public:
    explicit VMTranslator(std::ostream& output);
    void beginTranslation();
    VMTranslationResult translateUnit(const std::vector<VMTranslationInput>& files,
                                      const VMTranslationOptions& options = {});
    VMTranslationResult translateFile(std::istream& input,
                                      const std::string& sourceName,
                                      const std::string& baseName);

private:
    AssemblyCodeWriter writer_;
};

} // namespace jack::vmtranslator

#endif
