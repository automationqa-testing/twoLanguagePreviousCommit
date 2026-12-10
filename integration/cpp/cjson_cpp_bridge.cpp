#include "cjson_cpp_bridge.h"

#include <cJSON.h>

extern "C" char *multilang_cpp_normalize_json(const char *text) {
    if (text == nullptr) {
        return nullptr;
    }
    cJSON *root = cJSON_Parse(text);
    if (root == nullptr) {
        return nullptr;
    }
    char *printed = cJSON_Print(root);
    cJSON_Delete(root);
    return printed;
}

extern "C" void multilang_cpp_free(char *ptr) { cJSON_free(ptr); }
