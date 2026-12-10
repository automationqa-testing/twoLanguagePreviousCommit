#ifndef MULTILANG_CJSON_CPP_BRIDGE_H
#define MULTILANG_CJSON_CPP_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Parse JSON via C++ wrapper around cJSON; caller must free with multilang_cpp_free. */
char *multilang_cpp_normalize_json(const char *text);

void multilang_cpp_free(char *ptr);

#ifdef __cplusplus
}
#endif

#endif
