#include "mysyslog.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>

#define CONFIG_PATH "/etc/mysyslog/mysyslog.cfg"

struct settings
{
  char path[PATH_MAX];
  int format;
  int driver;
};

static char *
trim (char *text)
{
  while (isspace ((unsigned char) *text))
    ++text;
  char *end = text + strlen (text);
  while (end > text && isspace ((unsigned char) end[-1]))
    *--end = '\0';
  return text;
}

static int
read_setting (struct settings *settings, char *line)
{
  char *key = trim (line);
  if (!*key || *key == '#')
    return 0;
  char *value = strchr (key, '=');
  if (!value)
    return -1;
  *value++ = '\0';
  key = trim (key);
  value = trim (value);

  if (strcmp (key, "path") == 0 && !*settings->path && *value == '/'
      && strlen (value) < sizeof settings->path)
    strcpy (settings->path, value);
  else if (strcmp (key, "format") == 0 && settings->format < 0)
    return (settings->format = mysyslog_parse_format (value)) < 0 ? -1 : 0;
  else if (strcmp (key, "driver") == 0 && settings->driver < 0)
    return (settings->driver = mysyslog_parse_driver (value)) < 0 ? -1 : 0;
  else
    return -1;
  return 0;
}

static int
load_settings (struct settings *settings)
{
  FILE *file = fopen (CONFIG_PATH, "r");
  if (!file)
    {
      perror (CONFIG_PATH);
      return -1;
    }

  struct settings next = { .format = -1, .driver = -1 };
  char line[PATH_MAX + 32];
  unsigned int number = 0;
  int status = 0;
  while (fgets (line, sizeof line, file))
    {
      ++number;
      if ((!strchr (line, '\n') && !feof (file))
          || read_setting (&next, line) < 0)
        {
          fprintf (stderr, "%s:%u: invalid entry\n", CONFIG_PATH, number);
          status = -1;
          break;
        }
    }
  if (ferror (file))
    {
      perror (CONFIG_PATH);
      status = -1;
    }
  fclose (file);
  if (status < 0)
    return -1;

  if (!*next.path
      || !((next.driver == MYSYSLOG_DRIVER_TEXT
            && next.format == MYSYSLOG_FORMAT_TEXT)
           || (next.driver == MYSYSLOG_DRIVER_JSON
               && next.format == MYSYSLOG_FORMAT_JSON)))
    {
      fprintf (stderr, "%s: supply path and matching driver and format\n",
               CONFIG_PATH);
      return -1;
    }
  *settings = next;
  return 0;
}

static int
log_message (const struct settings *settings, const char *msg, int level)
{
  if (mysyslog (msg, level, settings->driver, settings->format,
                settings->path) == 0)
    return 0;
  perror (settings->path);
  return -1;
}

int
main (void)
{
  sigset_t signals;
  sigemptyset (&signals);
  sigaddset (&signals, SIGINT);
  sigaddset (&signals, SIGTERM);
  sigaddset (&signals, SIGHUP);
  if (sigprocmask (SIG_BLOCK, &signals, NULL) < 0)
    {
      perror ("sigprocmask");
      return 1;
    }

  struct settings settings;
  if (load_settings (&settings) < 0
      || log_message (&settings, "fisenko: daemon started", MYSYSLOG_INFO) < 0)
    return 1;

  int level = MYSYSLOG_DEBUG;
  const struct timespec interval = { .tv_sec = 2 };
  for (;;)
    {
      int signal = sigtimedwait (&signals, NULL, &interval);
      if (signal == SIGTERM || signal == SIGINT)
        break;
      if (signal == SIGHUP)
        {
          struct settings next;
          if (load_settings (&next) == 0
              && log_message (&next, "fisenko: config reloaded",
                              MYSYSLOG_INFO) == 0)
            settings = next;
          continue;
        }
      if (errno == EINTR)
        continue;
      if (errno != EAGAIN)
        {
          perror ("sigtimedwait");
          return 1;
        }
      if (log_message (&settings, "fisenko: periodic record", level) < 0)
        return 1;
      level = level == MYSYSLOG_CRITICAL ? MYSYSLOG_DEBUG : level + 1;
    }

  return log_message (&settings, "fisenko: daemon stopped", MYSYSLOG_INFO) < 0;
}
