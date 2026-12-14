#include <yaml-cpp/yaml.h>
#include <iostream>
#include <string>
#include <vector>

int main() {
    // YAML 1.2 §8.1.1.1: without an explicit indentation indicator, a literal block
    // scalar whose first non-empty line begins with spaces has those spaces stripped.
    const std::vector<std::string> cases = {
        " hello",
        "  indented\nline2",
        "\n  after_blank",
        " ",
        "   ",
    };

    for (const std::string &input : cases) {
        YAML::Emitter out;
        out << YAML::BeginMap << YAML::Key << "k" << YAML::Value << YAML::Literal << input << YAML::EndMap;
        YAML::Node loaded = YAML::Load(out.c_str());
        std::string got = loaded["k"].as<std::string>();
        if (got != input) {
            std::cerr << "FAIL: literal leading-space stripped: want len=" << input.size()
                      << " got len=" << got.size() << " emitted=[" << out.c_str() << "]\n";
            return 1;
        }
    }
    return 0;
}
