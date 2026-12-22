#ifndef CLI_H_
#define CLI_H_

#include "common.h"
#include <stdint.h>

result_t cli_print(const char* buf);
result_t cli_print_password(uint32_t password, uint32_t pos);

#endif /* CLI_H_ */
