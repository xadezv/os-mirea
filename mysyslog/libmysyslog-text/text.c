#include "driver.h"

#include <inttypes.h>

static int
write_field (FILE *stream, const char *field)
{
  for (; *field; ++field)
    {
      const char *escape = NULL;
      switch (*field)
        {
        case '\\': escape = "\\\\"; break;
        case '\n': escape = "\\n"; break;
        case '\r': escape = "\\r"; break;
        case '\t': escape = "\\t"; break;
        }
      if ((escape ? fputs (escape, stream)
                  : fputc ((unsigned char) *field, stream)) == EOF)
        return -1;
    }
  return 0;
}

int
mysyslog_write_record (FILE *stream, const struct mysyslog_record *record)
{
  if (fprintf (stream, "%" PRId64 " %s ", record->timestamp, record->level) < 0
      || write_field (stream, record->process) < 0
      || fputc (' ', stream) == EOF
      || write_field (stream, record->message) < 0
      || fputc ('\n', stream) == EOF)
    return -1;
  return 0;
}
