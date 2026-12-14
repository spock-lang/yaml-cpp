#include <yaml-cpp/yaml.h>
#include <iostream>
#include <string>

int main() {
    // Embedded NUL and C0 control chars are non-printable per YAML 1.2 §5.1
    // and cannot be represented in single-quoted or literal block scalars.
    const std::string with_nul("foo\0bar", 7);
    const std::string with_ctrl("a\x01\x1b\x7f""b", 5);

    // 1. SingleQuoted with embedded NUL must fall back to double-quoted and round-trip.
    {
        YAML::Emitter out;
        out << YAML::SingleQuoted << with_nul;
        try {
            YAML::Node n = YAML::Load(out.c_str());
            if (n.as<std::string>() != with_nul) {
                std::cerr << "FAIL: SingleQuoted NUL round-trip mismatch\n";
                return 1;
            }
        } catch (const YAML::Exception &e) {
            std::cerr << "FAIL: SingleQuoted NUL emitted invalid YAML: " << e.what() << "\n";
            return 1;
        }
    }

    // 2. Literal with embedded NUL must fall back to double-quoted and round-trip.
    {
        YAML::Emitter out;
        out << YAML::Literal << with_nul;
        YAML::Node n = YAML::Load(out.c_str());
        if (n.as<std::string>() != with_nul) {
            std::cerr << "FAIL: Literal NUL truncated payload (got len=" << n.as<std::string>().size() << ")\n";
            return 1;
        }
    }

    // 3. SingleQuoted & Literal with C0/DEL control bytes must fall back to double-quoted.
    {
        YAML::Emitter sq, lit;
        sq << YAML::SingleQuoted << with_ctrl;
        lit << YAML::Literal << with_ctrl;
        if (std::string(sq.c_str()).find("\x01") != std::string::npos ||
            std::string(lit.c_str()).find("\x01") != std::string::npos) {
            std::cerr << "FAIL: raw non-printable control char emitted unescaped\n";
            return 1;
        }
        if (YAML::Load(sq.c_str()).as<std::string>() != with_ctrl ||
            YAML::Load(lit.c_str()).as<std::string>() != with_ctrl) {
            std::cerr << "FAIL: control char round-trip mismatch\n";
            return 1;
        }
    }

    return 0;
}
