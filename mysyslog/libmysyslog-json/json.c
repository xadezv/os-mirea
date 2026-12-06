#include "driver.h"

#include <errno.h>
#include <json-c/json.h>

static int
add_field (struct json_object *root, const char *key, struct json_object *value)
{
  if (!value)
    return -1;
  if (json_object_object_add (root, key, value) == 0)
    return 0;
  json_object_put (value);
  return -1;
}

int
mysyslog_write_record (FILE *stream, const struct mysyslog_record *record)
{
  struct json_object *root = json_object_new_object ();
  if (!root)
    {
      errno = ENOMEM;
      return -1;
    }

  int status = -1;
  if (add_field (root, "timestamp", json_object_new_int64 (record->timestamp))
      || add_field (root, "log_level", json_object_new_string (record->level))
      || add_field (root, "process", json_object_new_string (record->process))
      || add_field (root, "message", json_object_new_string (record->message)))
    errno = ENOMEM;
  else
    {
      const char *json = json_object_to_json_string_ext (root,
                                                        JSON_C_TO_STRING_PLAIN);
      if (!json)
        errno = ENOMEM;
      else if (fprintf (stream, "%s\n", json) >= 0)
        status = 0;
    }

  int saved_errno = errno;
  json_object_put (root);
  errno = saved_errno;
  return status;
}
