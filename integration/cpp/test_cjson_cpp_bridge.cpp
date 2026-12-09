#include "cjson_cpp_bridge.h"

#include <cassert>
#include <string>

int main() {
    char *normalized = multilang_cpp_normalize_json("{\"stack\":[\"cpp\",\"c\"],\"ok\":true}");
    assert(normalized != nullptr);
    std::string out(normalized);
    multilang_cpp_free(normalized);
    assert(out.find("\"cpp\"") != std::string::npos);
    assert(out.find("\"ok\":") != std::string::npos);

    assert(multilang_cpp_normalize_json(nullptr) == nullptr);
    assert(multilang_cpp_normalize_json("{invalid json") == nullptr);
    multilang_cpp_free(nullptr);
    return 0;
}
