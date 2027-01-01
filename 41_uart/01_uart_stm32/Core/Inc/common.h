#ifndef COMMON_H_
#define COMMON_H_

#define NO_DISCARD __attribute__((warn_unused_result))

typedef enum
{
    RESULT_OK = 0u,
    RESULT_ERROR
} result_t;

#endif /* COMMON_H_ */
