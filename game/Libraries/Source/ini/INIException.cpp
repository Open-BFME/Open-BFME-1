// cl: /DNDEBUG /MD /O2 /Iinputs/reference/shims/iniexception
// INIException is an eight-byte value in both retail and WorldBuilder.
// The formatter uses one shared buffer immediately before the INI tables.
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Common/INIException.h"

char g_bfmeFormatBuffer[2048];

INIException::INIException(int argCount, const char *format, ...)
    : mFailureMessage(0), m_argCount(argCount)
{
    if (format) {
        va_list args;
        va_start(args, format);
        int length = _vsnprintf(g_bfmeFormatBuffer, sizeof(g_bfmeFormatBuffer) - 1, format, args);
        mFailureMessage = new char[length + 1];
        memcpy(mFailureMessage, g_bfmeFormatBuffer, length);
        mFailureMessage[length] = 0;
        va_end(args);
    }
}

INIException &INIException::operator=(const INIException &that)
{
    if (this != &that) {
        delete[] mFailureMessage;
        if (that.mFailureMessage) {
            mFailureMessage = new char[strlen(that.mFailureMessage) + 1];
            strcpy(mFailureMessage, that.mFailureMessage);
        } else {
            mFailureMessage = 0;
        }
        m_argCount = that.m_argCount;
    }
    return *this;
}

INIException::INIException(const INIException &that)
    : mFailureMessage(0)
{
    *this = that;
}

INIException::~INIException()
{
    delete[] mFailureMessage;
}
