#ifndef MYSYSLOG_DRIVER_H
#define MYSYSLOG_DRIVER_H

#include <stdint.h>
#include <stdio.h>

struct mysyslog_record
{
  int64_t timestamp;
  const char *level;
  const char *process;
  const char *message;
};

/* A plugin exports this entry point and writes exactly one record. */
typedef int (*mysyslog_writer) (FILE *, const struct mysyslog_record *);
int mysyslog_write_record (FILE *stream, const struct mysyslog_record *record);

#endif
