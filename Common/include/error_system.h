#ifndef MEME_MAYHEM_COMMON_ERROR_SYSTEM_H
#define MEME_MAYHEM_COMMON_ERROR_SYSTEM_H

#include <stdnoreturn.h>

noreturn void CrashAndBurn(void);

noreturn void FailGracefully(const char* err_msg);

#endif // MEME_MAYHEM_COMMON_ERROR_SYSTEM_H