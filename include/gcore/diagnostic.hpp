#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace gcore {

enum class Severity : std::uint8_t {
    Info,
    Warning,
    Error,
};

struct SourceLocation {
    std::string source_name;
    int line = 0;
    int column = 0;
};

struct Diagnostic {
    Severity severity = Severity::Error;
    std::string code;
    std::string message;
    SourceLocation location;
    std::string related;
};

const char* severity_name(Severity severity);
bool has_errors(const std::vector<Diagnostic>& diagnostics);

} // namespace gcore
