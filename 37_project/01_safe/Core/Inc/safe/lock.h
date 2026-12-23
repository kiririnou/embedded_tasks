#ifndef LOCK_H_
#define LOCK_H_

#include "common.h"

result_t lock_init(void);
result_t lock_deinit(void);
result_t lock_unlock(void);

#endif /* LOCK_H_ */
