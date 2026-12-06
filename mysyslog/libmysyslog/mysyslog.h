#ifndef MYSYSLOG_H
#define MYSYSLOG_H

enum mysyslog_level
{
  MYSYSLOG_DEBUG,
  MYSYSLOG_INFO,
  MYSYSLOG_WARN,
  MYSYSLOG_ERROR,
  MYSYSLOG_CRITICAL
};

enum mysyslog_driver
{
  MYSYSLOG_DRIVER_TEXT,
  MYSYSLOG_DRIVER_JSON
};

enum mysyslog_format
{
  MYSYSLOG_FORMAT_TEXT,
  MYSYSLOG_FORMAT_JSON
};

/* Return 0 on success or -1 with errno on error. */
int mysyslog (const char *msg, int level, int driver, int format,
              const char *path);
int mysyslog_parse_level (const char *name);
int mysyslog_parse_driver (const char *name);
int mysyslog_parse_format (const char *name);

#endif
