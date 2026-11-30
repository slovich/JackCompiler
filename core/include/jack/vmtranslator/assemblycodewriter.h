#ifndef JACK_VMTRANSLATOR_ASSEMBLYCODEWRITER_H
#define JACK_VMTRANSLATOR_ASSEMBLYCODEWRITER_H

#include "jack/vmtranslator/vmparser.h"

#include <cstddef>
#include <string_view>
#include <ostream>
#include <string>

namespace jack::vmtranslator {

struct VMTranslationError {
    std::string message;
    SourceLocation location;
};

class AssemblyCodeWriter {
public:
    struct TranslationContext {
        std::size_t comparisonCounter = 0;
        std::size_t returnAddressCounter = 0;
        std::size_t localInitializationCounter = 0;
        std::string currentFileName;
        std::string currentFunction = "GLOBAL";
    };

    explicit AssemblyCodeWriter(std::ostream& output);
    void beginTranslation();
    void beginFile(const std::string& baseName);
    void beginFunction(const std::string& functionName);
    // Compatibilidade com consumidores da Parte 1.
    void setFileName(const std::string& baseName);
    std::string qualifyLabel(const std::string& label) const;
    std::string nextReturnAddress();
    const TranslationContext& context() const noexcept;
    bool writeArithmetic(ArithmeticOperation operation, const SourceLocation& location,
                         VMTranslationError& error);
    bool writePushPop(bool push, MemorySegment segment, std::uint32_t index,
                      const SourceLocation& location, VMTranslationError& error);
    bool writeLabel(const std::string& label, const SourceLocation& location,
                    VMTranslationError& error);
    bool writeGoto(const std::string& label, const SourceLocation& location,
                   VMTranslationError& error);
    bool writeIf(const std::string& label, const SourceLocation& location,
                 VMTranslationError& error);
    bool writeFunction(const std::string& functionName, std::uint32_t localCount,
                       const SourceLocation& location, VMTranslationError& error);
    bool writeBootstrap(const SourceLocation& location, VMTranslationError& error);
    bool writeCall(const std::string& functionName, std::uint32_t argumentCount,
                   const std::string& returnAddress,
                   const SourceLocation& location, VMTranslationError& error);
    bool writeReturn(const SourceLocation& location, VMTranslationError& error);

private:
    bool write(const std::string& text, const SourceLocation& location,
               VMTranslationError& error);
    bool writeComparison(ArithmeticOperation operation, const SourceLocation& location,
                         VMTranslationError& error);
    std::ostream& output_;
    TranslationContext context_;
    bool bootstrapEmitted_ = false;
};

} // namespace jack::vmtranslator

#endif
