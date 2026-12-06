#include "mysyslog.h"
#include "driver.h"

#include <dlfcn.h>
#include <errno.h>
#include <string.h>
#include <strings.h>
#include <sys/file.h>
#include <time.h>

static const char *const levels[] = {
  "DEBUG", "INFO", "WARN", "ERROR", "CRITICAL"
};

static const char *const formats[] = { "text", "json" };

static const struct
{
  const char *name;
  int format;
  const char *library;
} drivers[] = {
  { "text", MYSYSLOG_FORMAT_TEXT, "libmysyslog-text.so" },
  { "json", MYSYSLOG_FORMAT_JSON, "libmysyslog-json.so" }
};

int
mysyslog_parse_level (const char *name)
{
  for (int i = MYSYSLOG_DEBUG; i <= MYSYSLOG_CRITICAL; ++i)
    if (strcasecmp (name, levels[i]) == 0)
      return i;
  return -1;
}

int
mysyslog_parse_driver (const char *name)
{
  for (int i = MYSYSLOG_DRIVER_TEXT; i <= MYSYSLOG_DRIVER_JSON; ++i)
    if (strcmp (name, drivers[i].name) == 0)
      return i;
  return -1;
}

int
mysyslog_parse_format (const char *name)
{
  for (int i = MYSYSLOG_FORMAT_TEXT; i <= MYSYSLOG_FORMAT_JSON; ++i)
    if (strcmp (name, formats[i]) == 0)
      return i;
  return -1;
}

static void
read_process_name (char *name, int size)
{
  FILE *comm = fopen ("/proc/self/comm", "r");
  if (comm)
    {
      if (fgets (name, size, comm))
        name[strcspn (name, "\r\n")] = '\0';
      fclose (comm);
    }
}

static int
append_record (const char *path, mysyslog_writer write_record,
               const struct mysyslog_record *record)
{
  FILE *stream = fopen (path, "a");
  if (!stream)
    return -1;

  int status;
  do
    status = flock (fileno (stream), LOCK_EX);
  while (status < 0 && errno == EINTR);

  if (status == 0)
    status = write_record (stream, record);
  int saved_errno = errno;
  if (fclose (stream) == EOF && status == 0)
    return -1;
  errno = saved_errno;
  return status;
}

int
mysyslog (const char *msg, int level, int driver, int format, const char *path)
{
  if (!msg || !path || !*path || level < MYSYSLOG_DEBUG
      || level > MYSYSLOG_CRITICAL || driver < MYSYSLOG_DRIVER_TEXT
      || driver > MYSYSLOG_DRIVER_JSON || format != drivers[driver].format)
    {
      errno = EINVAL;
      return -1;
    }

  char process[64] = "unknown";
  read_process_name (process, sizeof process);
  time_t now = time (NULL);
  if (now == (time_t) -1)
    return -1;
  struct mysyslog_record record = { now, levels[level], process, msg };

  void *plugin = dlopen (drivers[driver].library, RTLD_NOW | RTLD_LOCAL);
  if (!plugin)
    {
      errno = ENOENT;
      return -1;
    }

  dlerror ();
  /* POSIX specifies converting this dlsym result to a function pointer. */
  mysyslog_writer write_record =
    (mysyslog_writer) dlsym (plugin, "mysyslog_write_record");
  int status;
  if (dlerror () || !write_record)
    {
      errno = ENOSYS;
      status = -1;
    }
  else
    status = append_record (path, write_record, &record);

  int saved_errno = errno;
  dlclose (plugin);
  errno = saved_errno;
  return status;
}
