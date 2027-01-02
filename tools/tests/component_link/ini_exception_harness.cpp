#include "Common/INIException.h"
#include <stdio.h>
#include <string.h>

static int test_exception()
{
    INIException src(3, "invalid %s %d", "field", 7);
    if (src.m_argCount != 3 || strcmp(src.mFailureMessage, "invalid field 7")) return 1;
    INIException first(src);
    if (first.mFailureMessage == src.mFailureMessage ||
        strcmp(first.mFailureMessage, src.mFailureMessage) || first.m_argCount != 3) return 2;
    INIException second(1, "old");
    if (&(second = first) != &second || second.mFailureMessage == first.mFailureMessage ||
        strcmp(second.mFailureMessage, src.mFailureMessage) || second.m_argCount != 3) return 3;
    char *saved = second.mFailureMessage;
    second = second;
    if (second.mFailureMessage != saved) return 4;
    INIException empty(0, 0);
    second = empty;
    if (second.mFailureMessage || second.m_argCount) return 5;
    try {
        throw src;
    } catch (const INIException &error) {
        return error.m_argCount != 3 || strcmp(error.mFailureMessage, "invalid field 7") ||
               error.mFailureMessage == src.mFailureMessage;
    }
    return 6;
}

int main()
{
    int failure = test_exception();
    if (failure) {
        printf("FAIL: INIException check %d\n", failure);
        return 1;
    }
    puts("PASS: 0 failure(s)");
    return 0;
}
