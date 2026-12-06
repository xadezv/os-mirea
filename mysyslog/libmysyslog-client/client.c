#include "mysyslog.h"

#include <stdio.h>
#include <unistd.h>

static void
usage (FILE *stream)
{
  fputs ("Usage: mysyslog-client -m MESSAGE -l LEVEL -d DRIVER "
         "-f FORMAT -p PATH\n"
         "LEVEL: DEBUG, INFO, WARN, ERROR, CRITICAL\n"
         "DRIVER and FORMAT: text or json (must match)\n", stream);
}

int
main (int argc, char **argv)
{
  const char *msg = NULL;
  const char *path = NULL;
  int level = -1;
  int driver = -1;
  int format = -1;
  int option;

  while ((option = getopt (argc, argv, "hm:l:d:f:p:")) != -1)
    switch (option)
      {
      case 'h': usage (stdout); return 0;
      case 'm': msg = optarg; break;
      case 'l': level = mysyslog_parse_level (optarg); break;
      case 'd': driver = mysyslog_parse_driver (optarg); break;
      case 'f': format = mysyslog_parse_format (optarg); break;
      case 'p': path = optarg; break;
      default: usage (stderr); return 2;
      }

  if (optind != argc || !msg || !path || !*path
      || level < 0 || driver < 0 || format < 0)
    {
      usage (stderr);
      return 2;
    }
  if (mysyslog (msg, level, driver, format, path) < 0)
    {
      perror ("mysyslog-client");
      return 1;
    }
  return 0;
}
