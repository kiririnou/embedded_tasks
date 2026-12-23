#ifndef UTILS_LOG_H_
#define UTILS_LOG_H_

typedef enum
{
    LOG_LEVEL_DEBUG = 0u,
    LOG_LEVEL_INFO,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_MAX,
} log_level_t;

void log_set_level(log_level_t log_level);
void log_write(log_level_t log_level, const char* fmt, ...);

#define LOG_DEBUG(...) log_write(LOG_LEVEL_DEBUG, __VA_ARGS__)
#define LOG_INFO(...) log_write(LOG_LEVEL_INFO, __VA_ARGS__)
#define LOG_ERROR(...) log_write(LOG_LEVEL_ERROR, __VA_ARGS__)

#endif /* UTILS_LOG_H_ */
